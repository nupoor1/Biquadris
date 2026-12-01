export module Observer;

import <vector>;

export class Observer {
  public:
    virtual void notify() = 0;
    virtual ~Observer();
};

export class Subject {
    std::vector<Observer *> observers{};
  public:
    virtual void attach(Observer *obs);
    virtual void detach(Observer *obs);
    virtual ~Subject();
  protected:
    void notifyObservers() const;
};
