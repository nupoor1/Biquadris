export module ForceEffect;

import Effect;
import BoardComponent;

export class ForceEffect : public Effect {
    public:
        ForceEffect(BoardComponent* component);
        char getEffect() override;
};
