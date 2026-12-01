module Player;

import BoardComponent;
import Block;
import Level;

int Player::getScore() {
    return score;
}

int Player::getHiScore() {
    return hiscore;
}

BoardComponent& Player::getBoard() {
    return *board;
}

bool Player::isLost() {
    return board->isGameOver();
}
