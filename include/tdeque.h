#ifndef TDEQUE_H
#define TDEQUE_H

// Двусторонняя очередь на кольцевом массиве.
template<class T = int>
class TDeque
{
private:
  int capacity;
  int count;
  T* head; // первый элемент
  T* tail; // место следующей вставки
  T* pMem;

  void Grow();
  void Swap(TDeque& other) noexcept;
  T* Next(T* position) const;
  T* Previous(T* position) const;
  void CopyTo(T* destination) const;

public:
  explicit TDeque(int size = 10);
  TDeque(const TDeque& other);
  ~TDeque();
  TDeque& operator=(const TDeque& other);

  int GetSize() const;
  int GetCapacity() const;
  bool IsEmpty() const;
  bool IsFull() const;

  void PushFront(const T& value);
  void PushBack(const T& value);
  T PopFront();
  T PopBack();
  T Front() const;
  T Back() const;
};

// Компилятору нужны определения методов для каждого типа T.
#include "../src/tdeque.cpp"

#endif
