#include <iostream>
#include <string>
#include <cstdlib>
#include <ctime>
using namespace std;

int heroHealth = 100;
bool hasMagicSword = false;

void battle(string enemyName, int enemyHealth, int enemyAttack) {
    cout << "\n⚔ Среща с " << enemyName << "!\n";
    while (heroHealth > 0 && enemyHealth > 0) {
        int heroDamage = rand() % 20 + 5;
        if (hasMagicSword) heroDamage += 10;  // магически меч увеличава щетите

        enemyHealth -= heroDamage;
        cout << "Удряш " << enemyName << " за " << heroDamage << " щети.\n";

        if (enemyHealth <= 0) {
            cout << "Победи " << enemyName << "!\n";
            return;
        }

        int enemyDamage = rand() % enemyAttack + 5;
        heroHealth -= enemyDamage;
        cout << enemyName << " те удря за " << enemyDamage << " щети.\n";
        cout << "Твоят живот: " << heroHealth << "\n";

        if (heroHealth <= 0) {
            cout << "Погина в битка...\n";
            exit(0);
        }
    }
}

void forest() {
    cout << "\nВлизаш в тъмна гора. Виждаш два пътя.\n";
    cout << "1. Ляв път\n2. Десен път\n> ";
    int choice; cin >> choice;

    if (choice == 1) {
        cout << "Срещаш приказно същество, което ти дава магически меч!\n";
        hasMagicSword = true;
    } else {
        cout << "Попадаш в капан и губиш здраве.\n";
        heroHealth -= 30;
        cout << "Твоят живот е сега: " << heroHealth << "\n";
        if (heroHealth <= 0) {
            cout << "Погина в гората...\n";
            exit(0);
        }
    }

    cout << "Докато продължаваш, идва вълк!\n";
    battle("вълк", 50, 15);
}

void castle() {
    cout << "\nПристигаш пред замък. Вратата е заключена.\n";
    cout << "1. Почукваш\n2. Пробваш да влезеш през прозореца\n> ";
    int choice; cin >> choice;

    if (choice == 1) {
        cout << "Вратарят те пуска и ти дава карта на съкровището.\n";
    } else {
        cout << "Падаш и се нараняваш.\n";
        heroHealth -= 20;
        cout << "Твоят живот е сега: " << heroHealth << "\n";
        if (heroHealth <= 0) {
            cout << "Погина при падането...\n";
            exit(0);
        }
    }

    cout << "В двора се появява пазач!\n";
    battle("пазач", 60, 18);
}

int main() {
    srand(time(0));

    cout << "=== Текстово приключение ===\n";
    cout << "Започваш с 100 живот.\n";
    cout << "Избери: 1. Гора  2. Замък\n> ";
    int choice; cin >> choice;

    if (choice == 1) forest();
    else castle();

    cout << "\nСлед приключенията ти, идва последна битка с дракон!\n";
    battle("дракон", 120, 25);

    cout << "\n🎉 Поздравления! Оцелял си и победил дракона!\n";
    return 0;
}
