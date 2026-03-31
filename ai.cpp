#include "ai.h"
#include "game.h"
#include <unordered_map>
#include <vector>

using namespace std;

static unordered_map<string, bool> memo;

bool canWin(const string &s) {
    auto it = memo.find(s);
    if (it != memo.end()) return it->second;

    vector<string> pairMoves = getPairRemovals(s);
    vector<string> moves;

    // Add pair moves
    moves.insert(moves.end(), pairMoves.begin(), pairMoves.end());

    // Flip only if no pair exists
    if (pairMoves.empty() && s.size() >= 2) {
        vector<string> flipMoves = getFlips(s);
        moves.insert(moves.end(), flipMoves.begin(), flipMoves.end());
    }

    // No moves → losing
    if (moves.empty()) return memo[s] = false;

    // Try to find winning move
    for (const string &next : moves) {
        if (!canWin(next)) {
            return memo[s] = true;
        }
    }

    return memo[s] = false;
}

string bestMove(const string &s) {
    vector<string> moves = getAllMoves(s);

    for (const string &next : moves) {
        if (!canWin(next)) return next;
    }

    // Safe fallback (never return same state)
    for (const string &next : moves) {
        if (next != s) return next;
    }

    return "";
}