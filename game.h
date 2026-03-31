#ifndef GAME_H
#define GAME_H

#include <string>
#include <vector>

bool hasPair(const std::string &s);
std::vector<std::string> getPairRemovals(const std::string &s);
std::vector<std::string> getFlips(const std::string &s);
std::vector<std::string> getAllMoves(const std::string &s);

#endif