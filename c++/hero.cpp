#include <iostream>
#include <string>
#include <cstdlib>
#include <ctime>
using namespace std;

struct Hero {
    string name;
    string type;
    int health;
    int attack;
    int defense;
};

struct Enemy {
    string name;
    int health;
    int attack;
};

int randomNumber(int min, int max) {
    return rand() % (max - min + 1) + min;
}

void battle(Hero &hero, Enemy enemy) {
    cout << "\n⚔ Битка с " << enemy.name << " започва!" << endl;

    while (hero.health > 0 && enemy.health > 0) {
        int heroDamage = randomNumber(hero.attack / 2, hero.attack) - randomNumber(0, enemy.attack / 3);
        if (heroDamage < 0) heroDamage = 0;
        enemy.health -= heroDamage;

        cout << hero.name << " удря " << enemy.name << " за " << heroDamage << " щети!" << endl;

        if (enemy.health <= 0) {
            cout << "🏆 Победи " << enemy.name << "!\n";
            return;
        }

        int enemyDamage = randomNumber(enemy.attack / 2, enemy.attack) - hero.defense;
        if (enemyDamage < 0) enemyDamage = 0;
        hero.health -= enemyDamage;

        cout << enemy.name << " удря " << hero.name << " за " << enemyDamage << " щети!" << endl;
        cout << "❤️ Живот на героя: " << hero.health << " | 💀 Живот на врага: " << enemy.health << "\n";

        if (hero.health <= 0) {
            cout << "💀 " << hero.name << " беше победен...\n";
            return;
        }
    }
}

int main() {
    srand(time(0));

    cout << "=== 🐉 Героят и Драконът 🐉 ===\n";
    cout << "Избери тип герой:\n1. Рицар\n2. Магьосник\n3. Крадец\n> ";
    int choice;
    cin >> choice;

    Hero hero;
    hero.name = "Играч";

    if (choice == 1) {
        hero.type = "Рицар";
        hero.health = 120;
        hero.attack = 20;
        hero.defense = 8;
    } else if (choice == 2) {
        hero.type = "Магьосник";
        hero.health = 80;
        hero.attack = 30;
        hero.defense = 4;
    } else {
        hero.type = "Крадец";
        hero.health = 100;
        hero.attack = 18;
        hero.defense = 6;
    }

    cout << "\nТвоят герой е " << hero.type << " с " << hero.health << " живот, атака " << hero.attack << " и защита " << hero.defense << ".\n";

    // Първи враг
    Enemy goblin = {"Гоблин", 50, 10};
    battle(hero, goblin);
    if (hero.health <= 0) return 0;

    // Втори враг
    Enemy orc = {"Орк", 80, 15};
    battle(hero, orc);
    if (hero.health <= 0) return 0;

    // Финален бос
    Enemy dragon = {"Дракон", 150, 25};
    battle(hero, dragon);
    if (hero.health <= 0) return 0;

    cout << "\n🎉 ПОБЕДА! " << hero.name << " победи Дракона и спаси кралството!\n";
    return 0;
}
