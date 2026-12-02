export module JBlock;

import Block;

export class JBlock : public Block {
  public:
    explicit JBlock(int level);
    Block *clone() const override;
};
