module BlindEffect;

import Effect;
import BoardComponent;

BlindEffect::BlindEffect(BoardComponent* component) : Effect{component} {}

char BlindEffect::visibleType(int row, int col) {
    if (row >= 3 && row <= 12 && col >= 3 && col <= 9) {
        return '?';
    }

    return component->visibleType(row, col);
}

char BlindEffect::getEffect() {
    return 'b';
}
