export module CommandInterpreter;

import Command;
import Game;
import <map>;
import <memory>;
import <string>;
import <vector>;
import <iostream>;

// Controller (MVC): parses input and calls Game. Holds no game rules.
export class CommandInterpreter {
    // One key per Command; rename moves an entry instead of aliasing.
    std::map<std::string, std::unique_ptr<Command>> commands;

    // Not owned. The only command accepted after game over, even if renamed.
    Command *restartCmd = nullptr;

    // Nesting depth of sequence files and macros; prevents infinite recursion.
    int depth = 0;
    static const int maxDepth = 20;

    // Map key for a typed name: exact match first, then a unique prefix.
    // Returns "" on no match or an ambiguous prefix.
    std::string resolve(const std::string &name) const;

    Command *lookup(const std::string &name) const;

    // "3ri" -> (3, "ri"), "left" -> (1, "left"). Returns false for "12".
    static bool splitMultiplier(const std::string &word, int &times, std::string &name);

    // Non-empty, not taken, and no leading digit (reserved for multipliers).
    bool isFreeName(const std::string &name) const;

    // Re-prompts on invalid input; returns early on EOF.
    void promptSpecialAction(Game &game, std::istream &in);

  public:
    CommandInterpreter();

    CommandInterpreter(const CommandInterpreter &other) = delete;
    CommandInterpreter &operator=(const CommandInterpreter &other) = delete;

    void run(Game &game, std::istream &in);

    // Parses, executes, ends the turn, prompts for special actions, redraws.
    void runOne(Game &game, const std::string &word, std::istream &in);

    bool rename(const std::string &oldName, const std::string &newName);

    bool addMacro(const std::string &name, const std::vector<std::string> &body);

    // enterNested() returns false past maxDepth.
    bool enterNested();
    void leaveNested();
};

// Commands that need the interpreter. Defined here to avoid an import cycle with Command.

// sequence FILE
class SequenceCmd : public Command {
    CommandInterpreter *interpreter;   // not owned

  public:
    explicit SequenceCmd(CommandInterpreter *interpreter);
    void execute(Game &game, int times, std::istream &in) override;
};

// rename OLD NEW
class RenameCmd : public Command {
    CommandInterpreter *interpreter;   // not owned

  public:
    explicit RenameCmd(CommandInterpreter *interpreter);
    void execute(Game &game, int times, std::istream &in) override;
};

// macro NAME cmd1 cmd2 ... end
class DefineMacroCmd : public Command {
    CommandInterpreter *interpreter;   // not owned

  public:
    explicit DefineMacroCmd(CommandInterpreter *interpreter);
    void execute(Game &game, int times, std::istream &in) override;
};

class MacroCmd : public Command {
    CommandInterpreter *interpreter;   // not owned
    std::vector<std::string> body;

  public:
    MacroCmd(CommandInterpreter *interpreter, std::vector<std::string> body);
    void execute(Game &game, int times, std::istream &in) override;
};
