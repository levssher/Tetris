#include "Menu.h"
#include "Colors.h"
#include "Keyboard.h"
#include <iostream>

using std::cout;

void Menu::showMainMenu() const {
    clearScreen();
    gotoxy(25, 5);
    cout << "TETRIS BATTLE";
    gotoxy(15, 8);
    cout << "(1) Start a new game: Human vs Human";
    gotoxy(15, 9);
    cout << "(2) Start a new game: Human vs Computer";
    gotoxy(15, 10);
    cout << "(3) Start a new game: Computer vs Computer";
    // (4) only if a paused game exists
    if (game != nullptr) {
        gotoxy(15, 11);
        cout << "(4) Continue a paused game";
    }
    gotoxy(15, 12);
    cout << "(5) Toggle Color Mode (Colors: " << (Colors::isEnabled() ? "ON" : "OFF") << ")";
    gotoxy(15, 14);
    cout << "(8) Present instructions and keys";
    gotoxy(15, 15);
    cout << "(9) EXIT";
    gotoxy(15, 18);
    cout << "Choose an option: ";
    cout << std::flush;
}

bool Menu::askLevel(const char* who, Game::PlayerKind& level) const {
    clearScreen();
    gotoxy(22, 7);
    cout << "Choose the level of " << who << ":";
    gotoxy(22, 9);
    cout << "(1) BEST";
    gotoxy(22, 10);
    cout << "(2) GOOD";
    gotoxy(22, 11);
    cout << "(3) NOVICE";
    gotoxy(22, 13);
    cout << "ESC - back to the menu";
    cout << std::flush;

    while (true) {
        int raw = Keyboard::readKey();
        if (raw == Keyboard::END_OF_INPUT || raw == Keyboard::ESC_KEY) {
            return false;
        }
        if (raw == '1') {
            level = Game::PlayerKind::Best;
            return true;
        }
        if (raw == '2') {
            level = Game::PlayerKind::Good;
            return true;
        }
        if (raw == '3') {
            level = Game::PlayerKind::Novice;
            return true;
        }
    }
}

// Deletes any unfinished game and starts a fresh one.
void Menu::startNewGame(Game::PlayerKind left, Game::PlayerKind right) {
    delete game;
    game = new Game(left, right);
    playCurrentGame();
}

// Does nothing when there is no paused game (option 4 is not even shown then).
void Menu::continueGame() {
    if (game != nullptr) {
        playCurrentGame();
    }
}

// Runs the game until it is paused (ESC) or finished. A paused game is kept so that
// "Continue" resumes the same object; a finished game is deleted.
void Menu::playCurrentGame() {
    clearScreen();
    Game::Result result = game->run();
    if (result == Game::Result::Finished) {
        clearScreen();
        gotoxy(33, 8);
        cout << "GAME OVER";
        gotoxy(30, 10);
        switch (game->getWinner()) {
            case Game::Winner::Player1: cout << "Player 1 WINS!"; break;
            case Game::Winner::Player2: cout << "Player 2 WINS!"; break;
            case Game::Winner::Tie:     cout << "It's a TIE!";   break;
        }
        gotoxy(14, 12);
        cout << "Player 1:  Score " << game->getScore1() << "   Lines cleared " << game->getLines1();
        gotoxy(14, 13);
        cout << "Player 2:  Score " << game->getScore2() << "   Lines cleared " << game->getLines2();
        gotoxy(22, 16);
        cout << "Press any key to return to the menu";
        cout << std::flush;
        while (check_kbhit() && Keyboard::readKey() != Keyboard::END_OF_INPUT) {
            // drop keys still queued from the game
        }
        Keyboard::readKey();
        delete game;
        game = nullptr;
    }
}

void Menu::showInstructions() const {
    clearScreen();
    gotoxy(28, 1);
    cout << "INSTRUCTIONS AND KEYS";

    gotoxy(5, 3);
    cout << "Player 1 (left board)";
    gotoxy(5, 5);
    cout << "LEFT ............ A";
    gotoxy(5, 6);
    cout << "RIGHT ........... D";
    gotoxy(5, 7);
    cout << "ROTATE clockwise  W";
    gotoxy(5, 8);
    cout << "ROTATE counter .. Q";
    gotoxy(5, 9);
    cout << "SOFT DROP (2) ... S";
    gotoxy(5, 10);
    cout << "HARD DROP ....... X";

    gotoxy(45, 3);
    cout << "Player 2 (right board)";
    gotoxy(45, 5);
    cout << "LEFT ............ J";
    gotoxy(45, 6);
    cout << "RIGHT ........... L";
    gotoxy(45, 7);
    cout << "ROTATE clockwise  I";
    gotoxy(45, 8);
    cout << "ROTATE counter .. U";
    gotoxy(45, 9);
    cout << "SOFT DROP (2) ... K";
    gotoxy(45, 10);
    cout << "HARD DROP ....... M";

    gotoxy(5, 13);
    cout << "Score: 1 line = 100, 2 lines = 300, 3 lines = 500, 4 lines = 800";
    gotoxy(5, 14);
    cout << "Hard drop = +20 points (soft drop gives none)";
    gotoxy(5, 15);
    cout << "Garbage sent: 2 lines = 1, 3 lines = 2, 4 lines = 4";
    gotoxy(5, 16);
    cout << "The first player to top out loses. ESC pauses the game.";
    gotoxy(5, 17);
    cout << "Computer levels: BEST, GOOD and NOVICE (from the strongest to the weakest).";
    gotoxy(5, 18);
    cout << "Against the computer you play on the left with Player 1 keys.";

    gotoxy(5, 19);
    cout << "DRILL (V): drills its column to the floor, no steering after it hits.";
    gotoxy(5, 20);
    cout << "LASER (single *): clears the row it lands on, sends no garbage.";

    gotoxy(22, 22);
    cout << "Press any key to return to the menu";
    cout << std::flush;
    Keyboard::readKey();
}

void Menu::run() {
    bool exitRequested = false;
    while (!exitRequested) {
        showMainMenu();
        int raw = Keyboard::readKey();
        if (raw == Keyboard::END_OF_INPUT) {
            break;
        }
        char key = static_cast<char>(raw);
        switch (key) {
            case '1':
                startNewGame(Game::PlayerKind::Human, Game::PlayerKind::Human);
                break;
            case '2': {
                Game::PlayerKind level;
                if (askLevel("the computer", level)) {
                    startNewGame(Game::PlayerKind::Human, level);
                }
                break;
            }
            case '3': {
                Game::PlayerKind left;
                Game::PlayerKind right;
                if (askLevel("the left computer", left) && askLevel("the right computer", right)) {
                    startNewGame(left, right);
                }
                break;
            }
            case '4':
                continueGame();
                break;
            case '5':
                Colors::toggle();
                break;
            case '8':
                showInstructions();
                break;
            case '9':
                exitRequested = true;
                break;
            default:   // any other key: just redraw the menu
                break;
        }
    }
}
