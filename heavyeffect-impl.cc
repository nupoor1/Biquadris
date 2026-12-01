module HeavyEffect;

import Effect;
import Board;

HeavyEffect::HeavyEffect(BoardComponent* component) {
    this->component = component;
}

bool HeavyEffect::onMove(Block& block) {
    if (component->onMove(block)) {
        return true;
    }

    return false;
}

char HeavyEffect::getEffect() {
    return 'heavy';
}
