#ifndef TSTACK_H
#define TSTACK_H

#include <memory>

// Стек на массиве. Последним добавили — первым извлекли.
class TStack
{
private:
  int capacity;
  int count;
  std::unique_ptr<int[]> data;

  void Grow();

public:
  explicit TStack(int size = 10);
  TStack(const TStack& other);
  TStack& operator=(const TStack& other);

  int GetSize() const;
  int GetCapacity() const;
  bool IsEmpty() const;
  bool IsFull() const;

  void Push(int value);
  int Pop();
  int Top() const;
};

#endif
