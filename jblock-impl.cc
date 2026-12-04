module JBlock;

import Block;
import <vector>;

namespace {
    const int bottom = Block::spawnRow;
    const int top = Block::spawnRow - 1;
}

// J..
// JJJ
JBlock::JBlock(int level): Block('J', level, {{top, 0}, {bottom, 0}, {bottom, 1}, {bottom, 2}}) {}

Block *JBlock::clone() const {return new JBlock(*this);}
