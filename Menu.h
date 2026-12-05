#pragma once
#include "Game.h"

class Menu {
    Game* game = nullptr;            // null = no game exists

    void showMainMenu() const;
    void startNewGame();
    void continueGame();
    void showInstructions() const;
    void playCurrentGame();          // runs the game, then pauses or ends it
    void clearScreen() const {
        clrscr();
    }

public:
    Menu() = default;
    ~Menu() { // deletes the game, if one still exists
        delete game;
    }

    Menu(const Menu&) = delete;      // copying would cause a double delete, so we don't allow it
    Menu& operator=(const Menu&) = delete; //niether this

    void run();                      // the main menu loop
};

