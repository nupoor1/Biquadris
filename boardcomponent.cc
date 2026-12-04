export module BoardComponent;

import Block;
import <vector>;

export class BoardComponent {
    public:
        virtual ~BoardComponent();
        virtual void placeBlock(Block &block) = 0;
        virtual bool canFit(Block &block) = 0;
        virtual int clearFullRows() = 0;
        virtual bool isGameOver() = 0;
        virtual bool onMove(Block &block) = 0;
        virtual char visibleType(int row, int col) = 0;
        virtual char getEffect() = 0;
        virtual BoardComponent* removeEffect(char effect) = 0;
        virtual void removeBlock(Block *block) = 0;
};
