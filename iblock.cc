export module IBlock;

import Block;
import <vector>;

export class IBlock : public Block {
  public:
    explicit IBlock(int level);
    Block *clone() const override;
};
