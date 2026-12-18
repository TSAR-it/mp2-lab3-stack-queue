#ifndef TQUEUE_H
#define TQUEUE_H

// Кольцевая очередь. Первым добавили — первым извлекли.
class TQueue
{
private:
  int capacity;
  int count;
  int* head; // первый элемент
  int* tail; // место следующей вставки
  int* pMem;

  void Grow();
  int* Next(int* position) const;
  void CopyTo(int* destination) const;

public:
  explicit TQueue(int size = 10);
  TQueue(const TQueue& other);
  ~TQueue();
  TQueue& operator=(const TQueue& other);

  int GetSize() const;
  int GetCapacity() const;
  bool IsEmpty() const;
  bool IsFull() const;

  void Push(int value);
  int Pop();
  int Front() const;
};

#endif
