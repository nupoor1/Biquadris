export module OBlock;

import Block;
import <vector>;

export class OBlock : public Block {
  public:
    explicit OBlock(int level);
    Block *clone() const override;
};
