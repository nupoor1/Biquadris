export module Level4;

import Level;
import Level3;
import Block;
import <vector>;

export class Level4 : public Level3 {
    int placedWithoutClear = 0;

  public:
    Level4();
    bool onBlockPlaced(int rowsCleared) override;
};
