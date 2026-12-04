export module Board;

import Cell;
import BoardComponent;
import Block;
import <vector>;

export class Board : public BoardComponent {
    Cell cells[18][11];

    public:
        ~Board();
        void placeBlock(Block &block) override;
        bool canFit(Block &block) override;
        int clearFullRows() override;
        bool isGameOver() override;
        bool onMove(Block &block) override;
        char visibleType(int row, int col) override;
        char getEffect() override;
        void removeBlock(Block *block) override;
        BoardComponent* removeEffect(char effect) override;
};
