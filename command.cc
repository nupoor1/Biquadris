export module Command;

import Game;
import <iostream>;

export class Command {
  public:
    virtual ~Command();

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
