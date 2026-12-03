module ForceEffect;

import Effect;
import Player;

ForceEffect::ForceEffect(BoardComponent* component) {
    this->component = component;
}

bool ForceEffect::change(Player& opponent, char type) {
    return opponent.setBlock(type);
}

char ForceEffect::getEffect() {
    return 'f';
}
