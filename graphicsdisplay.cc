export module GraphicsDisplay;

import Observer;
import Game;
import xwindow;
import <string>;

export class GraphicsDisplay : public Observer {
    static constexpr int rows = 18;
    static constexpr int cols = 11;
    static constexpr int cell = 20;
    static constexpr int margin = 20;
    static constexpr int gap = 60;
    static constexpr int header = 60;
    static constexpr int footer = 100;
    static constexpr int boardWidth = cols * cell;
    static constexpr int boardHeight = rows * cell;
    static constexpr int width = margin * 2 + boardWidth * 2 + gap;
    static constexpr int height = header + boardHeight + footer;

    Game *game;
    Xwindow window;

    char drawn[2][rows][cols];
    int drawnLevel[2];
    int drawnScore[2];
    int drawnHiScore[2];
    char drawnNext[2];

    static int colourOf(char type);
    static int boardLeft(int player);

    void drawCell(int player, int row, int col, char type);
    void drawInfo(int player, int level, int score, int hiScore);
    void drawNext(int player);

  public:
    explicit GraphicsDisplay(Game *game);
    ~GraphicsDisplay();
    GraphicsDisplay(const GraphicsDisplay &other) = delete;
    GraphicsDisplay &operator=(const GraphicsDisplay &other) = delete;

    void notify() override;
};
