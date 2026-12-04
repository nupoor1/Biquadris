module GraphicsDisplay;

import Observer;
import Game;
import Player;
import Block;
import BoardComponent;
import Level;
import xwindow;
import <string>;
import <vector>;

using namespace std;

GraphicsDisplay::GraphicsDisplay(Game *game) : game{game}, window{width, height} {
    for (int p = 0; p < 2; ++p) {
        for (int r = 0; r < rows; ++r) {
            for (int c = 0; c < cols; ++c) {
                drawn[p][r][c] = '\0';
            }
        }
        drawnLevel[p] = -1;
        drawnScore[p] = -1;
        drawnHiScore[p] = -1;
        drawnNext[p] = '\0';

        int left = boardLeft(p);
        window.fillRectangle(left - 2, header - 2, boardWidth + 4, boardHeight + 4, Xwindow::Black);
        window.fillRectangle(left, header, boardWidth, boardHeight, Xwindow::White);
        window.drawString(left, header + boardHeight + 20, "Next:");
    }
    game->attach(this);
}

GraphicsDisplay::~GraphicsDisplay() {
    game->detach(this);
}

int GraphicsDisplay::colourOf(char type) {
    switch (type) {
        case 'I': return Xwindow::Cyan;
        case 'J': return Xwindow::Blue;
        case 'L': return Xwindow::Orange;
        case 'O': return Xwindow::Yellow;
        case 'S': return Xwindow::Green;
        case 'Z': return Xwindow::Red;
        case 'T': return Xwindow::Magenta;
        case '*': return Xwindow::Brown;
        case '?': return Xwindow::Black;
        default:  return Xwindow::White;
    }
}

int GraphicsDisplay::boardLeft(int player) {
    return margin + player * (boardWidth + gap);
}

void GraphicsDisplay::drawCell(int player, int row, int col, char type) {
    int x = boardLeft(player) + col * cell;
    int y = header + row * cell;
    window.fillRectangle(x, y, cell, cell, Xwindow::White);
    if (type != ' ') {
        window.fillRectangle(x + 1, y + 1, cell - 2, cell - 2, colourOf(type));
    }
}

void GraphicsDisplay::drawInfo(int player, int level, int score, int hiScore) {
    int left = boardLeft(player);
    window.fillRectangle(left, 0, boardWidth, header - 4, Xwindow::White);
    window.drawString(left, 15, "Player " + to_string(player + 1));
    window.drawString(left, 30, "Level:    " + to_string(level));
    window.drawString(left, 45, "Score:    " + to_string(score));
    window.drawString(left + 120, 45, "Hi: " + to_string(hiScore));
}

void GraphicsDisplay::drawNext(int player) {
    int left = boardLeft(player);
    int top = header + boardHeight + 30;
    window.fillRectangle(left, top, 4 * cell, 2 * cell, Xwindow::White);

    Block &next = game->getPlayer(player).getNextBlock();
    const vector<Position> &cells = next.getCells();
    if (cells.empty()) { return; }

    int minRow = cells[0].row;
    int minCol = cells[0].col;
    for (const Position &pos : cells) {
        if (pos.row < minRow) { minRow = pos.row; }
        if (pos.col < minCol) { minCol = pos.col; }
    }

    for (const Position &pos : cells) {
        int x = left + (pos.col - minCol) * cell;
        int y = top + (pos.row - minRow) * cell;
        window.fillRectangle(x + 1, y + 1, cell - 2, cell - 2, colourOf(next.getType()));
    }
}

void GraphicsDisplay::notify() {
    for (int p = 0; p < 2; ++p) {
        Player &player = game->getPlayer(p);
        BoardComponent &board = player.getBoard();

        char grid[rows][cols];
        for (int r = 0; r < rows; ++r) {
            for (int c = 0; c < cols; ++c) {
                grid[r][c] = board.visibleType(r, c);
            }
        }

        if (Block *current = player.getCurrentBlock()) {
            for (const Position &pos : current->getCells()) {
                bool onBoard = pos.row >= 0 && pos.row < rows && pos.col >= 0 && pos.col < cols;
                if (onBoard && grid[pos.row][pos.col] != '?') {
                    grid[pos.row][pos.col] = current->getType();
                }
            }
        }

        for (int r = 0; r < rows; ++r) {
            for (int c = 0; c < cols; ++c) {
                if (grid[r][c] != drawn[p][r][c]) {
                    drawCell(p, r, c, grid[r][c]);
                    drawn[p][r][c] = grid[r][c];
                }
            }
        }

        int level = player.getLevel().getLevelNum();
        int score = player.getScore();
        int hiScore = player.getHiScore();
        if (level != drawnLevel[p] || score != drawnScore[p] || hiScore != drawnHiScore[p]) {
            drawInfo(p, level, score, hiScore);
            drawnLevel[p] = level;
            drawnScore[p] = score;
            drawnHiScore[p] = hiScore;
        }

        char nextType = player.getNextBlock().getType();
        if (nextType != drawnNext[p]) {
            drawNext(p);
            drawnNext[p] = nextType;
        }
    }
}
