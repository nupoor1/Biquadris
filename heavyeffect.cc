export module HeavyEffect;

import Effect;
import Board;

export class HeavyEffect : public Effect {
    public:
        HeavyEffect(BoardComponent* component);
        bool onMove(Block& block) override;
        char getEffect() override;
};
