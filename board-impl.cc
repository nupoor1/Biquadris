module Board;

import Cell;
import BoardComponent;
import Block;
import <vector>;

Board::~Board() {
    for (Block *block : placedblocks) {
        delete block;
    }
}

void Board::placeBlock(Block &block) {
    if (!canFit(block)) {
        return;
    }

    placedblocks.push_back(&block);

    for (const Position &position : block.getCells()) {
        cells[pos.row][pos.col].occupied = true;
        cells[pos.row][pos.col].type = block.getType();
        cells[pos.row][pos.col].block = &block;
    }
}

bool Board::canFit(Block &block) {
    for (const Position &position : block.getCells()) (
        if (cells[pos.row][pos.col].occupied) {
            return false;
        }
    )

    return true;
}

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

            for (int col = 0; col < 11; ++col) {
                cells[i][col].block->loseCell();
            }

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

bool Board::onMove(Block &block) {
    return false;
}

char Board::visibleType(int row, int col) {
    if (!cells[row][col].occupied) {
        return ' ';
    }

    return cells[row][col].type;
}

char Board::getEffect() {
    return ' ';
}

BoardComponent* Board::removeEffect(char effect) {
    return this;
}
