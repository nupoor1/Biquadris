export module Level3;

import Level;
import Block;
import <vector>;
import <string>;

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
