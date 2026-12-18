#include "tqueue.h"

#include <limits>
#include <stdexcept>

TQueue::TQueue(int size) : capacity(size), count(0)
{
  if (capacity <= 0)
    throw std::invalid_argument("Invalid queue capacity");
  data = std::make_unique<int[]>(capacity);
  head = tail = data.get();
}

TQueue::TQueue(const TQueue& other) : TQueue(other.capacity)
{
  other.CopyTo(data.get());
  count = other.count;
  tail = IsFull() ? head : head + count;
}

int* TQueue::Next(int* position) const
{
  ++position;
  return position == data.get() + capacity ? data.get() : position;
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
    TQueue copy(other);
    data.swap(copy.data);
    capacity = copy.capacity;
    count = copy.count;
    head = copy.head;
    tail = copy.tail;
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
  if (capacity > std::numeric_limits<int>::max() / 2)
    throw std::length_error("Cannot double queue capacity");

  auto newData = std::make_unique<int[]>(capacity * 2);
  CopyTo(newData.get());
  data.swap(newData);
  capacity *= 2;
  head = data.get();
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
    throw std::underflow_error("Queue is empty");
  return *head;
}
