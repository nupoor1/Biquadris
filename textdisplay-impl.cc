module TextDisplay;

import Observer;
import Game;
import Player;
import BoardComponent;
import <ostream>;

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

    return os;
}
