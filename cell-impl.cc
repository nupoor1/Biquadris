module Cell;

Cell:Cell() {
    bool occupied = false;
    char type = ' ';
}

bool Cell::isOccupied() {
    return occupied;
}

char Cell::getType() {
    return type;
}
