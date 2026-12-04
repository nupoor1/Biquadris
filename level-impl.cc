module Level;

import Block;
import IBlock;
import JBlock;
import LBlock;
import OBlock;
import SBlock;
import ZBlock;
import TBlock;
import StarBlock;
import <string>;
import <vector>;
import <fstream>;
import <cstdlib>;

using namespace std;

Level::Level(int levelNum) : levelNum{levelNum} {}

Level::~Level() {}

int Level::getLevelNum() const { return levelNum; }

bool Level::isHeavy() const { return false; }

void Level::setRandom(bool random) {}

void Level::setSequenceFile(const string &file) {}

bool Level::onBlockPlaced(int rowsCleared) { return false; }

Block *Level::makeBlock(char type) const {
    switch (type) {
        case 'I': return new IBlock(levelNum);
        case 'J': return new JBlock(levelNum);
        case 'L': return new LBlock(levelNum);
        case 'O': return new OBlock(levelNum);
        case 'S': return new SBlock(levelNum);
        case 'Z': return new ZBlock(levelNum);
        case 'T': return new TBlock(levelNum);
        case '*': return new StarBlock(levelNum);
        default:  return nullptr;
    }
}

Block *Level::randomBlock(const string &weights) const {
    return makeBlock(weights[rand() % static_cast<int>(weights.size())]);
}

bool Level::loadSequence(const string &file) {
    ifstream in{file};
    vector<char> letters;
    string token;
    while (in >> token) {
        for (char c : token) {
            if (string{"IJLOSZT"}.find(c) != string::npos) {
                letters.push_back(c);
            }
        }
    }
    if (letters.empty()) { return false; }
    sequence = letters;
    index = 0;
    return true;
}

bool Level::hasSequence() const { return !sequence.empty(); }

Block *Level::nextInSequence() {
    char type = sequence[index];
    index = (index + 1) % static_cast<int>(sequence.size());
    return makeBlock(type);
}
