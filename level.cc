export module Level;

import Block;
import <string>;
import <vector>;

// Abstract block-selection policy. Each Player owns one Level.
export class Level {
    int levelNum;
    std::vector<char> sequence;
    int index = 0;

  protected:
    explicit Level(int levelNum);

    // New block of `type` tagged with this level; nullptr for an unknown type.
    Block *makeBlock(char type) const;

    // Uniform pick from `weights`; repeated letters raise the odds ("SSZZIJLOT").
    Block *randomBlock(const std::string &weights) const;

    // Loads block letters from a file. Returns false if the file has no letters.
    bool loadSequence(const std::string &file);
    bool hasSequence() const;

    // Next letter from the loaded sequence, wrapping to the start at the end.
    Block *nextInSequence();

  public:
    virtual ~Level();

    virtual Block *createBlock() = 0;
    int getLevelNum() const;
    virtual bool isHeavy() const;

    // norandom / random support; no effect outside levels 3 and 4.
    virtual void setRandom(bool random);
    virtual void setSequenceFile(const std::string &file);

    // Called after a block lands. Returns true if a star block must be dropped.
    virtual bool onBlockPlaced(int rowsCleared);
};
