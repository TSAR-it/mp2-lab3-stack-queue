#ifndef TSTACK_H
#define TSTACK_H

// Стек на массиве. Последним добавили — первым извлекли.
class TStack
{
private:
  int capacity;
  int count;
  int* pMem;

  void Grow();

public:
  explicit TStack(int size = 10);
  TStack(const TStack& other);
  ~TStack();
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
