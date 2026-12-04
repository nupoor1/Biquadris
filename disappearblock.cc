export module DisappearBlock;

import Block;
import <vector>;

// Keeps the inner block's letter (I/J/L/O/S/Z/T) so the display is unchanged.
export class DisappearBlock : public Block {
    int turnsLeft;

    DisappearBlock(const DisappearBlock &other) = default;

  public:
    // Takes ownership of shape and then copies then deletes it.
    explicit DisappearBlock(Block *shape);
    Block *clone() const override;
    bool tick() override;
};
