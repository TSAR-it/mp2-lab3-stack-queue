#ifndef TQUEUE_H
#define TQUEUE_H

// Кольцевая очередь. Первым добавили — первым извлекли.
template<class T = int>
class TQueue
{
private:
  int capacity;
  int count;
  T* head; // первый элемент
  T* tail; // место следующей вставки
  T* pMem;

  void Grow();
  void Swap(TQueue& other) noexcept;
  T* Next(T* position) const;
  void CopyTo(T* destination) const;

public:
  explicit TQueue(int size = 10);
  TQueue(const TQueue& other);
  ~TQueue();
  TQueue& operator=(const TQueue& other);

  int GetSize() const;
  int GetCapacity() const;
  bool IsEmpty() const;
  bool IsFull() const;

  void Push(const T& value);
  T Pop();
  T Front() const;
};

// Компилятору нужны определения методов для каждого типа T.
#include "../src/tqueue.cpp"

#endif
