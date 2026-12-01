module Board;

import Cell;
import BoardComponent;
import Block;

void Board::placeBlock(Block &block) {}

bool Board::canFit(Block &block) {}

int Board::clearFullRows() {
    int cleared = 0;

    for (int i = 17; i >= 0; --i) {
        bool filled = true;

        for (int j = 0; j < 11; ++j) {
            if (!cells[i][j].occupied) {
                filled = false;
                break;
            }
        }

        if (filled) {
            ++cleared;

            for (int row = i; row > 0; --row) {
                for (int col = 0; col < 11; ++col) {
                    cells[row][col] = cells[row - 1][col];
                }
            }

            for (int col = 0; col < 11; ++col) {
                cells[0][col].occupied = false;
                cells[0][col].type = ' ';
            }

            ++i;
        }
    }

    return cleared;
}

bool Board::isGameOver() {
    for (int row = 0; row < 3; ++row)  {
        for (int col = 0; col < 11; ++col) {
            if (cells[row][col].occupied) {
                return true;
            }
        }
    }

    return false;
}

void Board::dropStar() {}

void Board::onMove(Block &block) {}

char Board::visibleType(int row, int col) {
    if (!cells[row][col].occupied) {
        return ' ';
    }

    return cells[row][col].type;
}
