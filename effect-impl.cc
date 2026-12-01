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

BoardComponent* Effect::setComponent(BoardComponent* component) {
    this->component = component
}

BoardComponent* Effect::getComponent() {
    return component;
}

BoardComponent* Effect::removeStack() {
    BoardComponent *temp = component;
    component = nullptr;

    return temp;
}
