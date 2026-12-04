import Game;
import CommandInterpreter;
import <iostream>;

int main(int argc, char *argv[]) {

    Game game;
    game.restart();

    CommandInterpreter interpreter;
    interpreter.run(game, std::cin);
}
