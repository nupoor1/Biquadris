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

void Player::removeEffect(char effect) {
    BoardComponent *current = board;
    Effect *prev = nullptr;

    while (current != nullptr) {
        Effect *effect = static_cast<Effect*>(current);

        if (effect->getEffect() == effect) {
            BoardComponent* next = effect->removeStack();

            if (prev == nullptr) {
                board = next;
            } else {
                prev->setComponent(next);
            }

            delete effect;
            return;
        }

        prev = effect;
        current = effect->getComponent();
    }
}
