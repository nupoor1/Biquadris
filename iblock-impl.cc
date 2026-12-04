module IBlock;

import Block;
import <vector>;

namespace {
    const int bottom = Block::spawnRow;
}

// IIII
IBlock::IBlock(int level): Block('I', level, {{bottom, 0}, {bottom, 1}, {bottom, 2}, {bottom, 3}}) {}

Block *IBlock::clone() const {return new IBlock(*this);}
