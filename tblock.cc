export module TBlock;

import Block;

export class TBlock : public Block {
  public:
    explicit TBlock(int level);
    Block *clone() const override;
};
