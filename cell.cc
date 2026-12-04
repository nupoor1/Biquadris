export module Cell;

import Block;
import <vector>;

export class Cell {
    bool occupied;
    char type;
    // non owning - Player owns the Block
    Block *block;

    public:
        Cell();
        void setOccupied(bool occupied);
        void setType(char type);
        bool isOccupied() const;
        char getType() const;
        void setBlock(Block *block);
        Block *getBlock() const;
        void clear();
};
