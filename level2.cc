export module Level2;

import Level;
import Block;

// All seven blocks at equal odds.
export class Level2 : public Level {
  public:
    Level2();
    Block *createBlock() override;
};
