export module Level0;

import Level;
import Block;
import <string>;

// Blocks come from a sequence file, repeating from the start at the end.
export class Level0 : public Level {
  public:
    explicit Level0(const std::string &scriptFile);
    Block *createBlock() override;
};
