export module LBlock;

import Block;
import <vector>;

export class LBlock : public Block {
  public:
    explicit LBlock(int level);
    Block *clone() const override;
};
