import Game;
import CommandInterpreter;
import TextDisplay;
import GraphicsDisplay;
import LevelFactory;
import <iostream>;
import <string>;
import <cstdlib>;
import <sstream>;
import <fstream>;
import <memory>;

namespace {
    bool takeArg(int argc, char *argv[], int &i, std::string &value, const std::string &flag) {

        if (i + 1 >= argc) {
            std::cerr << flag << " requires an argument" << std::endl;
            return false;
        }

        value = argv[++i];
        return true;
    }

    bool parseInt(const std::string &s, int &n) {
        std::istringstream in{s};
        if (!(in >> n)) {
            return false;
        }

        char extra;
        return !(in >> extra);
    }

    void warnIfMissing(const std::string &file) {
        std::ifstream in{file};
        if (!in) {
            std::cerr << "warning: cannot open " << file << std::endl;
        }
    }
}

int main(int argc, char *argv[]) {
    bool textOnly = false;
    bool hasSeed = false;
    int seed = 0;
    bool hasScript1 = false;
    bool hasScript2 = false;
    std::string script1;
    std::string script2;
    bool hasStartLevel = false;
    int startLevel = 0;

    for (int i = 1; i < argc; ++i) {
        std::string arg{argv[i]};

        if (arg == "-text") {
            textOnly = true;
        } 
        else if (arg == "-seed") {
            std::string value;
            if (!takeArg(argc, argv, i, value, "-seed")) {
                return 1;
            }
            if (!parseInt(value, seed)) {
                std::cerr << "-seed requires an integer" << std::endl;
                return 1;
            }
            hasSeed = true;
        } 
        else if (arg == "-scriptfile1") {
            if (!takeArg(argc, argv, i, script1, "-scriptfile1")) {
                return 1;
            }
            hasScript1 = true;
        } 
        else if (arg == "-scriptfile2") {
            if (!takeArg(argc, argv, i, script2, "-scriptfile2")) {
                return 1;
            }
            hasScript2 = true;
        } 
        else if (arg == "-startlevel") {
            std::string value;
            if (!takeArg(argc, argv, i, value, "-startlevel")) {
                return 1;
            }
            if (!parseInt(value, startLevel) ||
                startLevel < LevelFactory::minLevel ||
                startLevel > LevelFactory::maxLevel) {
                std::cerr << "-startlevel must be an integer from "
                          << LevelFactory::minLevel << " to "
                          << LevelFactory::maxLevel << std::endl;
                return 1;
            }
            hasStartLevel = true;
        } 
        else {
            std::cerr << "Unknown option: " << arg << std::endl;
            return 1;
        }
    }

    // seed before any blocks are generated (restart() calls createBlock())
    if (hasSeed) {
        std::srand(static_cast<unsigned>(seed));
    }

    // defaults - sequence1.txt, sequence2.txt and start level 0
    Game game;

    if (hasScript1) {
        warnIfMissing(script1);
        game.getPlayer(0).setScriptFile(script1);
    }
    if (hasScript2) {
        warnIfMissing(script2);
        game.getPlayer(1).setScriptFile(script2);
    }
    if (hasStartLevel) {
        game.getPlayer(0).setstartLevel(startLevel);
        game.getPlayer(1).setstartLevel(startLevel);
    }

    game.restart();

    TextDisplay text{&game};

    std::unique_ptr<GraphicsDisplay> graphics;
    if (!textOnly) {
        graphics = std::make_unique<GraphicsDisplay>(&game);
    }

    CommandInterpreter interpreter;
    interpreter.run(game, std::cin);
}
