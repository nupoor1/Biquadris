module CommandInterpreter;

import Command;
import Game;
import <map>;
import <memory>;
import <string>;
import <iostream>;
import <vector>;
import <fstream>;
import <sstream>;
import <cctype>;

using namespace std;

CommandInterpreter::CommandInterpreter() {
    commands["left"] = make_unique<LeftCmd>();
    commands["right"] = make_unique<RightCmd>();
    commands["down"] = make_unique<DownCmd>();
    commands["clockwise"] = make_unique<ClockwiseCmd>();
    commands["counterclockwise"] = make_unique<CounterclockwiseCmd>();
    commands["drop"] = make_unique<DropCmd>();

    commands["levelup"] = make_unique<LevelUpCmd>();
    commands["leveldown"] = make_unique<LevelDownCmd>();
    commands["restart"] = make_unique<RestartCmd>();
    commands["random"] = make_unique<RandomCmd>();
    commands["norandom"] = make_unique<NoRandomCmd>();
    commands["sequence"] = make_unique<SequenceCmd>(this);

    commands["rename"] = make_unique<RenameCmd>(this);
    commands["macro"] = make_unique<DefineMacroCmd>(this);

    for (char type : string{"IJLOSZT"}) {
        commands[string(1, type)] = make_unique<SetBlockCmd>(type);
    }

    restartCmd = commands["restart"].get();
}

bool CommandInterpreter::splitMultiplier(const string &word, int &times, string &name) {
    int leading;
    string rest;
    istringstream in{word};
    if (in >> leading) {
        if (leading < 0) { return false; }
    } else {
        in.clear();
        leading = 1;
    }
    if (in >> rest) { times = leading; name = rest; return true; }
    return false;
}

string CommandInterpreter::resolve(const string &name) const {
    if (name.empty()) { return ""; }

    // Exact match first: a full name may also prefix another name ("left", "left2").
    if (commands.count(name)) { return name; }

    string match;
    int count = 0;
    for (auto &p : commands) {
        if (p.first.compare(0, name.size(), name) == 0) {
            match = p.first;
            ++count;
        }
    }
    return count == 1 ? match : "";
}

Command *CommandInterpreter::lookup(const string &name) const {
    string key = resolve(name);
    if (key.empty()) { return nullptr; }
    return commands.at(key).get();
}

bool CommandInterpreter::isFreeName(const string &name) const {
    return !name.empty() && !isdigit(static_cast<unsigned char>(name[0])) && !commands.count(name);
}

void CommandInterpreter::run(Game &game, istream &in) {
    string word;
    while (in >> word) {
        runOne(game, word, in);
    }
}

void CommandInterpreter::runOne(Game &game, const string &word, istream &in) {
    string name;
    int times;
    if (!splitMultiplier(word, times, name)) {
        cout << "Invalid command: " << word << endl;
        return;
    }

    Command *cmd = lookup(name);
    if (!cmd) {
        cout << "Unknown or ambiguous command: " << word << endl;
        return;
    }

    if (game.isOver() && cmd != restartCmd) {
        cout << "Game over. Type restart to play again." << endl;
        return;
    }

    cmd->execute(game, times, in);
    game.checkTurnEnd();   // heavy moves can drop a block

    if (!game.isOver() && game.specialActionPending()) {
        promptSpecialAction(game, in);
    }

    game.render();

    if (game.isOver() && depth == 0) {
        cout << "Player " << game.winner() + 1 << " wins!" << endl;
        cout << "Type restart to play again." << endl;
    }
}

void CommandInterpreter::promptSpecialAction(Game &game, istream &in) {
    while (game.specialActionPending()) {
        game.render();
        cout << "Special action! Choose one: blind, heavy, force <block>" << endl;

        string action;
        if (!(in >> action)) { return; }
        for (char &c : action) { c = tolower(static_cast<unsigned char>(c)); }

        char block = ' ';
        if (action == "force") {
            string type;
            if (!(in >> type)) { return; }
            block = toupper(static_cast<unsigned char>(type[0]));
        }

        if (!game.applySpecialAction(action, block)) {
            cout << "Invalid special action." << endl;
        }
    }
}

bool CommandInterpreter::rename(const string &oldName, const string &newName) {
    string key = resolve(oldName);
    if (key.empty() || !isFreeName(newName)) { return false; }

    commands[newName] = std::move(commands[key]);
    commands.erase(key);
    return true;
}

bool CommandInterpreter::addMacro(const string &name, const vector<string> &body) {
    if (!isFreeName(name)) { return false; }
    commands[name] = make_unique<MacroCmd>(this, body);
    return true;
}

bool CommandInterpreter::enterNested() {
    if (depth >= maxDepth) { return false; }
    ++depth;
    return true;
}

void CommandInterpreter::leaveNested() {
    --depth;
}

SequenceCmd::SequenceCmd(CommandInterpreter *interpreter) : interpreter{interpreter} {}

void SequenceCmd::execute(Game &game, int times, istream &in) {
    string fileName;
    if (!(in >> fileName)) { return; }   // consume FILE even for 0sequence

    if (!interpreter->enterNested()) {
        cout << "sequence: nested too deeply, skipping " << fileName << endl;
        return;
    }

    for (int i = 0; i < times; ++i) {
        ifstream file{fileName};
        if (!file) {
            cout << "sequence: can't open " << fileName << endl;
            break;
        }
        string word;
        while (file >> word) {
            interpreter->runOne(game, word, file);
        }
    }

    interpreter->leaveNested();
}

RenameCmd::RenameCmd(CommandInterpreter *interpreter) : interpreter{interpreter} {}

void RenameCmd::execute(Game &game, int times, istream &in) {
    string oldName, newName;
    if (!(in >> oldName >> newName)) { return; }
    if (!interpreter->rename(oldName, newName)) {
        cout << "rename: can't rename " << oldName << " to " << newName << endl;
    }
}

DefineMacroCmd::DefineMacroCmd(CommandInterpreter *interpreter) : interpreter{interpreter} {}

void DefineMacroCmd::execute(Game &game, int times, istream &in) {
    string name;
    if (!(in >> name)) { return; }

    vector<string> body;
    string word;
    bool ended = false;
    while (in >> word) {
        if (word == "end") { ended = true; break; }
        body.push_back(word);
    }

    if (!ended) {
        cout << "macro: missing 'end', " << name << " not defined" << endl;
    } else if (!interpreter->addMacro(name, body)) {
        cout << "macro: name " << name << " is not available" << endl;
    }
}

MacroCmd::MacroCmd(CommandInterpreter *interpreter, vector<string> body)
    : interpreter{interpreter}, body{std::move(body)} {}

void MacroCmd::execute(Game &game, int times, istream &in) {
    if (!interpreter->enterNested()) {
        cout << "macro: nested too deeply" << endl;
        return;
    }

    for (int i = 0; i < times; ++i) {
        // Stream the body so commands read arguments from the macro.
        string text;
        for (auto &w : body) { text += w + " "; }
        istringstream words{text};

        string word;
        while (words >> word) {
            interpreter->runOne(game, word, words);
        }
    }

    interpreter->leaveNested();
}
