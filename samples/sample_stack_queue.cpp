#include "tstack.h"
#include "tqueue.h"
#include "tdeque.h"

#include <iostream>

int main()
{
  int size;
  std::cout << "Введите количество элементов: ";
  if (!(std::cin >> size) || size <= 0 || size > 1000000)
  {
    std::cerr << "Количество должно быть от 1 до 1000000.\n";
    return 1;
  }

  TStack stack;
  TQueue queue;
  TDeque deque;
  std::cout << "Введите целые числа: ";
  for (int i = 0; i < size; ++i)
  {
    int value;
    if (!(std::cin >> value))
    {
      std::cerr << "Ошибка ввода элемента.\n";
      return 1;
    }
    stack.Push(value);
    queue.Push(value);
    if (i % 2 == 0)
      deque.PushBack(value);
    else
      deque.PushFront(value);
  }

  std::cout << "\nСтек:";
  while (!stack.IsEmpty())
    std::cout << ' ' << stack.Pop();

  std::cout << "\nОчередь:";
  while (!queue.IsEmpty())
    std::cout << ' ' << queue.Pop();
  std::cout << "\nДек (вставка поочерёдно в конец и начало):";
  while (!deque.IsEmpty())
    std::cout << ' ' << deque.PopFront();
  std::cout << '\n';
}
