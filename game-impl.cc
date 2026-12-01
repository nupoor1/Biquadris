module game;

import Observer;
import Player;
import CommandInterpreter;
import <iostream>;
import <string>;

using namespace std;

Game::~Game() {
    delete commandInterpreter;
}

void Game::play() {
    string input;
    bool gamegoing = true;

    while (gamegoing) {
        if (currentPlayer().isLost() || !(cin >> input)) {
            gamegoing = false;
        } else {
            commandInterpreter->parse(input);
            bool droppedblock = commandInterpreter->execute(*this);

            if (droppedblock) {
                switchTurn();

                if (currentPlayer().isLost) {
                    gamegoing = false
                }
            }
        }
    }
}

void Game::restart() {
    players[0].restart();
    players[1].restart();
    currentPlayerIndex = 0;

    notifyObservers();
}

Player& Game::currentPlayer() {
    return players[currentPlayerIndex];
}

Player& Game::getPlayer(int index) {
    return players[index];
}

void Game::switchTurn() {
    currentPlayerIndex = 1 - currentPlayerIndex;

    notifyObservers();
}
