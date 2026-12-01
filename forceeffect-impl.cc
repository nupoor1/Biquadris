module ForceEffect;

import Effect;
import Player;

ForceEffect::ForceEffect(BoardComponent* component) {
    this->component = component;
}

void ForceEffect::change(Player& opponent, char type) {
    opponent.setBlock(type);
}

char ForceEffect::getEffect() {
    return 'force';
}
