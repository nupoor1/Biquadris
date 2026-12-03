module Cell;

import Block;

Cell:Cell() {
    occupied = false;
    type = ' ';
    block = nullptr;
}

void Cell::setOccupied(bool occupied) {
    this->occupied = occupied;
}

void Cell::setType(char type) {
    this->type = type;
}

bool Cell::isOccupied() {
    return occupied;
}

char Cell::getType() {
    return type;
}
