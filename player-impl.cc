module Player;

import BoardComponent;
import Board;
import Block;
import IBlock;
import JBlock;
import LBlock;
import OBlock;
import SBlock;
import ZBlock;
import TBlock;
import StarBlock;
import Level;
import LevelFactory;
import Effect;
import BlindEffect;
import HeavyEffect;
import ForceEffect;
import <string>;
import <vector>;

Player::~Player() {
    delete board;
    delete current;
    delete next;
    delete level;

    for (Block *block : placed) {
        delete block;
    }
}

void Player::moveLeft(int times) {
    for (int i = 0; i < times; ++i) {
        Block *temp = current->clone();
        temp->moveLeft();

        if (board->canFit(*temp)) {
            current->moveLeft();
        }

        delete temp;
    }

    if (board->onMove(*current)) {
        drop();

        return;
    }
    
    if (current->getHeaviness() > 0) {
        moveDown(current->getHeaviness());
    }
}

void Player::moveRight(int times) {
    for (int i = 0; i < times; ++i) {
        Block *temp = current->clone();
        temp->moveRight();

        if (board->canFit(*temp)) {
            current->moveRight();
        }

        delete temp;
    }

    if (board->onMove(*current)) {
        drop();

        return;
    }
    
    if (current->getHeaviness() > 0) {
        moveDown(current->getHeaviness());
    }
}

void Player::moveDown(int times) {
    for (int i = 0; i < times; ++i) {
        Block *temp = current->clone();
        temp->moveDown();

        if (board->canFit(*temp)) {
            current->moveDown();
        }

        delete temp;
    }
}

void Player::rotateCW(int times) {
    for (int i = 0; i < times; ++i) {
        Block *temp = current->clone();
        temp->rotateCW();

        if (board->canFit(*temp)) {
            current->rotateCW();
        }

        delete temp;
    }
    
    if (current->getHeaviness() > 0) {
        moveDown(current->getHeaviness());
    }
}

void Player::rotateCCW(int times) {
    for (int i = 0; i < times; ++i) {
        Block *temp = current->clone();
        temp->rotateCCW();

        if (board->canFit(*temp)) {
            current->rotateCCW();
        }

        delete temp;
    }
    
    if (current->getHeaviness() > 0) {
        moveDown(current->getHeaviness());
    }
}

void Player::drop() {
    bool canmove = true;

    while (canmove) {
        Block *temp = current->clone();
        temp->moveDown();

        if (board->canFit(*temp)) {
            current->moveDown();

            delete temp;
        } else {
            delete temp;
            
            canmove = false;
        }
    }

    Block *dropped = current;
    board->placeBlock(*current);
    placed.push_back(current);
    current = nullptr;
    int clearedrows = board->clearFullRows();

    if (clearedrows > 0) {
        int lineScore = level->getLevelNum() + clearedrows;
        score += lineScore * lineScore;
    }

    awardClearedBlocks();
    tickDisappear(dropped);

    if (level->onBlockPlaced(clearedrows)) {
        dropStar();
    }

    if (score > hiScore) {
        hiScore = score;
    }

    current = next;
    next = level->createBlock();
    lastCleared = clearedrows;
    turnover = true;
}

bool Player::isTurnOver() const {
    return turnover;
}

int Player::getLastCleared() const {
    return lastCleared;
}

void Player::resetTurnOver() {
    turnover = false;
    lastCleared = 0;
}

void Player::restart() {
    score = 0;
    turnover = false;
    lastCleared = 0;
    delete board;
    delete current;
    delete next;
    delete level;
    board = new Board();
    level = LevelFactory::makeLevel(startLevel, scriptFile);
    current = level->createBlock();
    next = level->createBlock();
    
    for (Block *block : placed) {
        delete block;
    }
    placed.clear();
}

void Player::levelUp() {
    int n = level->getLevelNum();
    if (n >= LevelFactory::maxLevel) {
        return;
    }
    Level *newLevel = LevelFactory::makeLevel(n + 1, scriptFile);
    delete level;
    level = newLevel;
}

void Player::levelDown() {
    int n = level->getLevelNum();
    if (n <= LevelFactory::minLevel) {
        return;
    }
    Level *newLevel = LevelFactory::makeLevel(n - 1, scriptFile);
    delete level;
    level = newLevel;
}

bool Player::setBlock(char type) {
    Block *newblock = nullptr;
    int lvl = level->getLevelNum();

    if (type == 'I') {
        newblock = new IBlock(lvl);
    } else if (type == 'J') {
        newblock = new JBlock(lvl);
    } else if (type == 'L') {
        newblock = new LBlock(lvl);
    } else if (type == 'O') {
        newblock = new OBlock(lvl);
    } else if (type == 'S') {
        newblock = new SBlock(lvl);
    } else if (type == 'Z') {
        newblock = new ZBlock(lvl);
    } else if (type == 'T') {
        newblock = new TBlock(lvl);
    } else {
        return false;
    }

    if (level->isHeavy()) {
        newblock->setHeaviness(1);
    } else {
        newblock->setHeaviness(0);
    }

    delete current;
    current = newblock;

    return true;
}

int Player::getScore() {
    return score;
}

int Player::getHiScore() {
    return hiScore;
}

BoardComponent& Player::getBoard() {
    return *board;
}

Level& Player::getLevel() {
    return *level;
}

Block& Player::getNextBlock() {
    return *next;
}

Block* Player::getCurrentBlock() {
    return current;
}

bool Player::isLost() {
    return (board->isGameOver() || (current && !board->canFit(*current)));
}

void Player::removeEffect(char effect) {
    board = board->removeEffect(effect);
}

void Player::addEffect(char effect) {
    if (effect == 'b') {
        board = new BlindEffect(board);
    } else if (effect == 'h') {
        board = new HeavyEffect(board);
    } else if (effect == 'f') {
        board = new ForceEffect(board);
    }
}

void Player::setstartLevel(int n) {
    startLevel = n;
}

void Player::setScriptFile(const std::string &file) {
    scriptFile = file;
}

void Player::dropStar() {
    Block *star = new StarBlock(level->getLevelNum());

    if (!board->canFit(*star)) {
        delete star;
        return;
    }

    while (true) {
        Block *temp = star->clone();
        temp->moveDown();
        bool fits = board->canFit(*temp);
        delete temp;

        if (!fits) {
            break;
        }

        star->moveDown();
    }

    board->placeBlock(*star);
    placed.push_back(star);

    int clearedrows = board->clearFullRows();

    if (clearedrows > 0) {
        int lineScore = level->getLevelNum() + clearedrows;
        score += lineScore * lineScore;
    }

    awardClearedBlocks();
    tickDisappear(star);
}

void Player::awardClearedBlocks() {
    for (auto it = placed.begin(); it != placed.end(); ) {
        if ((*it)->isCleared()) {
            score += (*it)->getPoints();

            delete *it;
            it = placed.erase(it);
        } else {
            ++it;
        }
    }
}

void Player::tickDisappear(Block *exempt) {
    for (auto it = placed.begin(); it != placed.end(); ) {
        if (*it != exempt && (*it)->tick()) {
            board->removeBlock(*it);

            delete *it;
            it = placed.erase(it);
        } else {
            ++it;
        }
    }
}
