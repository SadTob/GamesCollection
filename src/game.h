#ifndef GAMESCOLLECTION_GAME_H
#define GAMESCOLLECTION_GAME_H
#include <string>

//Objects of this class are used to hold information about a single game.
class Game {
    std::string title;
    std::string genre;
    int releaseYear;

public:
    std::string getTitle(){return title;};
    std::string getGenre(){return genre;};
    int getReleaseYear() const{return releaseYear;};
    void updateGame(std::string title, std::string genre, int releaseYear);
};
bool operator<(const Game &g1, const Game &g2);
#endif //GAMESCOLLECTION_GAME_H
