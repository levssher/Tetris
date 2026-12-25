#pragma once
#include "Game.h"

class Menu {
    Game* game = nullptr;            // null = no game exists

    void showMainMenu() const;
    // Asks for a computer level; false if the user backed out with ESC.
    bool askLevel(const char* who, Game::PlayerKind& level) const;
    void startNewGame(Game::PlayerKind left, Game::PlayerKind right);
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

    Menu(const Menu&) = delete;      // copying would cause a double delete, so it is not allowed
    Menu& operator=(const Menu&) = delete;

    void run();                      // the main menu loop
};

