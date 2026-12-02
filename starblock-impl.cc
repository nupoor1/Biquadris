module StarBlock;

import Block;

StarBlock::StarBlock(int level): Block('*', level, {{Block::spawnRow, 5}}) {}

Block *StarBlock::clone() const {return new StarBlock(*this);}
