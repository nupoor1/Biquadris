export module LevelFactory;

import Level;
import <string>;

// Factory: the only place that names concrete Level classes.
export class LevelFactory {
  public:
    static constexpr int minLevel = 0;
    static constexpr int maxLevel = 4;

    // Caller owns the result. `n` is clamped to [minLevel, maxLevel].
    // scriptFile is used by level 0 only.
    static Level *makeLevel(int n, const std::string &scriptFile);
};
