export module Level2;

import Level;
import Block;
import <vector>;

export class Level2 : public Level {
  public:
    Level2();
    Block *createBlock() override;
};
