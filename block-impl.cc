module Block;

import <vector>;

Block::Block(char type, int level, const std::vector<Position> &cells): type(type), level(level), cellsRemaining(static_cast<int>(cells.size())), heaviness(0), cells(cells) {}

Block::Block(const Block &other) = default;

Block::~Block() {}

void Block::shift(int dRow, int dCol) {
    for (auto &c : cells) {
        c.row += dRow;
        c.col += dCol;
    }
}

void Block::moveLeft() {shift(0, -1);}

void Block::moveRight() {shift(0, 1);}

void Block::moveDown() {shift(1, 0);}

// Rotates about the smallest bounding rectangle, keeping its lower left corner fixed.
void Block::rotate(bool clockwise) {
    if (cells.empty()) return;

    int left = cells[0].col;
    int right = cells[0].col;
    int top = cells[0].row;
    int bottom = cells[0].row;

    for (const auto &c : cells) {
        if (c.col < left) left = c.col;
        if (c.col > right) right = c.col;
        if (c.row < top) top = c.row;
        if (c.row > bottom) bottom = c.row;
    }

    int width = right - left + 1;
    int height = bottom - top + 1;

    for (auto &c : cells) {
        int x = c.col - left;
        int y = bottom - c.row;
        int newX;
        int newY;

        if (clockwise) {
            newX = y;
            newY = width - 1 - x;
        } 
        else {
            newX = height - 1 - y;
            newY = x;
        }

        c.col = left + newX;
        c.row = bottom - newY;
    }
}

void Block::rotateCW() {rotate(true);}

void Block::rotateCCW() {rotate(false);}

char Block::getType() const {return type;}

int Block::getLevel() const {return level;}

const std::vector<Position> &Block::getCells() const {return cells;}

int Block::getHeaviness() const {return heaviness;}

void Block::setHeaviness(int extraRows) {heaviness = extraRows;}

bool Block::loseCell() {
    if (cellsRemaining > 0) {
        --cellsRemaining;
    }
    
    return cellsRemaining == 0;
}

int Block::getCellsRemaining() const {return cellsRemaining;}

bool Block::isCleared() const {return cellsRemaining == 0;}

int Block::getPoints() const {return (level + 1) * (level + 1);}

bool Block::tick() {return false;}
