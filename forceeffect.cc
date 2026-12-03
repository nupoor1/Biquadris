export module ForceEffect;

import Effect;
import Player;

export class ForceEffect : public Effect {
    public:
        ForceEffect(BoardComponent* component);
        static bool change(Player& opponent, char type);
        char getEffect() override;
};
