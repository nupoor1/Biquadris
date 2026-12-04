# == Usage ==
# make:                  compiles dependencies listed in MODULES and source listed in SRC
# make run:              compiles and runs executable listed in TARGET
# make run ARGS="x y z": compiles and runs executable passing in x y z as parameters
# make clean:            deletes all compiled dependencies and executables

# Target executable
TARGET = biquadris

# Source files
SRC = block.cc boardcomponent.cc effect.cc blindeffect.cc cell.cc board.cc observer.cc level.cc levelfactory.cc heavyeffect.cc forceeffect.cc player.cc game.cc command.cc commandinterpreter.cc disappearblock.cc window.cc graphicsdisplay.cc iblock.cc jblock.cc lblock.cc level0.cc level1.cc level2.cc level3.cc level4.cc oblock.cc sblock.cc starblock.cc tblock.cc textdisplay.cc zblock.cc blindeffect-impl.cc block-impl.cc board-impl.cc boardcomponent-impl.cc cell-impl.cc command-impl.cc commandinterpreter-impl.cc disappearblock-impl.cc effect-impl.cc forceeffect-impl.cc game-impl.cc graphicsdisplay-impl.cc heavyeffect-impl.cc iblock-impl.cc jblock-impl.cc lblock-impl.cc level-impl.cc level0-impl.cc level1-impl.cc level2-impl.cc level3-impl.cc level4-impl.cc levelfactory-impl.cc oblock-impl.cc observer-impl.cc player-impl.cc sblock-impl.cc starblock-impl.cc tblock-impl.cc textdisplay-impl.cc window-impl.cc zblock-impl.cc main.cc

# Dependencies / Modules
MODULES = cctype cstdlib fstream iostream map memory ostream sstream string vector

ARGS =

# =============================================================================

COMP = g++-15.2.0
COMPFLAGS = -fno-elide-constructors -Wall -std=c++20 -fmodules-ts -Werror=vla
MODULEDIR = gcm.cache

all: $(TARGET)

$(TARGET): $(SRC) $(MODULEDIR) # Dependencies for TARGET: SRC and MODULEDIR
	@$(COMP) $(COMPFLAGS) -g $(SRC) -o $@ -lX11

$(MODULEDIR): # To create MODULEDIR: compile all modules listed in MODULES
	@$(COMP) $(COMPFLAGS) -c -x c++-system-header $(MODULES)

run: $(TARGET)
	@./$(TARGET) $(ARGS)

clean:
	@rm -rf $(TARGET) $(MODULEDIR)