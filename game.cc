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
            players[0].setScriptFile("sequence1.txt");
            players[1].setScriptFile("sequence2.txt");
        }
        void restart();
        Player& currentPlayer();
        void switchTurn();
        Player& getPlayer(int index);

        // Drops up to `times` blocks for the current player, stopping on a loss.
        // A special action is pending if any drop cleared 2+ rows.
        void drop(int times);

        // No-op unless a block was dropped (heavy moves can drop a block).
        // Clears blind/heavy, then sets a pending special action or switches turns.
        void checkTurnEnd(bool earnedSpecial = false);

        bool specialActionPending() const;

        // Applies blind, heavy, or force to the opponent and switches turns.
        // Returns false on invalid input, leaving state unchanged.
        bool applySpecialAction(const std::string &action, char forcedBlock);

        bool isOver();

        // 0 or 1, or -1 if the game is not over.
        int winner();

        void render();

        Game(const Game& other) = delete;
        Game& operator=(const Game& other) = delete;
};
