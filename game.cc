export module Game;

import Observer;
import Player;
import CommandInterpreter;
import <iostream>;
import <string>;
import Effect;
import BlindEffect;
import HeavyEffect;
import ForceEffect;

using namespace std;

export class Game : public Subject {
    Player players[2];
    int currentPlayerIndex;
    CommandInterpreter *commandInterpreter;

    public:
        Game() : currentPlayerIndex(0), commandInterpreter(new CommandInterpreter{}) {};
        ~Game();
        void play();
        void restart();
        Player& currentPlayer();
        void switchTurn();
        void applySpecialAction(string action);
        Player& getPlayer(int index);

        Game(const Game& other) = delete;
        Game& operator=(const Game& other) = delete;
};
