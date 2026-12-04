export module Level1;

import Level;
import Block;

// S and Z at 1/12 each, other blocks at 1/6 each.
export class Level1 : public Level {
  public:
    Level1();
    Block *createBlock() override;
};
