module Level2;

import Level;
import Block;
import <vector>;

Level2::Level2() : Level{2} {}

Block *Level2::createBlock() {
    return randomBlock("IJLOSZT");
}
