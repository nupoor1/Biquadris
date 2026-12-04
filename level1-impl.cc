module Level1;

import Level;
import Block;
import <vector>;

Level1::Level1() : Level{1} {}

Block *Level1::createBlock() {
    return randomBlock("IIJJLLOOTTSZ");
}
