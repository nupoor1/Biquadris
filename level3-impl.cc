module Level3;

import Level;
import Block;
import <string>;

using namespace std;

Level3::Level3() : Level{3} {}

Level3::Level3(int levelNum) : Level{levelNum} {}

Block *Level3::createBlock() {
    Block *block = (random || !hasSequence()) ? randomBlock("SSZZIJLOT") : nextInSequence();
    block->setHeaviness(1);
    return block;
}

bool Level3::isHeavy() const { return true; }

void Level3::setRandom(bool random) { this->random = random; }

void Level3::setSequenceFile(const string &file) {
    if (loadSequence(file)) { random = false; }
}
