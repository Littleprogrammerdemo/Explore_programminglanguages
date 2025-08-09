#include <iostream>
#include <thread>
#include <chrono>
using namespace std;

int main() {
    string track = "----------";
    for (int i = 0; i < track.size(); i++) {
        track[i] = '🏎';
        cout << track << endl;
        this_thread::sleep_for(chrono::milliseconds(300));
        track[i] = '-';
        system("clear"); // На Windows ползвай "cls"
    }
    cout << "Финал! 🏁" << endl;
}
