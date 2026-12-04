export module LevelFactory;

import Level;
import <string>;

export class LevelFactory {
  public:
    static constexpr int minLevel = 0;
    static constexpr int maxLevel = 4;

    static Level *makeLevel(int n, const std::string &scriptFile);
};
