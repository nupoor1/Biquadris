export module Effect;

import BoardComponent;
import Block;

export class Effect : public BoardComponent {
    protected:
        BoardComponent* component;

    public:
        Effect(BoardComponent* component);
        virtual ~Effect();
        void placeBlock(Block &block) override;
        bool canFit(Block &block) override;
        int clearFullRows() override;
        bool isGameOver() override;
        void dropStar() override;
        void removeBlock(Block *block) override;
        virtual bool onMove(Block& block) = 0;
        virtual char visibleType(int row, int col) = 0;
        BoardComponent* setComponent(BoardComponent* component);
        BoardComponent* getComponent();
        BoardComponent* removeStack();
        BoardComponent* removeEffect(char effect) override;
}
