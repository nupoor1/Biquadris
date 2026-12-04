module Level4;

import Level;
import Level3;
import Block;
import <vector>;

Level4::Level4() : Level3{4} {}

bool Level4::onBlockPlaced(int rowsCleared) {
    if (rowsCleared > 0) {
        placedWithoutClear = 0;
        return false;
    }
    ++placedWithoutClear;
    return placedWithoutClear % 5 == 0;
}
