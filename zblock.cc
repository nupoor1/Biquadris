export module ZBlock;

import Block;

export class ZBlock : public Block {
  public:
    explicit ZBlock(int level);
    Block *clone() const override;
};
