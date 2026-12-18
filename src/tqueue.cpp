#ifndef TQUEUE_CPP
#define TQUEUE_CPP

#include "tqueue.h"
#include <algorithm>
#include <utility>

template<class T>
TQueue<T>::TQueue(int size) : capacity(size), count(0)
{
  if (capacity <= 0)
    throw "Invalid queue capacity";
  pMem = new T[capacity];
  head = tail = pMem;
}

template<class T>
TQueue<T>::TQueue(const TQueue& other) : TQueue(other.capacity)
{
  other.CopyTo(pMem);
  count = other.count;
  tail = IsFull() ? head : head + count;
}

template<class T>
TQueue<T>::~TQueue()
{
  delete[] pMem;
}

template<class T>
T* TQueue<T>::Next(T* position) const
{
  ++position;
  return position == pMem + capacity ? pMem : position;
}

template<class T>
void TQueue<T>::CopyTo(T* destination) const
{
  // Сначала копируем участок от head до конца массива, затем от начала.
  int first = std::min(count, static_cast<int>(pMem + capacity - head));
  std::copy(head, head + first, destination);
  std::copy(pMem, pMem + (count - first), destination + first);
}

template<class T>
void TQueue<T>::Swap(TQueue& other) noexcept
{
  std::swap(capacity, other.capacity);
  std::swap(count, other.count);
  std::swap(pMem, other.pMem);
  std::swap(head, other.head);
  std::swap(tail, other.tail);
}

template<class T>
TQueue<T>& TQueue<T>::operator=(const TQueue& other)
{
  if (this != &other)
  {
    TQueue copy(other);
    Swap(copy);
  }
  return *this;
}

template<class T>
int TQueue<T>::GetSize() const
{
  return count;
}

template<class T>
int TQueue<T>::GetCapacity() const
{
  return capacity;
}

template<class T>
bool TQueue<T>::IsEmpty() const
{
  return count == 0;
}

template<class T>
bool TQueue<T>::IsFull() const
{
  return count == capacity;
}

template<class T>
void TQueue<T>::Grow()
{
  const int maxInt = ~0u >> 1;
  if (capacity > maxInt / 2)
    throw "Cannot double queue capacity";

  TQueue larger(capacity * 2);
  CopyTo(larger.pMem);
  larger.count = count;
  larger.tail = larger.head + count;
  Swap(larger);
}

template<class T>
void TQueue<T>::Push(const T& value)
{
  if (IsFull())
    Grow();
  *tail = value;
  tail = Next(tail);
  ++count;
}

template<class T>
T TQueue<T>::Pop()
{
  T value = Front();
  head = Next(head);
  --count;
  return value;
}

template<class T>
T TQueue<T>::Front() const
{
  if (IsEmpty())
    throw "Queue is empty";
  return *head;
}

#endif
