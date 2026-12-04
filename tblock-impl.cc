module TBlock;

import Block;
import <vector>;

namespace {
    const int bottom = Block::spawnRow;
    const int top = Block::spawnRow - 1;
}

// TTT
// .T.
TBlock::TBlock(int level): Block('T', level, {{top, 0}, {top, 1}, {top, 2}, {bottom, 1}}) {}

Block *TBlock::clone() const {return new TBlock(*this);}
