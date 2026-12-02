export module IBlock;

import Block;

export class IBlock : public Block {
  public:
    explicit IBlock(int level);
    Block *clone() const override;
};
