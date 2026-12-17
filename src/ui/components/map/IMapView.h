#ifndef ROBOGM_IMAPVIEW_H
#define ROBOGM_IMAPVIEW_H

#include <string>

#include "core/geometry/Position.h"
#include "ui/components/base/IUIElement.h"
#include "ui/components/map/ViewMode.h"

class IMapView : public IUIElement {
 public:
  virtual ViewMode getViewMode() const = 0;
  virtual std::string getViewModeName() const = 0;
  virtual void setViewMode(ViewMode mode) = 0;
  virtual void setTargeting(bool active, Position cursor = {1, 1},
                            int range = 0) = 0;
};

#endif  // ROBOGM_IMAPVIEW_H