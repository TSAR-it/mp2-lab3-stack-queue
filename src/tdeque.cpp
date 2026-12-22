#ifndef TDEQUE_CPP
#define TDEQUE_CPP

#include "tdeque.h"
#include <algorithm>
#include <utility>

template<class T>
TDeque<T>::TDeque(int size) : capacity(size), count(0)
{
  if (capacity <= 0)
    throw "Invalid deque capacity";
  pMem = new T[capacity];
  head = tail = pMem;
}

template<class T>
TDeque<T>::TDeque(const TDeque& other) : TDeque(other.capacity)
{
  other.CopyTo(pMem);
  count = other.count;
  tail = IsFull() ? head : head + count;
}

template<class T>
TDeque<T>::~TDeque()
{
  delete[] pMem;
}

template<class T>
T* TDeque<T>::Next(T* position) const
{
  ++position;
  return position == pMem + capacity ? pMem : position;
}

template<class T>
T* TDeque<T>::Previous(T* position) const
{
  return position == pMem ? pMem + capacity - 1 : position - 1;
}

template<class T>
void TDeque<T>::CopyTo(T* destination) const
{
  // Сначала копируем участок от head до конца массива, затем от начала.
  int first = std::min(count, static_cast<int>(pMem + capacity - head));
  std::copy(head, head + first, destination);
  std::copy(pMem, pMem + (count - first), destination + first);
}

template<class T>
void TDeque<T>::Swap(TDeque& other) noexcept
{
  std::swap(capacity, other.capacity);
  std::swap(count, other.count);
  std::swap(pMem, other.pMem);
  std::swap(head, other.head);
  std::swap(tail, other.tail);
}

template<class T>
TDeque<T>& TDeque<T>::operator=(const TDeque& other)
{
  if (this != &other)
  {
    TDeque copy(other);
    Swap(copy);
  }
  return *this;
}

template<class T>
int TDeque<T>::GetSize() const
{
  return count;
}

template<class T>
int TDeque<T>::GetCapacity() const
{
  return capacity;
}

template<class T>
bool TDeque<T>::IsEmpty() const
{
  return count == 0;
}

template<class T>
bool TDeque<T>::IsFull() const
{
  return count == capacity;
}

template<class T>
int TDeque<T>::PhysicalIndex(int index) const
{
  if (index < 0 || index >= count)
    throw "Deque index out of range";

  // Индекс отсчитываем от head и при необходимости переходим к началу массива.
  unsigned int offset = static_cast<unsigned int>(head - pMem);
  return (offset + index) % capacity;
}

template<class T>
T& TDeque<T>::operator[](int index)
{
  return pMem[PhysicalIndex(index)];
}

template<class T>
const T& TDeque<T>::operator[](int index) const
{
  return pMem[PhysicalIndex(index)];
}

template<class T>
void TDeque<T>::Grow()
{
  const int maxInt = ~0u >> 1;
  if (capacity > maxInt / 2)
    throw "Cannot double deque capacity";

  TDeque larger(capacity * 2);
  CopyTo(larger.pMem);
  larger.count = count;
  larger.tail = larger.head + count;
  Swap(larger);
}

template<class T>
void TDeque<T>::PushFront(const T& value)
{
  if (IsFull())
    Grow();
  T* first = Previous(head);
  *first = value;
  head = first;
  ++count;
}

template<class T>
void TDeque<T>::PushBack(const T& value)
{
  if (IsFull())
    Grow();
  *tail = value;
  tail = Next(tail);
  ++count;
}

template<class T>
T TDeque<T>::PopFront()
{
  T value = Front();
  head = Next(head);
  --count;
  return value;
}

template<class T>
T TDeque<T>::Front() const
{
  if (IsEmpty())
    throw "Deque is empty";
  return *head;
}

template<class T>
T TDeque<T>::Back() const
{
  if (IsEmpty())
    throw "Deque is empty";
  // tail указывает на место следующей вставки.
  return *Previous(tail);
}

template<class T>
T TDeque<T>::PopBack()
{
  T value = Back();
  tail = Previous(tail);
  --count;
  return value;
}

#endif
