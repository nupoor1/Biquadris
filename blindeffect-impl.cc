module BlindEffect;

import Effect;

BlindEffect::BlindEffect(BoardComponent* component) {
    this->component = component;
}

char BlindEffect::visibleType(int row, int col) {
    if (row >= 3 && row <= 12 && col >= 3 && col <= 9) {
        return '?';
    }

    return visibleType(row, col);
}

char BlindEffect::getEffect() {
    return 'blind';
}
