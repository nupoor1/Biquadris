export module Level;

import Block;
import <string>;
import <vector>;

export class Level {
    int levelNum;
    std::vector<char> sequence;
    int index = 0;

  protected:
    explicit Level(int levelNum);

    Block *makeBlock(char type) const;

    Block *randomBlock(const std::string &weights) const;

    bool loadSequence(const std::string &file);
    bool hasSequence() const;

    Block *nextInSequence();

  public:
    virtual ~Level();

    virtual Block *createBlock() = 0;
    int getLevelNum() const;
    virtual bool isHeavy() const;

    virtual void setRandom(bool random);
    virtual void setSequenceFile(const std::string &file);

    virtual bool onBlockPlaced(int rowsCleared);
};
