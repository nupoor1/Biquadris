export module Game;

import Observer;
import Player;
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
    bool specialPending;

    public:
        Game() : currentPlayerIndex(0), specialPending(false) {
            players[0].setScriptFile("biquadris_sequence1.txt");
            players[1].setScriptFile("biquadris_sequence2.txt");
        }
        void restart();
        Player& currentPlayer();
        void switchTurn();
        Player& getPlayer(int index);

        void drop(int times);

        void checkTurnEnd(bool earnedSpecial = false);

        bool specialActionPending() const;

        bool applySpecialAction(const std::string &action, char forcedBlock);

        bool isOver();

        int winner();

        void render();

        Game(const Game& other) = delete;
        Game& operator=(const Game& other) = delete;
};
