#include <iostream>
#include <cstdlib>
#include <ctime>
using namespace std;

int spin() {
    return rand() % 7 + 1;  // числа 1-7
}

int main() {
    srand(time(0));
    int money = 100;
    cout << "=== Казино: Слот машина ===\n";
    cout << "Имаш " << money << " лева.\n";

    while (money > 0) {
        cout << "Въведи залог (0 за край): ";
        int bet; cin >> bet;
        if (bet == 0) break;
        if (bet > money) {
            cout << "Нямаш толкова пари!\n";
            continue;
        }

        int a = spin();
        int b = spin();
        int c = spin();

        cout << "Резултат: [" << a << "] [" << b << "] [" << c << "]\n";

        if (a == b && b == c) {
            int win = bet * 10;
            cout << "Поздравления! Спечели " << win << " лева!\n";
            money += win;
        } else if (a == b || b == c || a == c) {
            int win = bet * 2;
            cout << "Близо! Спечели " << win << " лева!\n";
            money += win;
        } else {
            cout << "Загуби залога.\n";
            money -= bet;
        }

        cout << "Имаш " << money << " лева.\n";
    }

    cout << "Край на играта. Оставащи пари: " << money << "\n";
    return 0;
}
