#include <iostream>
#include <cassert>
#include "game.h"
#include "ai.h"

using namespace std;

int main() {
    assert(canWin("101") == true);
    assert(canWin("1111") == false);

    cout << "canWin('101') = " << canWin("101") << "\n";
    cout << "canWin('1111') = " << canWin("1111") << "\n";
    cout << "canWin('10101') = " << canWin("10101") << "\n";

    cout << "All tests passed.\n";
    return 0;
}