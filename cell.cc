export module Cell;

import Block;

export class Cell {
    bool occupied;
    char type;
    // non owning - Player owns the Block
    Block *block;

    friend class Board;

    public:
        Cell();
        void setOccupied(bool occupied);
        void setType(char type);
        bool isOccupied() const;
        char getType() const;
};
