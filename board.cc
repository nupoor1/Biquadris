export module Board;

import Cell;
import BoardComponent;
import Block;

export class Board : public BoardComponent {
    Cell cells[18][11];

    public:
        void placeBlock(Block &block) override;
        bool canFit(Block &block) override;
        int clearFullRows() override;
        bool isGameOver() override;
        void dropStar() override;
        void onMove(Block &block) override;
        char visibleType(int row, int col) override;
};
