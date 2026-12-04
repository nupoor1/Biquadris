module Game;

import Observer;
import Player;
import <iostream>;
import <string>;
import Effect;
import BlindEffect;
import HeavyEffect;
import ForceEffect;

using namespace std;

void Game::restart() {
    players[0].restart();
    players[1].restart();
    currentPlayerIndex = 0;
    specialPending = false;
}

Player& Game::currentPlayer() {
    return players[currentPlayerIndex];
}

Player& Game::getPlayer(int index) {
    return players[index];
}

void Game::switchTurn() {
    currentPlayerIndex = 1 - currentPlayerIndex;
}

void Game::drop(int times) {
    Player &player = currentPlayer();
    bool earnedSpecial = false;

    for (int i = 0; i < times; ++i) {
        if (player.isLost()) {
            break;
        }

        player.drop();

        // Record now; the next drop overwrites getLastCleared().
        if (player.getLastCleared() >= 2) {
            earnedSpecial = true;
        }
    }

    checkTurnEnd(earnedSpecial);
}

void Game::checkTurnEnd(bool earnedSpecial) {
    Player &player = currentPlayer();

    if (!player.isTurnOver()) {
        return;
    }

    int cleared = player.getLastCleared();
    player.resetTurnOver();

    player.removeEffect('b');
    player.removeEffect('h');

    if (cleared >= 2 || earnedSpecial) {
        specialPending = true;
    } else {
        switchTurn();
    }
}

bool Game::specialActionPending() const {
    return specialPending;
}

bool Game::applySpecialAction(const string &action, char forcedBlock) {
    if (!specialPending) {
        return false;
    }

    Player &opponent = players[1 - currentPlayerIndex];

    if (action == "blind") {
        opponent.addEffect('b');
    } else if (action == "heavy") {
        opponent.addEffect('h');
    } else if (action == "force") {
        if (!opponent.setBlock(forcedBlock)) {
            return false;
        }
    } else {
        return false;
    }

    specialPending = false;
    switchTurn();
    return true;
}

bool Game::isOver() {
    return players[0].isLost() || players[1].isLost();
}

int Game::winner() {
    if (players[0].isLost()) {
        return 1;
    }

    if (players[1].isLost()) {
        return 0;
    }

    return -1;
}

void Game::render() {
    notifyObservers();
}
