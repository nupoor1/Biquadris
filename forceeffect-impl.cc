module ForceEffect;

import Effect;
import BoardComponent;

ForceEffect::ForceEffect(BoardComponent* component) : Effect{component} {}

char ForceEffect::getEffect() {
    return 'f';
}
