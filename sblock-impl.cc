module SBlock;

import Block;
import <vector>;

namespace {
    const int bottom = Block::spawnRow;
    const int top = Block::spawnRow - 1;
}

// .SS
// SS.
SBlock::SBlock(int level): Block('S', level, {{top, 1}, {top, 2}, {bottom, 0}, {bottom, 1}}) {}

Block *SBlock::clone() const {return new SBlock(*this);}
