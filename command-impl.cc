module Command;

import Game;
import Player;
import Level;
import <iostream>;
import <string>;

using namespace std;

Command::~Command() {}

void LeftCmd::execute(Game &game, int times, istream &in) {
    (game.currentPlayer()).moveLeft(times);
}

void RightCmd::execute(Game &game, int times, istream &in) {
    (game.currentPlayer()).moveRight(times);
}

void DownCmd::execute(Game &game, int times, istream &in) {
    (game.currentPlayer()).moveDown(times);
}

void ClockwiseCmd::execute(Game &game, int times, istream &in) {
    (game.currentPlayer()).rotateCW(times);
}

void CounterclockwiseCmd::execute(Game &game, int times, istream &in) {
    (game.currentPlayer()).rotateCCW(times);
}

void DropCmd::execute(Game &game, int times, istream &in) {
    game.drop(times);
}

void LevelUpCmd::execute(Game &game, int times, istream &in) {
    for (int i = 0; i < times; ++i) {
        game.currentPlayer().levelUp();
    }
}

void LevelDownCmd::execute(Game &game, int times, istream &in) {
    for (int i = 0; i < times; ++i) {
        game.currentPlayer().levelDown();
    }
}

SetBlockCmd::SetBlockCmd(char type) : type{type} {}

// Repeating a block swap has no extra effect, so any multiplier above 0 runs once.
void SetBlockCmd::execute(Game &game, int times, istream &in) {
    if (times > 0) {
        game.currentPlayer().setBlock(type);
    }
}

void RestartCmd::execute(Game &game, int times, istream &in) {
    game.restart();
}

// TODO: confirm Level API (setRandom)
void RandomCmd::execute(Game &game, int times, istream &in) {
    game.currentPlayer().getLevel().setRandom(true);
}

// TODO: confirm Level API (setSequenceFile, setRandom)
void NoRandomCmd::execute(Game &game, int times, istream &in) {
    string file;
    if (!(in >> file)) { return; }
    Level &level = game.currentPlayer().getLevel();
    level.setSequenceFile(file);
    level.setRandom(false);
}
