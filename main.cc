import Game;
import CommandInterpreter;
import <iostream>;

int main(int argc, char *argv[]) {
    // TODO: command-line options (-text, -seed, -scriptfile1/2, -startlevel)

    Game game;
    game.restart();

    // TODO: attach TextDisplay / GraphicsDisplay

    CommandInterpreter interpreter;
    interpreter.run(game, std::cin);
}
