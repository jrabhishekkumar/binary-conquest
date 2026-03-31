#include <iostream>
#include <string>
#include <vector>
#include <cstdlib>
#include <ctime>
#include "game.h"
#include "ai.h"

using namespace std;

int main() {
    srand(time(nullptr));

    cout << "Welcome to Binary Conquest!\n";
    cout << "Enter initial binary string: ";

    string s;
    cin >> s;

    for (char c : s) {
        if (c != '0' && c != '1') {
            cout << "Invalid binary string.\n";
            return 1;
        }
    }

    cout << "Select mode:\n1. Player vs Player\n2. Player vs AI\n";
    int mode;
    cin >> mode;

    int difficulty = 1;
    if (mode == 2) {
        cout << "1. Easy\n2. Hard\n";
        cin >> difficulty;
    }

    int player = 1;

    while (true) {
        vector<string> moves = getAllMoves(s);

        cout << "\nCurrent: " << s << "\n";

        if (moves.empty()) {
            cout << "No moves left!\n";
            cout << (player == 1 ? "Player 2 wins!\n" : "Player 1 wins!\n");
            break;
        }

        cout << "Moves:\n";
        for (int i = 0; i < moves.size(); i++) {
            cout << i + 1 << ". [" << moves[i] << "]\n";
        }

        if (mode == 2 && player == 2) {
            cout << "AI turn...\n";

            if (difficulty == 1) {
                s = moves[rand() % moves.size()];
            } else {
                string move = bestMove(s);
                if (!move.empty()) s = move;
            }

            cout << "AI chose: " << s << "\n";
        } else {
            int choice;
            cout << "Player " << player << " choose: ";
            cin >> choice;

            while (choice < 1 || choice > moves.size()) {
                cout << "Invalid. Try again: ";
                cin >> choice;
            }

            s = moves[choice - 1];
        }

        player = 3 - player;
    }

    return 0;
}