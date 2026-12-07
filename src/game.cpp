#include "game.h"

//Sets the values of all fields for the Game object that it is called on.
void Game::updateGame(std::string title, std::string genre, int year) {
    this->title = title;
    this->genre = genre;
    this->releaseYear = year;
}

//Games are ordered by release year, which is needed for the set to order the games without throwing an error.
bool operator<(const Game &g1, const Game &g2) {

    return g1.getReleaseYear() < g2.getReleaseYear();
}


