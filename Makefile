# == Usage ==
# make:                  compiles dependencies listed in MODULES and source listed in SRC
# make run:              compiles and runs executable listed in TARGET
# make run ARGS="x y z": compiles and runs executable passing in x y z as parameters
# make clean:            deletes all compiled dependencies and executables

# Target executable
TARGET = biquadris

# Source files
SRC = SRC = main.cc game.cc game-impl.cc player.cc player-impl.cc board.cc board-impl.cc boardcomponent.cc boardcomponent-impl.cc cell.cc cell-impl.cc block.cc block-impl.cc iblock.cc iblock-impl.cc jblock.cc jblock-impl.cc lblock.cc lblock-impl.cc oblock.cc oblock-impl.cc sblock.cc sblock-impl.cc zblock.cc zblock-impl.cc tblock.cc tblock-impl.cc starblock.cc starblock-impl.cc disappearblock.cc disappearblock-impl.cc level.cc level-impl.cc level0.cc level0-impl.cc level1.cc level1-impl.cc level2.cc level2-impl.cc level3.cc level3-impl.cc level4.cc level4-impl.cc levelfactory.cc levelfactory-impl.cc commandinterpreter.cc commandinterpreter-impl.cc command.cc command-impl.cc textdisplay.cc textdisplay-impl.cc graphicsdisplay.cc graphicsdisplay-impl.cc effect.cc effect-impl.cc blindEffect.cc blindEffect-impl.cc heavyEffect.cc heavyEffect-impl.cc forceEffect.cc forceEffect-impl.cc

# Dependencies / Modules
MODULES = iostream vector algorithm sstream string #NEED TO ADD MORE?

ARGS =

# =============================================================================

COMP = g++-15.2.0
COMPFLAGS = -fno-elide-constructors -Wall -std=c++20 -fmodules-ts -Werror=vla
MODULEDIR = gcm.cache

all: $(TARGET)

$(TARGET): $(SRC) $(MODULEDIR) # Dependencies for TARGET: SRC and MODULEDIR
	@$(COMP) $(COMPFLAGS) -g $(SRC) -o $@

$(MODULEDIR): # To create MODULEDIR: compile all modules listed in MODULES
	@$(COMP) $(COMPFLAGS) -c -x c++-system-header $(MODULES)

run: $(TARGET)
	@./$(TARGET) $(ARGS)

clean:
	@rm -rf $(TARGET) $(MODULEDIR)