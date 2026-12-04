export module Command;

import Game;
import <iostream>;

// Abstract base for all player commands (Command pattern).
export class Command {
  public:
    virtual ~Command();

    //   times - the multiplier ("3ri" -> 3, default 1)
    //   in    - source stream for command arguments (norandom FILE, sequence FILE)
    virtual void execute(Game &game, int times, std::istream &in) = 0;
};

export class LeftCmd : public Command {
  public:
    void execute(Game &game, int times, std::istream &in) override;
};

export class RightCmd : public Command {
  public:
    void execute(Game &game, int times, std::istream &in) override;
};

export class DownCmd : public Command {
  public:
    void execute(Game &game, int times, std::istream &in) override;
};

export class ClockwiseCmd : public Command {
  public:
    void execute(Game &game, int times, std::istream &in) override;
};

export class CounterclockwiseCmd : public Command {
  public:
    void execute(Game &game, int times, std::istream &in) override;
};

export class DropCmd : public Command {
  public:
    void execute(Game &game, int times, std::istream &in) override;
};

export class LevelUpCmd : public Command {
  public:
    void execute(Game &game, int times, std::istream &in) override;
};

export class LevelDownCmd : public Command {
  public:
    void execute(Game &game, int times, std::istream &in) override;
};

// Shared by all seven block commands (I, J, L, O, S, Z, T).
export class SetBlockCmd : public Command {
    char type;

  public:
    explicit SetBlockCmd(char type);
    void execute(Game &game, int times, std::istream &in) override;
};

export class RestartCmd : public Command {
  public:
    void execute(Game &game, int times, std::istream &in) override;
};

export class RandomCmd : public Command {
  public:
    void execute(Game &game, int times, std::istream &in) override;
};

export class NoRandomCmd : public Command {
  public:
    void execute(Game &game, int times, std::istream &in) override;
};
