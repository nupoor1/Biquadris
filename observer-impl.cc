module Observer;

import <vector>;
import <iostream>;

using namespace std;

void Subject::attach(Observer *obs) {
    for (auto it = observers.begin(); it != observers.end(); ++it) if (*it == obs) return;
    observers.push_back(obs);
    obs->notify();
}

void Subject::detach(Observer *obs) {
    for (auto it = observers.begin(); it != observers.end(); ++it) {
        if (*it == obs) {
            observers.erase(it);
            break;
        }
    }

    return;
}

void Subject::notifyObservers() const {
    for (auto &obs: observers)
        obs->notify();
}

Subject::~Subject() {}

Observer::~Observer() {}
