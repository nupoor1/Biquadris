export module CommandInterpreter;

import Command;
import Game;
import <map>;
import <memory>;
import <string>;
import <vector>;
import <iostream>;

export class CommandInterpreter {
    std::map<std::string, std::unique_ptr<Command>> commands;

    Command *restartCmd = nullptr;

    int depth = 0;
    static const int maxDepth = 20;

    std::string resolve(const std::string &name) const;

    Command *lookup(const std::string &name) const;

    static bool splitMultiplier(const std::string &word, int &times, std::string &name);

    bool isFreeName(const std::string &name) const;

    void promptSpecialAction(Game &game, std::istream &in);

  public:
    CommandInterpreter();

    CommandInterpreter(const CommandInterpreter &other) = delete;
    CommandInterpreter &operator=(const CommandInterpreter &other) = delete;

    void run(Game &game, std::istream &in);

    void runOne(Game &game, const std::string &word, std::istream &in);

    bool rename(const std::string &oldName, const std::string &newName);

    bool addMacro(const std::string &name, const std::vector<std::string> &body);

    bool enterNested();
    void leaveNested();
};

class SequenceCmd : public Command {
    CommandInterpreter *interpreter;

  public:
    explicit SequenceCmd(CommandInterpreter *interpreter);
    void execute(Game &game, int times, std::istream &in) override;
};

class RenameCmd : public Command {
    CommandInterpreter *interpreter;

  public:
    explicit RenameCmd(CommandInterpreter *interpreter);
    void execute(Game &game, int times, std::istream &in) override;
};

class DefineMacroCmd : public Command {
    CommandInterpreter *interpreter;

  public:
    explicit DefineMacroCmd(CommandInterpreter *interpreter);
    void execute(Game &game, int times, std::istream &in) override;
};

class MacroCmd : public Command {
    CommandInterpreter *interpreter;
    std::vector<std::string> body;

  public:
    MacroCmd(CommandInterpreter *interpreter, std::vector<std::string> body);
    void execute(Game &game, int times, std::istream &in) override;
};
