export module HeavyEffect;

import Effect;
import BoardComponent;
import Block;

export class HeavyEffect : public Effect {
    public:
        HeavyEffect(BoardComponent* component);
        bool onMove(Block& block) override;
        char getEffect() override;
};
