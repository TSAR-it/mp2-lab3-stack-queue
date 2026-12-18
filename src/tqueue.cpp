#include "tqueue.h"

TQueue::TQueue(int size) : capacity(size), count(0)
{
  if (capacity <= 0)
    throw "Invalid queue capacity";
  pMem = new int[capacity];
  head = tail = pMem;
}

TQueue::TQueue(const TQueue& other) : TQueue(other.capacity)
{
  other.CopyTo(pMem);
  count = other.count;
  tail = IsFull() ? head : head + count;
}

TQueue::~TQueue()
{
  delete[] pMem;
}

int* TQueue::Next(int* position) const
{
  ++position;
  return position == pMem + capacity ? pMem : position;
}

void TQueue::CopyTo(int* destination) const
{
  int* current = head;
  for (int i = 0; i < count; ++i)
  {
    destination[i] = *current;
    current = Next(current);
  }
}

TQueue& TQueue::operator=(const TQueue& other)
{
  if (this != &other)
  {
    int* newMem = new int[other.capacity];
    other.CopyTo(newMem);

    delete[] pMem;
    pMem = newMem;
    capacity = other.capacity;
    count = other.count;
    head = pMem;
    tail = IsFull() ? head : head + count;
  }
  return *this;
}

int TQueue::GetSize() const
{
  return count;
}

int TQueue::GetCapacity() const
{
  return capacity;
}

void TQueue::Grow()
{
  // Убираем старший бит из максимального значения unsigned int.
  const int maxInt = ~0u >> 1;
  if (capacity > maxInt / 2)
    throw "Cannot double queue capacity";

  int* newMem = new int[capacity * 2];
  CopyTo(newMem);
  delete[] pMem;
  pMem = newMem;
  capacity *= 2;
  head = pMem;
  tail = head + count;
}

bool TQueue::IsEmpty() const
{
  return count == 0;
}

bool TQueue::IsFull() const
{
  return count == capacity;
}

void TQueue::Push(int value)
{
  if (IsFull())
    Grow();
  *tail = value;
  tail = Next(tail);
  ++count;
}

int TQueue::Pop()
{
  int value = Front();
  head = Next(head);
  --count;
  return value;
}

int TQueue::Front() const
{
  if (IsEmpty())
    throw "Queue is empty";
  return *head;
}
