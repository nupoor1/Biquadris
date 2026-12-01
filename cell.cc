export module Cell;

export class Cell {
    bool occupied;
    char type;

    friend class Board;

    public:
        void setOccupied(bool occupied) : occupied(occupied);
        void setType(char type) : type(type);
        bool isOccupied();
        char getType();
}
