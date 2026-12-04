export module Player;

import BoardComponent;
import Board;
import Block;
import Level;
import LevelFactory;
import Effect;
import BlindEffect;
import HeavyEffect;
import ForceEffect;

export class Player {
    BoardComponent *board;
    Block *current;
    Block *next;
    Level *level;
    int score;
    int hiScore;
    bool turnover;
    int lastCleared;
    int startLevel;
    std::vector<Block*> placed;

    public:
        Player() : board(new Board()), current(nullptr), next(nullptr), level(nullptr), score(0), hiScore(0), turnover(false),
                    lastCleared(0), startLevel(0) {};

        bool isTurnOver() const;
        int getLastCleared() const;
        void resetTurnOver();
        ~Player();
        Player(const Player& other) = delete;
        Player& operator=(const Player& other) = delete;

        void moveLeft(int times);
        void moveRight(int times);
        void moveDown(int times);
        void rotateCW(int times);
        void rotateCCW(int times);
        void drop();
        void restart();
        void levelUp();
        void levelDown();
        bool setBlock(char type);
        int getScore();
        int getHiScore();
        bool isLost();
        BoardComponent& getBoard();
        Level& getLevel();
        Block& getNextBlock();
        void removeEffect(char effect);
        void addEffect(char effect);
        void setstartLevel(int n);
};
