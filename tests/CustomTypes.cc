#include <mutex>

#include "gtest/gtest.h"

#include "sigs.h"

class Mutex {
public:
  void lock()
  {
    locks_++;
  }

  [[nodiscard]] int locks() const
  {
    return locks_;
  }

  void unlock()
  {
    unlocks_++;
  }

  [[nodiscard]] int unlocks() const
  {
    return unlocks_;
  }

private:
  int locks_ = 0, unlocks_ = 0;
};

template <typename Mutex>
class Lock {
public:
  using mutex_type = Mutex;

  explicit Lock(Mutex &m_) : m(m_)
  {
    m.lock();
  }

  ~Lock()
  {
    m.unlock();
    EXPECT_EQ(m.locks(), m.unlocks());
    EXPECT_GT(m.locks(), 0);
  }

  Lock(const Lock &) = delete;
  Lock(Lock &&) = delete;

  Lock &operator=(const Lock &) = delete;
  Lock &operator=(Lock &&) = delete;

private:
  Mutex &m;
};

using LockMutex = Lock<Mutex>;

template <typename T>
using CustomSignal = sigs::BasicSignal<T, LockMutex>;

TEST(CustomTypes, signal)
{
  CustomSignal<void()> s;
  s.connect([] {});
  s();
}

TEST(CustomTypes, blocker)
{
  CustomSignal<void()> s;
  s.connect([] {});

  sigs::SignalBlocker sb(s);
  s();
}
