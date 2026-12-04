module Level0;

import Level;
import Block;
import <string>;

using namespace std;

Level0::Level0(const string &scriptFile) : Level{0} {
    loadSequence(scriptFile);
}

Block *Level0::createBlock() {
    // Unreadable or empty file: fall back to equal odds instead of crashing.
    if (!hasSequence()) { return randomBlock("IJLOSZT"); }
    return nextInSequence();
}
