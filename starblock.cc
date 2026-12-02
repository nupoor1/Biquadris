export module StarBlock;

import Block;

export class StarBlock : public Block {
  public:
    explicit StarBlock(int level);
    Block *clone() const override;
};
