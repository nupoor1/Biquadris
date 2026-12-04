export module Level4;

import Level;
import Level3;
import Block;

// Level 3 rules, plus a star block dropped in the centre column after
// every 5 blocks placed in a row without clearing a row.
export class Level4 : public Level3 {
    int placedWithoutClear = 0;

  public:
    Level4();
    bool onBlockPlaced(int rowsCleared) override;
};
