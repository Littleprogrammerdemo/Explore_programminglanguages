#include <iostream>
#include <string>
#include <vector>
#include <random>
#include <ctime>
#include <algorithm>
#include <thread>
#include <chrono>

using namespace std;
using namespace std::chrono_literals;

static std::mt19937 rng((unsigned)time(nullptr));

int rand_int(int a, int b){ return std::uniform_int_distribution<int>(a,b)(rng); }

void pause_ms(int ms){ std::this_thread::sleep_for(std::chrono::milliseconds(ms)); }

struct Item {
    string name;
    string desc;
    int heal; // колко HP връща (0 ако не е лечебен)
    Item(string n="", string d="", int h=0):name(n),desc(d),heal(h){}
};

struct Character {
    string name;
    int maxhp;
    int hp;
    int atk;
    int def;
    int level;
    int xp;
    vector<Item> inv;

    Character(string n="", int mh=10, int a=2, int d=1) :
      name(n), maxhp(mh), hp(mh), atk(a), def(d), level(1), xp(0) {}

    bool alive() const { return hp>0; }

    void heal_by(int amount){
        hp = min(maxhp, hp + amount);
    }

    void gain_xp(int amount){
        xp += amount;
        while(xp >= level*10){
            xp -= level*10;
            level++;
            maxhp += 5;
            atk += 1;
            def += 1;
            hp = maxhp;
            cout << " -> Ниво! " << name << " стигна ниво " << level << "! Статове се увеличиха.\n";
            pause_ms(800);
        }
    }
};

Character make_player(){
    string n;
    cout << "Въведи името на героя: ";
    getline(cin, n);
    if(n.empty()) n="Рико";
    Character p(n, 30, 6, 2);
    // стартови предмети
    p.inv.push_back(Item("Малко зелье", "Възстановява малко HP.", 10));
    p.inv.push_back(Item("Малко зелье", "Възстановява малко HP.", 10));
    return p;
}

Character make_enemy(int level){
    // генерира враг според ниво
    vector<string> names = {"Гоблин", "Огр", "Черна котка", "Летящ прах", "Разбойник"};
    string nm = names[rand_int(0, (int)names.size()-1)];
    int hp = 8 + level*4 + rand_int(0,4);
    int atk = 2 + level + rand_int(0,2);
    int def = 0 + level/2;
    Character e(nm, hp, atk, def);
    e.level = level;
    return e;
}

void show_stats(const Character &c){
    cout << c.name << " (Lv " << c.level << ") HP: " << c.hp << "/" << c.maxhp
         << "  ATK:" << c.atk << " DEF:" << c.def << " XP:" << c.xp << "\n";
}

int calc_damage(int atk, int def){
    int base = atk + rand_int(0,3);
    int mitig = def + rand_int(0,2);
    int dmg = base - mitig;
    return max(1, dmg);
}

void use_item(Character &player){
    if(player.inv.empty()){
        cout << "Нямаш предмети в инвентара.\n";
        return;
    }
    cout << "Инвентар:\n";
    for(size_t i=0;i<player.inv.size();++i)
        cout << i+1 << ") " << player.inv[i].name << " - " << player.inv[i].desc << "\n";
    cout << "Избери предмет (0 за отказ): ";
    int choice;
    if(!(cin>>choice)){ cin.clear(); cin.ignore(10000,'\n'); cout<<"Невалиден избор.\n"; return; }
    cin.ignore(10000,'\n');
    if(choice<=0 || choice>(int)player.inv.size()){
        cout << "Отказ.\n";
        return;
    }
    Item it = player.inv[choice-1];
    if(it.heal>0){
        player.heal_by(it.heal);
        cout << player.name << " използва " << it.name << " и възстановява " << it.heal << " HP.\n";
    } else {
        cout << "Предметът няма ефект сега.\n";
    }
    player.inv.erase(player.inv.begin() + (choice-1));
}

void battle(Character &player, Character enemy){
    cout << "\n=== БИТКА: " << player.name << " срещу " << enemy.name << " (Lv " << enemy.level << ") ===\n";
    while(player.alive() && enemy.alive()){
        show_stats(player);
        cout << "Противник: " << enemy.name << " HP: " << enemy.hp << "/" << enemy.maxhp << "\n";
        cout << "Избор: 1) Атакувай  2) Използвай предмет  3) Опитай да избягаш\n> ";
        int cmd;
        if(!(cin>>cmd)){ cin.clear(); cin.ignore(10000,'\n'); cmd=1; }
        cin.ignore(10000,'\n');
        if(cmd==1){
            int dmg = calc_damage(player.atk, enemy.def);
            enemy.hp -= dmg;
            cout << player.name << " нанася " << dmg << " щети на " << enemy.name << "!\n";
        } else if(cmd==2){
            use_item(player);
        } else {
            int flee = rand_int(1,100);
            if(flee <= 40 + player.level*5){
                cout << player.name << " успя да избяга!\n";
                return;
            } else {
                cout << player.name << " не успя да избяга!\n";
            }
        }
        pause_ms(400);
        if(enemy.alive()){
            int dmg = calc_damage(enemy.atk, player.def);
            player.hp -= dmg;
            cout << enemy.name << " атакува и нанася " << dmg << " щети!\n";
        }
        pause_ms(400);
    }
    if(player.alive()){
        cout << "\nПобеда! " << enemy.name << " е повален.\n";
        int gained = 5 + enemy.level*3 + rand_int(0,4);
        cout << "Спечелваш " << gained << " XP.\n";
        player.gain_xp(gained);
        // шанс за предмет
        if(rand_int(1,100) <= 40){
            Item loot("Малко зелье", "Възстановява 10 HP.", 10);
            player.inv.push_back(loot);
            cout << "Намери предмет: " << loot.name << "!\n";
        }
    } else {
        cout << "\n" << player.name << " е победен... Зареди се с кураж и опитай пак.\n";
    }
}

void shop(Character &player){
    vector<Item> items = {
        Item("Малко зелье", "Възстановява 10 HP.", 10),
        Item("Средно зелье", "Възстановява 25 HP.", 25),
        Item("Голямо зелье", "Възстановява 50 HP.", 50)
    };
    vector<int> prices = {5, 12, 25};
    cout << "\n=== Магазин ===\n";
    cout << "Имаш " << player.xp << " XP (използваме XP като валута за простота).\n";
    for(size_t i=0;i<items.size();++i){
        cout << i+1 << ") " << items[i].name << " - " << prices[i] << " XP - " << items[i].desc << "\n";
    }
    cout << "0) Изход\nИзбери (число): ";
    int c; if(!(cin>>c)){ cin.clear(); cin.ignore(10000,'\n'); return; }
    cin.ignore(10000,'\n');
    if(c>0 && c<=(int)items.size()){
        if(player.xp >= prices[c-1]){
            player.xp -= prices[c-1];
            player.inv.push_back(items[c-1]);
            cout << "Купено: " << items[c-1].name << "\n";
        } else cout << "Нямаш достатъчно XP.\n";
    }
}

int main(){
    cout << "=== Приключенията на Рико - Текстово RPG ===\n";
    Character player = make_player();
    bool running = true;
    while(running && player.alive()){
        cout << "\n--- Меню ---\n1) Търси битки\n2) Почини се (възстановява до 50% HP)\n3) Пазар\n4) Покажи статус\n5) Изход\n> ";
        int choice;
        if(!(cin>>choice)){ cin.clear(); cin.ignore(10000,'\n'); choice=1; }
        cin.ignore(10000,'\n');
        if(choice==1){
            int level = max(1, player.level + rand_int(-1,1));
            Character enemy = make_enemy(level);
            battle(player, enemy);
        } else if(choice==2){
            int heal = player.maxhp/2;
            player.heal_by(heal);
            cout << player.name << " отпочина и възстанови " << heal << " HP.\n";
        } else if(choice==3){
            shop(player);
        } else if(choice==4){
            show_stats(player);
            cout << "Инвентар: ";
            if(player.inv.empty()) cout << "празен\n";
            else {
                cout << "\n";
                for(size_t i=0;i<player.inv.size();++i)
                    cout << "- " << player.inv[i].name << " (" << player.inv[i].desc << ")\n";
            }
        } else if(choice==5){
            cout << "Излизаш от играта. Довиждане!\n";
            running=false;
        } else {
            cout << "Невалиден избор.\n";
        }
    }
    if(!player.alive()){
        cout << "Край на приключението. Героят загина.\n";
    }
    return 0;
}
