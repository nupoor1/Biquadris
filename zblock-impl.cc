module ZBlock;

import Block;
import <vector>;

namespace {
    const int bottom = Block::spawnRow;
    const int top = Block::spawnRow - 1;
}

// ZZ.
// .ZZ
ZBlock::ZBlock(int level): Block('Z', level, {{top, 0}, {top, 1}, {bottom, 1}, {bottom, 2}}) {}

Block *ZBlock::clone() const {return new ZBlock(*this);}
