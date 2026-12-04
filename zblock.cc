export module ZBlock;

import Block;
import <vector>;

export class ZBlock : public Block {
  public:
    explicit ZBlock(int level);
    Block *clone() const override;
};
