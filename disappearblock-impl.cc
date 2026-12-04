module DisappearBlock;

import Block;
import <vector>;

DisappearBlock::DisappearBlock(Block *shape): Block{shape->getType(), shape->getLevel(), shape->getCells()}, turnsLeft{10} {
    setHeaviness(shape->getHeaviness());
    delete shape;
}

Block *DisappearBlock::clone() const {
    return new DisappearBlock{*this};
}

bool DisappearBlock::tick() {
    if (turnsLeft > 0) {
        --turnsLeft;
    }
    return turnsLeft == 0;
}
