export module StarBlock;

import Block;
import <vector>;

export class StarBlock : public Block {
  public:
    explicit StarBlock(int level);
    Block *clone() const override;
};
