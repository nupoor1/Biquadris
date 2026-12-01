export module Player;

import BoardComponent;
import Block;
import Level;

export class Player {
    BoardComponent *board;
    Block *current;
    Block *next;
    Level *level;
    int score;
    int hiScore;
    bool turnover;

    public:
        Player();
        ~Player();
        Player(const Player& other) = delete;
        Player& operator=(const Player& other) = delete;

        void moveLeft(int times);
        void moveRight(int times);
        void moveDown(int times);
        void rotateCW(int times);
        void rotateCCW(int times);
        void drop();
        void levelUp();
        void levelDown();
        void setBlock(char type);
        int getScore();
        int getHiScore();
        bool isLost();
        BoardComponent& getBoard();
        Level& getLevel();
        Block& getNextBlock();
        virtual char getEffect() = 0;
        void removeEffect(char effect);
};
