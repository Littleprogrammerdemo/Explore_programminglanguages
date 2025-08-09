
#include <iostream>
#include <vector>
#include <string>
#include <random>
#include <ctime>
#include <algorithm>

using namespace std;
static std::mt19937 rng((unsigned)time(nullptr));
int ri(int a,int b){ return std::uniform_int_distribution<int>(a,b)(rng); }

const int N = 10;
enum Cell { WATER=0, SHIP=1, HIT=2, MISS=3 };

struct Board {
    vector<vector<int>> g;
    Board(){ g.assign(N, vector<int>(N, WATER)); }
    void print_own(){
        cout << "Твоето поле:\n  ";
        for(int c=0;c<N;c++) cout << c << " ";
        cout << "\n";
        for(int r=0;r<N;r++){
            cout << r << " ";
            for(int c=0;c<N;c++){
                if(g[r][c]==WATER) cout<<"~ ";
                else if(g[r][c]==SHIP) cout<<"S ";
                else if(g[r][c]==HIT) cout<<"X ";
                else if(g[r][c]==MISS) cout<<"o ";
            }
            cout << "\n";
        }
    }
    void print_enemy(){
        cout << "Вражеско поле (това, което виждаш):\n  ";
        for(int c=0;c<N;c++) cout << c << " ";
        cout << "\n";
        for(int r=0;r<N;r++){
            cout << r << " ";
            for(int c=0;c<N;c++){
                if(g[r][c]==HIT) cout<<"X ";
                else if(g[r][c]==MISS) cout<<"o ";
                else cout<<"~ ";
            }
            cout << "\n";
        }
    }
};

bool place_ship(Board &b, int r, int c, int len, bool horizontal){
    if(horizontal){
        if(c+len > N) return false;
        for(int i=0;i<len;i++) if(b.g[r][c+i]!=WATER) return false;
        for(int i=0;i<len;i++) b.g[r][c+i]=SHIP;
    } else {
        if(r+len > N) return false;
        for(int i=0;i<len;i++) if(b.g[r+i][c]!=WATER) return false;
        for(int i=0;i<len;i++) b.g[r+i][c]=SHIP;
    }
    return true;
}

void random_place_all(Board &b){
    vector<int> ships = {5,4,3,3,2}; // стандартни кораби
    for(int len: ships){
        bool placed=false;
        for(int tries=0; tries<200 && !placed; ++tries){
            int r=ri(0,N-1), c=ri(0,N-1);
            bool hor = ri(0,1)==1;
            placed = place_ship(b,r,c,len,hor);
        }
        if(!placed){
            // ако не успее да сложи (много рядко), изчисти и започни отначало
            b = Board();
            random_place_all(b);
            return;
        }
    }
}

bool all_ships_sunk(const Board &b){
    for(int r=0;r<N;r++) for(int c=0;c<N;c++) if(b.g[r][c]==SHIP) return false;
    return true;
}

bool attack(Board &target, int r, int c){
    if(r<0||r>=N||c<0||c>=N) return false;
    if(target.g[r][c]==SHIP){ target.g[r][c]=HIT; return true; }
    if(target.g[r][c]==WATER){ target.g[r][c]=MISS; return false; }
    // ако вече е hit/miss, treat as miss (no change)
    return false;
}

int main(){
    cout << "=== Морски шах (Battleship) ===\n";
    Board player, enemy;
    random_place_all(player);
    random_place_all(enemy);

    // Опция: позволи на човека да поставя ръчно? за краткост използваме случайно
    cout << "Корабите бяха разпределени случайно. Успех!\n";

    vector<pair<int,int>> ai_candidates;
    for(int r=0;r<N;r++) for(int c=0;c<N;c++) ai_candidates.push_back({r,c});
    shuffle(ai_candidates.begin(), ai_candidates.end(), rng);

    while(true){
        // Играч
        enemy.print_enemy();
        player.print_own();
        cout << "\nТвой ход! Въведи ред и колона (пример: 3 5): ";
        int r,c;
        if(!(cin>>r>>c)){ cout << "Невалиден вход. Край.\n"; break; }
        bool hit = attack(enemy, r, c);
        if(hit) cout << "Удари! X\n";
        else cout << "Мина. o\n";
        if(all_ships_sunk(enemy)){ cout << "Честито! Победи врага!\n"; break; }

        // AI ход
        auto ai_move = ai_candidates.back();
        ai_candidates.pop_back();
        bool ai_hit = attack(player, ai_move.first, ai_move.second);
        cout << "AI стреля в " << ai_move.first << "," << ai_move.second << " -> ";
        if(ai_hit) cout << "Удари!\n"; else cout << "Мина.\n";
        if(all_ships_sunk(player)){ cout << "За съжаление, твоите кораби са потопени. Загуба.\n"; break; }
    }
    cout << "Край на играта.\n";
    return 0;
}
