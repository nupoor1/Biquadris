module OBlock;

import Block;
import <vector>;

namespace {
    const int bottom = Block::spawnRow;
    const int top = Block::spawnRow - 1;
}

// OO
// OO
OBlock::OBlock(int level): Block('O', level, {{top, 0}, {top, 1}, {bottom, 0}, {bottom, 1}}) {}

Block *OBlock::clone() const {return new OBlock(*this);}
