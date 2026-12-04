export module Level1;

import Level;
import Block;

export class Level1 : public Level {
  public:
    Level1();
    Block *createBlock() override;
};
