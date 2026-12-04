module LevelFactory;

import Level;
import Level0;
import Level1;
import Level2;
import Level3;
import Level4;
import <string>;

using namespace std;

Level *LevelFactory::makeLevel(int n, const string &scriptFile) {
    if (n <= 0) { return new Level0{scriptFile}; }
    if (n == 1) { return new Level1; }
    if (n == 2) { return new Level2; }
    if (n == 3) { return new Level3; }
    return new Level4;
}
