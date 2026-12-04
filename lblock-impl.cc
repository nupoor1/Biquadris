module LBlock;

import Block;
import <vector>;

namespace {
    const int bottom = Block::spawnRow;
    const int top = Block::spawnRow - 1;
}

// LLL
LBlock::LBlock(int level): Block('L', level, {{top, 2}, {bottom, 0}, {bottom, 1}, {bottom, 2}}) {}

Block *LBlock::clone() const {return new LBlock(*this);}
