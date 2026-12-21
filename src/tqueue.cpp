#ifndef TQUEUE_CPP
#define TQUEUE_CPP

#include "tqueue.h"

template<class T>
TQueue<T>::TQueue(int size) : data(size)
{
}

template<class T>
int TQueue<T>::GetSize() const
{
  return data.GetSize();
}

template<class T>
int TQueue<T>::GetCapacity() const
{
  return data.GetCapacity();
}

template<class T>
bool TQueue<T>::IsEmpty() const
{
  return data.IsEmpty();
}

template<class T>
bool TQueue<T>::IsFull() const
{
  return data.IsFull();
}

template<class T>
void TQueue<T>::Push(const T& value)
{
  data.PushBack(value);
}

template<class T>
T TQueue<T>::Pop()
{
  return data.PopFront();
}

template<class T>
T TQueue<T>::Front() const
{
  return data.Front();
}

#endif
