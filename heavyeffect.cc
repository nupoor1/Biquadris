export module HeavyEffect;

import Effect;
import BoardComponent;
import Block;
import <vector>;

export class HeavyEffect : public Effect {
    public:
        HeavyEffect(BoardComponent* component);
        bool onMove(Block& block) override;
        char getEffect() override;
};
