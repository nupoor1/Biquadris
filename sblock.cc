export module SBlock;

import Block;

export class SBlock : public Block {
  public:
    explicit SBlock(int level);
    Block *clone() const override;
};
