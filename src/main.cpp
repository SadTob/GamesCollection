#include <iostream>
#include <set>
#include "game.h"

//TODO: Divide code into more modules (Add pick, generate and remove to a gameOperations file?)

//When loaded, creates set to store all the games
static std::set<Game> games;

//Prompts the user for a game, and then searches every element to see if one matches and can be returned.
static Game pickGame() {
    std::cout << "Enter game title: ";
    std::string title;
    std::cin >> title;
    for (Game game : games) {
        if (game.getTitle() == title) {
            std::cout << "Game found!" << std::endl;
            return game;
        }
    }
    throw std::invalid_argument("Game not found!");
}

//Prompts user to input game details, to create and return a new Game object
static Game generateGame() {
    Game game;
    std::string title;
    std::string genre;
    std::string yearInput;
    int releaseYear = -1;

    std::cout << "Game title: ";
    std::cin >> title;

    std::cout << "Genre: ";
    std::cin >> genre;

    //Tries to cast the year input to a string, prompting a new input until it is valid
    do {
        std::cout << "Release year: ";
        std::cin >> yearInput;
        try {
            releaseYear = stoi(yearInput);
        }catch(std::invalid_argument&) {
            std::cout << "Invalid year! Please enter new year." << std::endl;
        }
    } while (releaseYear == -1);
    game.updateGame(title, genre, releaseYear);
    return game;
}

//Calls the pickGame() function to select a game to be removed, before attempting to erase it from the set.
static void removeGame() {
    try {
        Game game = pickGame();
        games.erase(game);
    } catch (std::invalid_argument& e) {
        std::cout << "Error: " << e.what() << std::endl;
    }
}

//Calls generateGame() to create game details, and then inserts it into the set.
static void addGame() {
    Game game = generateGame();
    games.insert(game);
}

//Prints the title for each game currently in the set.
static void viewGame() {
    for (Game game : games) {
        std::cout << game.getTitle() << std::endl;
    }
}

//Calls pickGame() function to select search term, and then attempts to print associated information.
static void searchGame() {
    try {
        Game game = pickGame();
        std::cout << "Title: " << game.getTitle() <<
                       "\nGenre: " << game.getGenre() <<
                       "\nRelease Year: " << game.getReleaseYear() << std::endl;
    }catch (std::invalid_argument& e) {
        std::cout << "Error: " << e.what() << std::endl;
    }
}

//Tries to remove old version of game from set, before prompting new details to replace it.
static void updateGame() {
    removeGame();
    Game newGame = generateGame();
    games.insert(newGame);

}

//Controls menu selection
static bool menuSelect() {
    //Prints out the menu select screen, with all options
    std::cout << "===== GAMES COLLECTION TRACKER =====\n"
            "[1] Add Game\n"
            "[2] View Games\n"
            "[3] Search Games\n"
            "[4] Update Game\n"
            "[5] Remove Game\n"
            "[6] Exit\n"
            "Select Process: ";
    int selection;
    std::cin >> selection;
    //If the input is not an int, then cin is cleared and characters left in input stream are discarded
    //TODO: Make sure that all characters left in stream are discarded, currently this is not fully functional.
    if (std::cin.fail()) {
        std::cin.clear();
        std::cin.ignore();
    }
    //If the user picked a valid menu option, the respective function is called.
    switch (selection) {
        case 1: {
            addGame();
            return true;
        }
        case 2: {
            viewGame();
            return true;
        }
        case 3: {
            searchGame();
            return true;
        }
        case 4: {
            updateGame();
            return true;
        }
        case 5: {
            removeGame();
            return true;
        }
        case 6: {
            //Returning false prompts main() to exit the loop and ends the application
            return false;
        }
        default: {
            std::cout << "Invalid selection!" << std::endl;
            return true;
        }
    }
}

//For testing purposes, the set is automatically filled with dummy data
static void populateSet() {
    Game minecraft;
    minecraft.updateGame("minecraft","adventure",2009);

    Game fortnite;
    fortnite.updateGame("fortnite","fps",2017);

    Game lucidCats;
    lucidCats.updateGame("lucidCats","survival horror",2026);

    games.insert({minecraft, fortnite, lucidCats});
}

//When the program runs, add dummy data for testing and enter the menu selection loop
int main() {
    populateSet();
    bool repeat = true;
    while (repeat) {
        repeat = menuSelect();
    }
    return 0;
}
