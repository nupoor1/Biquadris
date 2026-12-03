module Game;

import Observer;
import Player;
import CommandInterpreter;
import <iostream>;
import <string>;
import Effect;
import BlindEffect;
import HeavyEffect;
import ForceEffect;

using namespace std;

Game::~Game() {
    delete commandInterpreter;
}

void Game::play() {
    string input;

    while (cin >> input) {
        currentPlayer().removeEffect('b');
        currentPlayer().removeEffect('h');
        
        commandInterpreter->parse(input);
        bool droppedblock = commandInterpreter->execute(*this);
        
        if (droppedblock) {
            if (currentPlayer().isLost()) {
                string playagain;

                cout << "Player " << 1 - currentPlayerIndex << " wins!" << endl;
                cout << "Play again? 'Y' for yes, anything else to exit. ";

                cin >> playagain;

                if (playagain == "Y") {
                    switchTurn();
                    restart();
                } else {
                    return;
                }
            }

            switchTurn();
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

void Game::applySpecialAction(string action) {
    Player& opponent = players[1 - currentPlayerIndex];

    if (action == "blind") {
        opponent.addEffect('b');
    } else if (action == "heavy") {
        opponent.addEffect('h');
    } else if (action == "force") {
        char block;

        while (cin >> block) {
            if (block == 'I' || block == 'J' || block == 'L' ||block == 'O' || block == 'S' || block == 'Z' || 
                block == 'T' || block == '*') {
                opponent.setBlock(block);

                break;
            } else {
                cout << "Invalid input. Please try again with a valid block." << endl;
            }
        }
    } else {
        cout << "Invalid special action. Please try again with a valid effect." << endl;
    }
}
