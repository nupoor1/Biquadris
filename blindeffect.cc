export module BlindEffect;

import Effect;

export class BlindEffect : public Effect {
    public:
        BlindEffect(BoardComponent* component);
        char visibleType(int row, int col) override;
        char getEffect() override;
};
