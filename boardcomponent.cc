export module BoardComponent;

class BoardComponent {
    public:
        virtual ~BoardComponent();
        void placeBlock(Block &block) = 0;
        bool canFit(Block &block) = 0;
        int clearFullRows() = 0;
        bool isGameOver() = 0;
        void dropStar() = 0;
        void onMove(Block &block) = 0;
        char visibleType(int row, int col) = 0;
}
