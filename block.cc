export module Block;

import <vector>;

export struct Position {
    int row;
    int col;
};

export class Block {
    char type;
    int level;
    int cellsRemaining;
    int heaviness;
    std::vector<Position> cells;

    void rotate(bool clockwise);

  protected:
    Block(char type, int level, const std::vector<Position> &cells);
    Block(const Block &other) = default;

  public:
    // Row of the bottom left cell when a block spawns (first visible row).
    static constexpr int spawnRow = 3;

    virtual ~Block();
    Block &operator=(const Block &other) = delete;

    // polymorphic copy - used to test a move/rotation before committing it
    // Caller owns the returned pointer and must delete it.
    virtual Block *clone() const = 0;

    void shift(int dRow, int dCol);
    void moveLeft();
    void moveRight();
    void moveDown();
    void rotateCW();
    void rotateCCW();

    char getType() const;
    int getLevel() const;
    const std::vector<Position> &getCells() const;

    int getHeaviness() const;
    void setHeaviness(int extraRows);

    // Full-block bonus support: call once per cell cleared from the board.
    // returns true when the last cell of this block has just been cleared.
    bool loseCell();
    int getCellsRemaining() const;
    bool isCleared() const;
    int getPoints() const; // (level + 1)^2
    virtual bool tick();
};
