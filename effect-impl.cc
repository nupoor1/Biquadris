module Effect;

import BoardComponent;
import Block;

Effect(BoardComponent* component) {
    this->component = component;
}

Effect::~Effect() {
    delete component;
}

void Effect::placeBlock(Block &block) {
    component->placeBlock();
}

bool Effect::canFit(Block &block) {
    component->canFit();
}

int Effect::clearFullRows() {
    component->clearFullRows();
}

bool Effect::isGameOver() {
    component->isGameOver();
}

void Effect::dropStar() {
    component->dropStar();
}

bool Effect::onMove(Block& block) {
    component->onMove(block);
}

char Effect::visibleType(int row, int col) {
    component->visibleType(row, col);
}

void Effect::removeBlock(Block *block) {
    component->removeBlock(block);
}

BoardComponent* Effect::setComponent(BoardComponent* component) {
    this->component = component

    return this->component;
}

BoardComponent* Effect::getComponent() {
    return component;
}

BoardComponent* Effect::removeStack() {
    BoardComponent *temp = component;
    component = nullptr;

    return temp;
}

BoardComponent* Effect::removeEffect(char effect) {
    if (getEffect() == effect) {
        BoardComponent* temp = component;
        component = nullptr;
        
        delete this;
        
        return temp;
    }

    component = component->removeEffect(effect);
    return this;
}
