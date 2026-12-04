export module Effect;

import BoardComponent;
import Block;
import <vector>;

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
        bool onMove(Block& block) override;
        char visibleType(int row, int col) override;
        void removeBlock(Block *block) override;
        BoardComponent* setComponent(BoardComponent* component);
        BoardComponent* getComponent();
        BoardComponent* removeStack();
        BoardComponent* removeEffect(char effect) override;
};
