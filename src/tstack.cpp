#include "tstack.h"

#include <algorithm>
#include <limits>
#include <stdexcept>

TStack::TStack(int size) : capacity(size), count(0)
{
  if (capacity <= 0)
    throw std::invalid_argument("Invalid stack capacity");
  data = std::make_unique<int[]>(capacity);
}

TStack::TStack(const TStack& other) : TStack(other.capacity)
{
  count = other.count;
  std::copy_n(other.data.get(), count, data.get());
}

TStack& TStack::operator=(const TStack& other)
{
  if (this != &other)
  {
    TStack copy(other);
    data.swap(copy.data);
    capacity = copy.capacity;
    count = copy.count;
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
  if (capacity > std::numeric_limits<int>::max() / 2)
    throw std::length_error("Cannot double stack capacity");

  auto newData = std::make_unique<int[]>(capacity * 2);
  std::copy_n(data.get(), count, newData.get());
  data.swap(newData);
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
  data[count++] = value;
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
    throw std::underflow_error("Stack is empty");
  return data[count - 1];
}
