export module Cell;
import Block;

export class Cell {
    bool occupied;
    char type;
    Block *block;

    friend class Board;

    public:
        void setOccupied(bool occupied);
        void setType(char type);
        bool isOccupied();
        char getType();
}
