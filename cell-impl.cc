module Cell;

import Block;
import <vector>;

Cell::Cell() : occupied{false}, type{' '}, block{nullptr} {}

void Cell::setOccupied(bool occupied) {
    this->occupied = occupied;
}

void Cell::setType(char type) {
    this->type = type;
}

bool Cell::isOccupied() const {
    return occupied;
}

char Cell::getType() const {
    return type;
}

void Cell::setBlock(Block *block) {
    this->block = block;
}

Block *Cell::getBlock() const {
    return block;
}

void Cell::clear() {
    occupied = false;
    type = ' ';
    block = nullptr;
}
