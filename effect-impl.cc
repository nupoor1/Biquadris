module Effect;

import BoardComponent;
import Block;
import <vector>;

Effect::Effect(BoardComponent* component) : component{component} {}

Effect::~Effect() {
    delete component;
}

void Effect::placeBlock(Block &block) {
    component->placeBlock(block);
}

bool Effect::canFit(Block &block) {
    return component->canFit(block);
}

int Effect::clearFullRows() {
    return component->clearFullRows();
}

bool Effect::isGameOver() {
    return component->isGameOver();
}

bool Effect::onMove(Block& block) {
    return component->onMove(block);
}

char Effect::visibleType(int row, int col) {
    return component->visibleType(row, col);
}

void Effect::removeBlock(Block *block) {
    component->removeBlock(block);
}

BoardComponent* Effect::setComponent(BoardComponent* component) {
    this->component = component;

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
        BoardComponent* rest = component;
        component = nullptr;

        delete this;

        return rest->removeEffect(effect);
    }

    component = component->removeEffect(effect);
    return this;
}
