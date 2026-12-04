export module SBlock;

import Block;
import <vector>;

export class SBlock : public Block {
  public:
    explicit SBlock(int level);
    Block *clone() const override;
};
