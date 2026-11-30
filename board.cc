export module board;

import cell;
import boardcomponent;

class Board : public BoardComponent {
    Cell cells[18][11];

    public:
        void placeBlock(Block &block) override;
        int clearFullRows() override;
        bool isGameOver() override;
}
