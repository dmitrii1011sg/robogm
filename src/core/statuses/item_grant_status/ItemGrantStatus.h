#ifndef ROBOGM_ITEMGRANTSTATUS_H
#define ROBOGM_ITEMGRANTSTATUS_H

#include <string>

#include "core/inventory/item/Item.h"
#include "core/statuses/IStatus.h"

class ItemGrantStatus : public IStatus {
 private:
  Item item_;
  bool expired_ = false;

 public:
  explicit ItemGrantStatus(Item item);

  std::string getId() const override;
  std::string getName() const override;
  bool isExpired() const override;

  void attachTo(Robot& target) override;
  bool tryMergeWith(IStatus& incoming) override;

  Item getItem() const { return item_; }
};

#endif  // ROBOGM_ITEMGRANTSTATUS_H