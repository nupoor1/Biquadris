module HeavyEffect;

import Effect;
import BoardComponent;
import Block;
import <vector>;

HeavyEffect::HeavyEffect(BoardComponent* component) : Effect{component} {}

bool HeavyEffect::onMove(Block& block) {
    if (component->onMove(block)) {
        return true;
    }

    for (int i = 0; i < 2; ++i) {
        Block *temp = block.clone();
        temp->moveDown();
        bool fits = component->canFit(*temp);
        delete temp;

        if (!fits) {
            return true;
        }
        
        block.moveDown();
    }

    return false;
}

char HeavyEffect::getEffect() {
    return 'h';
}
