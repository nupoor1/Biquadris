export module cell;

class Cell {
    bool occupied;
    char type;

    friend class Board;
}