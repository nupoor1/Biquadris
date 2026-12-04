module Board;

import Cell;
import BoardComponent;
import Block;
import <vector>;

// Board does not own blocks - player owns every placed Block
// Cells only hold non owning Block* so full block clears can be detected
Board::~Board() {}

void Board::placeBlock(Block &block) {
    if (!canFit(block)) {
        return;
    }

    for (const Position &position : block.getCells()) {
        cells[position.row][position.col].setOccupied(true);
        cells[position.row][position.col].setType(block.getType());
        cells[position.row][position.col].setBlock(&block);
    }
}

bool Board::canFit(Block &block) {
    for (const Position &position : block.getCells()) {
        if (position.row < 0 || position.row >= 18 || position.col < 0 || position.col >= 11) {
            return false;
        }

        if (cells[position.row][position.col].isOccupied()) {
            return false;
        }
    }

    return true;
}

int Board::clearFullRows() {
    int cleared = 0;

    for (int i = 17; i >= 0; --i) {
        bool filled = true;

        for (int j = 0; j < 11; ++j) {
            if (!cells[i][j].isOccupied()) {
                filled = false;
                break;
            }
        }

        if (filled) {
            ++cleared;

            for (int col = 0; col < 11; ++col) {
                if (cells[i][col].getBlock() != nullptr) {
                    cells[i][col].getBlock()->loseCell();
                }
            }

            for (int row = i; row > 0; --row) {
                for (int col = 0; col < 11; ++col) {
                    cells[row][col] = cells[row - 1][col];
                }
            }

            for (int col = 0; col < 11; ++col) {
                cells[0][col].clear();
            }

            ++i;
        }
    }

    return cleared;
}

bool Board::isGameOver() {
    for (int row = 0; row < 3; ++row) {
        for (int col = 0; col < 11; ++col) {
            if (cells[row][col].isOccupied()) {
                return true;
            }
        }
    }

    return false;
}

bool Board::onMove(Block &block) {
    return false;
}

char Board::visibleType(int row, int col) {
    if (!cells[row][col].isOccupied()) {
        return ' ';
    }

    return cells[row][col].getType();
}

char Board::getEffect() {
    return ' ';
}

BoardComponent* Board::removeEffect(char effect) {
    return this;
}

// row clears shift Cell copies but not Block positions
void Board::removeBlock(Block *block) {
    if (block == nullptr) {
        return;
    }

    for (int row = 0; row < 18; ++row) {
        for (int col = 0; col < 11; ++col) {
            if (cells[row][col].getBlock() == block) {
                cells[row][col].clear();
            }
        }
    }
}
