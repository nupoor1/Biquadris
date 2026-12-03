module TextDisplay;

import Observer;
import Game;
import Player;
import BoardComponent;
import <ostream>;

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
        levels[i] = player.getLevel().getLevelNum();
        nextTypes[i] = player.getNextBlock().getType();
        BoardComponent &board = player.getBoard();

        for (int row = 0; row < 15; ++row)  {
            for (int col = 0; col < 11; ++col) {
                boards[i][row][col] = board.visibleType(row + 3, col);
            }
        }
    }
}

std::ostream &operator<<(std::ostream &os, const TextDisplay &textdisplay) {
    os << "Level:    " << textdisplay.levels[0] << "     " << "Level:    " << textdisplay.levels[1] << endl;
    os << "Score:    " << textdisplay.scores[0] << "     " << "Score:    " << textdisplay.scores[1] << endl;
    os << "-----------" << "     " << "-----------" << endl;

    for (int row = 0; row < 15; ++row) {
        for (int col = 0; col < 11; ++col) {
            os << textdisplayboards[0][row][col];
        }
        os << "     ";
        for (int col = 0; col < 11; ++col) {
            os << textdisplayboards[1][row][col];
        }
        os << endl;
    }

    os << "-----------" << "     " << "-----------" << endl;
    os << "Next:      " << "     " << "Next:      " << endl;

    string p1top = "";
    string p1bottom = "";
    if (nextTypes[0] == 'I') {
        p1top = "    ";
        p1bottom = "IIII";
    } else if (nextTypes[0] == 'J') {
        p1top = "J   ";
        p1bottom = "JJJ ";
    } else if (nextTypes[0] == 'L') {
        p1top = "  L ";
        p1bottom = "LLL ";
    } else if (nextTypes[0] == 'O') {
        p1top = "OO  ";
        p1bottom = "OO  ";
    } else if (nextTypes[0] == 'S') {
        p1top = " SS ";
        p1bottom = "SS  ";
    } else if (nextTypes[0] == 'Z') {
        p1top = "ZZ  ";
        p1bottom = " ZZ ";
    } else if (nextTypes[0] == 'T') {
        p1top = "TTT ";
        p1bottom = " T  ";
    } else if (nextTypes[0] == '*') {
        p1top = "*   ";
        p1bottom = "*   ";
    }

    p2top = "";
    p2bottom = "";
    if (nextTypes[1] == 'I') {
        p2top = "    ";
        p2bottom = "IIII";
    } else if (nextTypes[1] == 'J') {
        p2top = "J   ";
        p2bottom = "JJJ ";
    } else if (nextTypes[1] == 'L') {
        p2top = "  L ";
        p2bottom = "LLL ";
    } else if (nextTypes[1] == 'O') {
        p2top = "OO  ";
        p2bottom = "OO  ";
    } else if (nextTypes[1] == 'S') {
        p2top = " SS ";
        p2bottom = "SS  ";
    } else if (nextTypes[1] == 'Z') {
        p2top = "ZZ  ";
        p2bottom = " ZZ ";
    } else if (nextTypes[1] == 'T') {
        p2top = "TTT ";
        p2bottom = " T  ";
    } else if (nextTypes[1] == '*') {
        p2top = "*   ";
        p2bottom = "*   ";
    }

    os << p1top << "         " << p2top << endl;
    os << p2bottom << "         " << p2bottom << endl;

    return os;
}
