#ifndef TQUEUE_H
#define TQUEUE_H

#include "tdeque.h"

// Очередь использует только операции дека, сохраняющие порядок FIFO.
template<class T = int>
class TQueue
{
private:
  TDeque<T> data;

public:
  explicit TQueue(int size = 10);

  int GetSize() const;
  int GetCapacity() const;
  bool IsEmpty() const;
  bool IsFull() const;

  void Push(const T& value);
  T Pop();
  T Front() const;
};

#include "../src/tqueue.cpp"

#endif
