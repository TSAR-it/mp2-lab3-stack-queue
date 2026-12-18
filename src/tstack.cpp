#include "tstack.h"

TStack::TStack(int size) : capacity(size), count(0)
{
  if (capacity <= 0)
    throw "Invalid stack capacity";
  pMem = new int[capacity];
}

TStack::TStack(const TStack& other) : TStack(other.capacity)
{
  count = other.count;
  for (int i = 0; i < count; ++i)
    pMem[i] = other.pMem[i];
}

TStack::~TStack()
{
  delete[] pMem;
}

TStack& TStack::operator=(const TStack& other)
{
  if (this != &other)
  {
    int* newMem = new int[other.capacity];
    for (int i = 0; i < other.count; ++i)
      newMem[i] = other.pMem[i];

    delete[] pMem;
    pMem = newMem;
    capacity = other.capacity;
    count = other.count;
  }
  return *this;
}

int TStack::GetSize() const
{
  return count;
}

int TStack::GetCapacity() const
{
  return capacity;
}

void TStack::Grow()
{
  // Убираем старший бит из максимального значения unsigned int.
  const int maxInt = ~0u >> 1;
  if (capacity > maxInt / 2)
    throw "Cannot double stack capacity";

  int* newMem = new int[capacity * 2];
  for (int i = 0; i < count; ++i)
    newMem[i] = pMem[i];
  delete[] pMem;
  pMem = newMem;
  capacity *= 2;
}

bool TStack::IsEmpty() const
{
  return count == 0;
}

bool TStack::IsFull() const
{
  return count == capacity;
}

void TStack::Push(int value)
{
  if (IsFull())
    Grow();
  pMem[count++] = value;
}

int TStack::Pop()
{
  int value = Top();
  --count;
  return value;
}

int TStack::Top() const
{
  if (IsEmpty())
    throw "Stack is empty";
  return pMem[count - 1];
}
