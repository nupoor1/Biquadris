export module TextDisplay;

import Observer;
import Game;
import Player;
import BoardComponent;
import <ostream>;

export class TextDisplay : public Observer {
    static constexpr int rows = 18;
    static constexpr int cols = 11;

    Game *game;
    char boards[2][rows][cols];
    int scores[2];
    int hiScores[2];
    int levels[2];
    char nextGrid[2][2][4];

    public:
        TextDisplay(Game *game);
        ~TextDisplay();
        TextDisplay(const TextDisplay &other) = delete;
        TextDisplay &operator=(const TextDisplay &other) = delete;
        void notify() override;
        friend std::ostream& operator<<(std::ostream &os, const TextDisplay &textdisplay);
};
