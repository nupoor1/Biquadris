export module Level0;

import Level;
import Block;
import <vector>;
import <string>;

export class Level0 : public Level {
  public:
    explicit Level0(const std::string &scriptFile);
    Block *createBlock() override;
};
