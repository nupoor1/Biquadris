module TextDisplay;

import Observer;
import Game;
import Player;
import Block;
import BoardComponent;
import Level;
import <ostream>;
import <iostream>;
import <vector>;

using namespace std;

TextDisplay::TextDisplay(Game *game) {
    this->game = game;
    game->attach(this);
}

TextDisplay::~TextDisplay() {
    game->detach(this);
}

void TextDisplay::notify() {
    for (int i = 0; i < 2; ++i) {
        Player &player = game->getPlayer(i);
        scores[i] = player.getScore();
        hiScores[i] = player.getHiScore();
        levels[i] = player.getLevel().getLevelNum();
        BoardComponent &board = player.getBoard();

        for (int row = 0; row < rows; ++row) {
            for (int col = 0; col < cols; ++col) {
                boards[i][row][col] = board.visibleType(row, col);
            }
        }

        if (Block *current = player.getCurrentBlock()) {
            for (const Position &pos : current->getCells()) {
                bool onBoard = pos.row >= 0 && pos.row < rows && pos.col >= 0 && pos.col < cols;
                if (onBoard && boards[i][pos.row][pos.col] != '?') {
                    boards[i][pos.row][pos.col] = current->getType();
                }
            }
        }

        for (int r = 0; r < 2; ++r) {
            for (int c = 0; c < 4; ++c) {
                nextGrid[i][r][c] = ' ';
            }
        }

        Block &next = player.getNextBlock();
        const vector<Position> &cells = next.getCells();
        if (!cells.empty()) {
            int maxRow = cells[0].row;
            int minCol = cells[0].col;
            for (const Position &pos : cells) {
                if (pos.row > maxRow) { maxRow = pos.row; }
                if (pos.col < minCol) { minCol = pos.col; }
            }
            for (const Position &pos : cells) {
                int r = 1 - (maxRow - pos.row);
                int c = pos.col - minCol;
                if (r >= 0 && r < 2 && c >= 0 && c < 4) {
                    nextGrid[i][r][c] = next.getType();
                }
            }
        }
    }

    cout << *this;
}

std::ostream &operator<<(std::ostream &os, const TextDisplay &textdisplay) {
    os << "Level: " << textdisplay.levels[0] << "        " << "Level: " << textdisplay.levels[1] << endl;
    os << "Score: " << textdisplay.scores[0] << "        " << "Score: " << textdisplay.scores[1] << endl;
    os << "Hi: " << textdisplay.hiScores[0] << "           " << "Hi: " << textdisplay.hiScores[1] << endl;
    os << "-----------" << "     " << "-----------" << endl;

    for (int row = 0; row < TextDisplay::rows; ++row) {
        for (int col = 0; col < TextDisplay::cols; ++col) {
            os << textdisplay.boards[0][row][col];
        }
        os << "     ";
        for (int col = 0; col < TextDisplay::cols; ++col) {
            os << textdisplay.boards[1][row][col];
        }
        os << endl;
    }

    os << "-----------" << "     " << "-----------" << endl;
    os << "Next:      " << "     " << "Next:      " << endl;

    for (int r = 0; r < 2; ++r) {
        for (int c = 0; c < 4; ++c) {
            os << textdisplay.nextGrid[0][r][c];
        }
        os << "            ";
        for (int c = 0; c < 4; ++c) {
            os << textdisplay.nextGrid[1][r][c];
        }
        os << endl;
    }

    return os;
}
