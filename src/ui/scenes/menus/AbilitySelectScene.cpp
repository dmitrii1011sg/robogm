#include "AbilitySelectScene.h"

#include <exception>
#include <utility>

#include "core/abilities/area_strike/AreaStrikeAbility.h"
#include "core/abilities/heal/HealAbility.h"
#include "core/abilities/ranged_strike/RangedStrikeAbility.h"
#include "core/abilities/teleport/TeleportAbility.h"
#include "core/game/base/Game.h"
#include "core/game/level_strategies/endless/EndlessLevelStrategy.h"
#include "core/game/level_strategies/file/FileLevelStrategy.h"
#include "core/game/level_strategies/random_finite/RandomFiniteLevelStrategy.h"
#include "ui/scenes/gameplay/MainScene.h"

AbilitySelectScene::AbilitySelectScene(IRenderer& renderer, int mapWidth,
                                       int mapHeight, LevelMode levelMode,
                                       Difficulty difficulty,
                                       bool useCustomTheme,
                                       std::string levelsFilePath)
    : renderer_(renderer),
      mapWidth_(mapWidth),
      mapHeight_(mapHeight),
      levelMode_(levelMode),
      difficulty_(difficulty),
      useCustomTheme_(useCustomTheme),
      levelsFilePath_(std::move(levelsFilePath)) {
  choices_.push_back(std::make_shared<AreaStrikeAbility>());
  choices_.push_back(std::make_shared<RangedStrikeAbility>());
  choices_.push_back(std::make_shared<HealAbility>());
  choices_.push_back(std::make_shared<TeleportAbility>());
}

void AbilitySelectScene::init() {
  auto menuContainer = std::make_shared<Container>(LayoutDirection::Vertical);
  menuContainer->addChild(std::make_shared<Label>("Choose starting ability:"),
                          2);

  optionLabels_.clear();
  for (std::size_t i = 0; i < choices_.size(); ++i) {
    auto lbl = std::make_shared<Label>("");
    optionLabels_.push_back(lbl);
    menuContainer->addChild(lbl, 1);
  }

  descLabel_ = std::make_shared<Label>("");
  menuContainer->addChild(descLabel_, 2);

  errorLabel_ = std::make_shared<Label>("");
  menuContainer->addChild(errorLabel_, 1);

  menuContainer->addChild(
      std::make_shared<Label>("   W/S: Navigate | ENTER: Confirm | ESC: Back"),
      1);

  updateLabels();
  buildCenteredPanel(std::move(menuContainer), " STARTING ABILITY ", 68, 13);
}

void AbilitySelectScene::updateLabels() {
  for (std::size_t i = 0; i < choices_.size(); ++i) {
    const std::string prefix = (i == selectedIndex_) ? " > " : "   ";
    optionLabels_[i]->setText(prefix + choices_[i]->getName() + " [" +
                              std::to_string(choices_[i]->getEnergyCost()) +
                              " EN]");
  }
  descLabel_->setText("Effect: " + choices_[selectedIndex_]->getDescription());
}

std::unique_ptr<IGame> AbilitySelectScene::createGameInstance() const {
  switch (levelMode_) {
    case LevelMode::RandomFinite:
      return std::make_unique<Game<RandomFiniteLevelStrategy<3>>>(
          RandomFiniteLevelStrategy<3>(mapWidth_, mapHeight_),
          LevelMode::RandomFinite, mapWidth_, mapHeight_, difficulty_);
    case LevelMode::Endless:
      return std::make_unique<Game<EndlessLevelStrategy>>(
          EndlessLevelStrategy(mapWidth_, mapHeight_), LevelMode::Endless,
          mapWidth_, mapHeight_, difficulty_);
    case LevelMode::FixedFile:
      return std::make_unique<Game<FileLevelStrategy>>(
          FileLevelStrategy(levelsFilePath_), LevelMode::FixedFile, mapWidth_,
          mapHeight_, difficulty_);
  }
  return nullptr;
}

void AbilitySelectScene::update(GameCommand cmd, SceneManager& manager) {
  switch (cmd) {
    case GameCommand::MoveUp:
      errorLabel_->setText("");
      selectedIndex_ = wrapIndex(selectedIndex_, -1, choices_.size());
      updateLabels();
      break;
    case GameCommand::MoveDown:
      errorLabel_->setText("");
      selectedIndex_ = wrapIndex(selectedIndex_, 1, choices_.size());
      updateLabels();
      break;
    case GameCommand::Select: {
      auto game = createGameInstance();
      ScopedConnection initLogConn = game->onLogEvent().subscribe(
          [&manager](LogCategory cat, const std::string& msg) {
            manager.emitLog(cat, msg);
          });
      game->startNewGame(choices_[selectedIndex_]);
      manager.clearAndPush(std::make_unique<MainScene>(
          renderer_, std::move(game), useCustomTheme_));
      break;
    }
    case GameCommand::Back:
      manager.popScene();
      break;
    case GameCommand::Quit:
      manager.quit();
      break;
    default:
      break;
  }
}