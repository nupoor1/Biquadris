module Level3;

import Level;
import Block;
import <vector>;
import DisappearBlock;
import <string>;
import <cstdlib>;

Level3::Level3() : Level{3} {}

Level3::Level3(int levelNum) : Level{levelNum} {}

Block *Level3::createBlock() {
    Block *block = (random || !hasSequence()) ? randomBlock("SSZZIJLOT") : nextInSequence();
    block->setHeaviness(1);

    // random mode: 1 in 5 blocks is a disappear block. level 4 inherits 
    if (random && std::rand() % 5 == 0) {
        block = new DisappearBlock{block};
    }

    return block;
}

bool Level3::isHeavy() const {return true;}

void Level3::setRandom(bool random) {this->random = random;}

void Level3::setSequenceFile(const std::string &file) {
    if (loadSequence(file)) {random = false;}
}
