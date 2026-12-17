#ifndef ROBOGM_SCOPEDCONNECTION_H
#define ROBOGM_SCOPEDCONNECTION_H

#include <functional>

class ScopedConnection {
 private:
  std::function<void()> disconnect_;

 public:
  ScopedConnection() = default;
  explicit ScopedConnection(std::function<void()> disconnect);

  ScopedConnection(const ScopedConnection&) = delete;
  ScopedConnection& operator=(const ScopedConnection&) = delete;

  ScopedConnection(ScopedConnection&& other);
  ScopedConnection& operator=(ScopedConnection&& other);

  ~ScopedConnection();

  explicit operator bool() const { return static_cast<bool>(disconnect_); }

  void reset();
};

#endif  // ROBOGM_SCOPEDCONNECTION_H