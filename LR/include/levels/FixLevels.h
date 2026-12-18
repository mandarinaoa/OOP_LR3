#pragma once
#include "LevelStrategy.h"
#include <vector>
#include <string>

class FixLevels final : public LevelStrategy{
private:
    static constexpr int ENEMY_VISION_RADIUS = 3;
    std::vector<LevelData> levels;
    void loadLevels(const std::string& folder);
public:
    FixLevels(const std::string& folder = "src/levels");
    LevelData makeLevel(int levelNumber) override;
    bool hasLevel(int levelNumber) const override;
    GameMode getMode() const override;
};
