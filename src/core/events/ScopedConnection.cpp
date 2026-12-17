#include "ScopedConnection.h"

#include <utility>

ScopedConnection::ScopedConnection(std::function<void()> disconnect)
    : disconnect_(std::move(disconnect)) {}

ScopedConnection::ScopedConnection(ScopedConnection&& other)
    : disconnect_(std::move(other.disconnect_)) {
  other.disconnect_ = nullptr;
}

ScopedConnection& ScopedConnection::operator=(ScopedConnection&& other) {
  if (this != &other) {
    reset();
    disconnect_ = std::move(other.disconnect_);
    other.disconnect_ = nullptr;
  }
  return *this;
}

ScopedConnection::~ScopedConnection() { reset(); }

void ScopedConnection::reset() {
  if (disconnect_) {
    std::function<void()> fn = std::move(disconnect_);
    disconnect_ = nullptr;
    fn();
  }
}