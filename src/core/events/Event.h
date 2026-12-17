#ifndef ROBOGM_EVENT_H
#define ROBOGM_EVENT_H

#include <algorithm>
#include <cstddef>
#include <functional>
#include <memory>
#include <utility>
#include <vector>

#include "core/events/ScopedConnection.h"

template <typename... Args>
class Event {
 private:
  struct Subscriber {
    std::size_t id;
    std::function<void(Args...)> callback;
  };

  struct State {
    std::size_t nextId = 1;
    std::vector<Subscriber> subscribers;
  };

  mutable std::shared_ptr<State> state_ = std::make_shared<State>();

 public:
  Event() = default;

  Event(const Event&) : state_(std::make_shared<State>()) {}
  Event& operator=(const Event& other) {
    if (this != &other) {
      state_ = std::make_shared<State>();
    }
    return *this;
  }

  Event(Event&&) = default;
  Event& operator=(Event&&) = default;

  ScopedConnection subscribe(std::function<void(Args...)> callback) const {
    if (!callback) {
      return ScopedConnection{};
    }
    if (!state_) {
      state_ = std::make_shared<State>();
    }

    const std::size_t id = state_->nextId++;
    state_->subscribers.push_back({id, std::move(callback)});

    std::weak_ptr<State> weakState = state_;
    return ScopedConnection([weakState, id]() {
      if (auto locked = weakState.lock()) {
        std::erase_if(locked->subscribers,
                      [id](const Subscriber& s) { return s.id == id; });
      }
    });
  }

  void notify(Args... args) const {
    if (!state_ || state_->subscribers.empty()) {
      return;
    }

    auto snapshot = state_->subscribers;
    for (const auto& sub : snapshot) {
      if (sub.callback) {
        sub.callback(args...);
      }
    }
  }
};

#endif  // ROBOGM_EVENT_H