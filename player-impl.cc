module Player;

import BoardComponent;
import Board;
import Block;
import Level;
import LevelFactory;
import Effect;
import BlindEffect;
import HeavyEffect;
import ForceEffect;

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
    
    if (level->isHeavy()) {
        moveDown(1);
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
    
    if (level->isHeavy()) {
        moveDown(1);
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
    
    if (level->isHeavy()) {
        moveDown(1);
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
    
    if (level->isHeavy()) {
        moveDown(1);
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

    int dropLevel = current->getLevel();
    board->placeBlock(*current);
    placed.push_back(current);
    current = nullptr;
    int clearedrows = board->clearFullRows();

    if (clearedrows > 0) {
        score += ((current->getLevelGenerated()) + clearedrows) * ((current->getLevelGenerated()) + clearedrows);
    }

    for (auto it = placed.begin(); it != placed.end(); ) {
        if ((*it)->isCleared()) {
            score += ((*it)->getLevelGenerated() + 1) * ((*it)->getLevelGenerated() + 1);

            delete *it;
            it = placed.erase(it);
        } else {
            ++it;
        }
    }

    if (score > hiScore) {
        hiScore = score;
    }

    current = next;
    next = level->createBlock();
    turnover = true;
}

void Player::restart() {
    score = 0;
    turnover = false;
    delete board;
    delete current;
    delete next;
    delete level;
    board = new Board();
    level = LevelFactory::makeLevel(startLevel);;
    current = level->createBlock();
    next = level->createBlock();
    
    for (Block *block : placed) {
        delete block;
    }
}

void Player::levelUp();
void Player::levelDown();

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
    } else if (type == '*') {
        newblock = new StarBlock(lvl);
    } else {
        return false;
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
