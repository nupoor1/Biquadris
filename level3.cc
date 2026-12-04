export module Level3;

import Level;
import Block;
import <string>;

// S and Z at 2/9 each, other blocks at 1/9 each. Blocks are heavy.
// norandom FILE switches to a sequence file; random switches back.
export class Level3 : public Level {
    bool random = true;

  protected:
    explicit Level3(int levelNum);

  public:
    Level3();
    Block *createBlock() override;
    bool isHeavy() const override;
    void setRandom(bool random) override;
    void setSequenceFile(const std::string &file) override;
};
