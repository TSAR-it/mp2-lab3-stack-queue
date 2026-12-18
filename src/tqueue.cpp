#include "tqueue.h"

#include <stdexcept>

TQueue::TQueue(int size) : capacity(size), count(0), head(0), tail(0)
{
  if (capacity <= 0)
    throw std::invalid_argument("Invalid queue capacity");
  data = std::make_unique<int[]>(capacity);
}

TQueue::TQueue(const TQueue& other) : TQueue(other.capacity)
{
  // Копируем в порядке извлечения, даже если очередь пересекает конец массива.
  int index = other.head;
  for (int i = 0; i < other.count; ++i)
  {
    Push(other.data[index]);
    index = (index + 1) % capacity;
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
    throw std::overflow_error("Queue is full");
  data[tail] = value;
  tail = (tail + 1) % capacity;
  ++count;
}

int TQueue::Pop()
{
  int value = Front();
  head = (head + 1) % capacity;
  --count;
  return value;
}

int TQueue::Front() const
{
  if (IsEmpty())
    throw std::underflow_error("Queue is empty");
  return data[head];
}
