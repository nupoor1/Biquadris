module Level0;

import Level;
import Block;
import <vector>;
import <string>;

using namespace std;

Level0::Level0(const string &scriptFile) : Level{0} {
    loadSequence(scriptFile);
}

Block *Level0::createBlock() {
    if (!hasSequence()) { return randomBlock("IJLOSZT"); }
    return nextInSequence();
}
