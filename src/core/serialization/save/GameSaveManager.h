#ifndef ROBOGM_GAMESAVEMANAGER_H
#define ROBOGM_GAMESAVEMANAGER_H

#include <memory>
#include <string>

#include "core/abilities/IAbility.h"
#include "core/entities/robot/Robot.h"
#include "core/game/base/GameState.h"
#include "core/game/base/IGame.h"
#include "core/game/base/LevelMode.h"
#include "core/game/difficulty/Difficulty.h"
#include "core/map/grid/Grid.h"
#include "core/map/map_generator/MapGenerator.h"
#include "core/serialization/save/SaveOperationResult.h"
#include "core/serialization/save/StatusSerializer.h"
#include "core/serialization/toml/TomlDocument.h"

class GameSaveManager {
 private:
  StatusSerializer statusSerializer_;

  void serializeGrid(TomlDocument& doc, const Grid& grid) const;
  void deserializeGrid(const TomlDocument& doc, Grid& grid) const;

  void serializeRobot(TomlDocument& doc, const std::string& prefix,
                      const Robot& robot) const;
  Robot deserializeRobot(const TomlDocument& doc, const std::string& prefix,
                         Team team, const Grid& grid) const;

  void loadInventory(const TomlDocument& doc, Robot& player) const;
  void loadWorldEntities(const TomlDocument& doc, MapData& mapData) const;
  std::unique_ptr<IGame> createGameInstance(
      LevelMode mode, int width, int height,
      const std::string& levelsPath) const;

  static std::string difficultyToString(Difficulty diff);
  static Difficulty stringToDifficulty(const std::string& str);

  static std::string levelModeToString(LevelMode mode);
  static LevelMode stringToLevelMode(const std::string& str);

  static std::string gameStateToString(GameState state);
  static GameState stringToGameState(const std::string& str);

  static std::shared_ptr<IAbility> createAbilityByIdAndLevel(
      const std::string& id, int level);

 public:
  SaveOperationResult saveGame(const IGame& game, const std::string& filePath,
                               bool useCustomTheme = false) const;
  SaveOperationResult loadGame(const std::string& filePath) const;
};

#endif  // ROBOGM_GAMESAVEMANAGER_H