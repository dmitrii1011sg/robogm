#ifndef ROBOGM_MAPVIEW_H
#define ROBOGM_MAPVIEW_H

#include <string>
#include <utility>

#include "engine/World.h"
#include "ui/components/map/IMapView.h"
#include "ui/components/map/TileVisual.h"
#include "ui/components/map/visual_policy/StandardVisualPolicy.h"

template <typename VisualPolicy = StandardVisualPolicy>
class MapView : public IMapView {
 public:
  explicit MapView(const World& world, VisualPolicy policy = VisualPolicy{})
      : world_(world), policy_(std::move(policy)) {}

  ViewMode getViewMode() const override { return viewMode_; }

  std::string getViewModeName() const override {
    switch (viewMode_) {
      case ViewMode::Standard:
        return "Standard";
      case ViewMode::HighlightEnemies:
        return "Enemies";
      case ViewMode::HighlightImpassable:
        return "Walls";
      case ViewMode::HighlightStatuses:
        return "Statuses";
      case ViewMode::HighlightMovementCost:
        return "MovementCost";
    }
    return "Standard";
  }

  void setViewMode(ViewMode mode) override { viewMode_ = mode; }

  void setTargeting(bool active, Position cursor = {1, 1},
                    int range = 0) override {
    targetingActive_ = active;
    cursorPos_ = cursor;
    targetRange_ = range;
  }

  void draw(IRenderer& renderer, int x, int y, int width,
            int height) const override {
    if (width <= 0 || height <= 0) return;

    const int mapWidth = width / 2;
    if (mapWidth <= 0) return;

    const Position playerPos =
        world_.getPlayerManager().getPlayer().getPosition();
    const int centerX = mapWidth / 2;
    const int centerY = height / 2;

    for (int screenY = 0; screenY < height; ++screenY) {
      for (int screenX = 0; screenX < mapWidth; ++screenX) {
        const Position gridPos =
            playerPos.translated(screenX - centerX, screenY - centerY);
        drawCell(renderer, x + screenX * 2, y + screenY, gridPos);
      }
    }

    renderer.resetColor();
  }

 private:
  const World& world_;
  VisualPolicy policy_;
  ViewMode viewMode_ = ViewMode::Standard;

  bool targetingActive_ = false;
  Position cursorPos_{1, 1};
  int targetRange_ = 0;

  void drawTile(IRenderer& renderer, int drawX, int drawY,
                const TileVisual& tile) const {
    renderer.setColor(tile.fg, tile.bg);
    renderer.drawString(drawX, drawY, tile.glyph);
  }

  void drawCell(IRenderer& renderer, int drawX, int drawY,
                Position gridPos) const {
    if (!world_.getGrid().isValidPosition(gridPos)) {
      drawTile(renderer, drawX, drawY, policy_.outOfBounds());
      return;
    }

    if (targetingActive_ && gridPos == cursorPos_) {
      drawTile(renderer, drawX, drawY, policy_.cursor());
      return;
    }

    const Cell& cell = world_.getGrid().getCell(gridPos);
    const CellVisibility vis = cell.getVisibility();

    if (vis == CellVisibility::Hidden) {
      drawTile(renderer, drawX, drawY, policy_.hidden());
      return;
    }

    if (tryDrawRobot(renderer, drawX, drawY, gridPos, vis)) return;
    if (tryDrawFactory(renderer, drawX, drawY, gridPos, vis)) return;

    drawTerrain(renderer, drawX, drawY, cell, vis);
  }

  bool tryDrawRobot(IRenderer& renderer, int drawX, int drawY, Position gridPos,
                    CellVisibility vis) const {
    if (vis != CellVisibility::Visible) return false;

    const Robot* robot = world_.getRobotAt(gridPos);
    if (robot == nullptr) return false;

    if (robot->getTeam() == Team::PLAYER) {
      drawTile(renderer, drawX, drawY, policy_.player());
    } else {
      drawTile(renderer, drawX, drawY,
               policy_.enemy(viewMode_ == ViewMode::HighlightEnemies));
    }
    return true;
  }

  bool tryDrawFactory(IRenderer& renderer, int drawX, int drawY,
                      Position gridPos, CellVisibility vis) const {
    if (!world_.getFactoryManager().isFactoryAt(gridPos)) return false;

    drawTile(renderer, drawX, drawY,
             policy_.factory(vis == CellVisibility::Visible));
    return true;
  }

  void drawTerrain(IRenderer& renderer, int drawX, int drawY, const Cell& cell,
                   CellVisibility vis) const {
    const bool visible = (vis == CellVisibility::Visible);
    if (!cell.isWalkable()) {
      drawTile(
          renderer, drawX, drawY,
          policy_.wall(visible, viewMode_ == ViewMode::HighlightImpassable));
      return;
    }

    if (viewMode_ == ViewMode::HighlightMovementCost) {
      renderer.setColor(policy_.movementCostColor(visible), Color::Black());
      renderer.drawString(drawX, drawY,
                          " " + std::to_string(cell.getMovementCost()));
      return;
    }

    if (viewMode_ == ViewMode::HighlightStatuses &&
        !cell.getStatuses().empty()) {
      drawTile(renderer, drawX, drawY,
               policy_.statusMarker(cell.getStatuses().size() > 1));
      return;
    }

    drawTile(renderer, drawX, drawY, policy_.floor(visible));
  }
};

#endif  // ROBOGM_MAPVIEW_H