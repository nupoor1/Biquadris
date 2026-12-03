export module TextDisplay;

import Observer;
import Game;
import Player;
import BoardComponent;
import <ostream>;

export class TextDisplay : public Observer {
    Game *game;
    char boards[2][15][11];
    int scores[2];
    int levels[2];
    char nextblocks[2];
    
    public:
        TextDisplay(Game *game);
        ~TextDisplay();
        void notify() override;
        friend std::ostream& operator<<(std::ostream &os, const TextDisplay &textdisplay);
};
