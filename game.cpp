#include "game.h"
#include <vector>
#include <unordered_set>

using namespace std;

bool hasPair(const string &s) {
    for (size_t i = 1; i < s.size(); ++i) {
        if (s[i] != s[i - 1]) return true;
    }
    return false;
}

vector<string> getPairRemovals(const string &s) {
    vector<string> moves;

    for (size_t i = 0; i + 1 < s.size(); ++i) {
        if (s[i] != s[i + 1]) {
            moves.push_back(s.substr(0, i) + s.substr(i + 2));
        }
    }
    return moves;
}

vector<string> getFlips(const string &s) {
    vector<string> moves;

    if (s.size() < 2) return moves;

    for (size_t i = 0; i < s.size(); ++i) {
        string t = s;
        t[i] = (t[i] == '0') ? '1' : '0';
        moves.push_back(t);
    }

    return moves;
}

vector<string> getAllMoves(const string &s) {
    vector<string> moves;
    unordered_set<string> seen;

    auto add = [&](const vector<string>& v) {
        for (const string &m : v) {
            if (m != s && seen.insert(m).second) {
                moves.push_back(m);
            }
        }
    };

    vector<string> pair = getPairRemovals(s);
    add(pair);

    // Flip only if no pair exists
    if (pair.empty() && s.size() >= 2) {
        vector<string> flip = getFlips(s);
        add(flip);
    }

    return moves;
}