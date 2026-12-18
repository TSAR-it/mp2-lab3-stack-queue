#include "tstack.h"
#include "tqueue.h"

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

  TStack stack(size);
  TQueue queue(size);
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
  }

  std::cout << "\nСтек:";
  while (!stack.IsEmpty())
    std::cout << ' ' << stack.Pop();

  std::cout << "\nОчередь:";
  while (!queue.IsEmpty())
    std::cout << ' ' << queue.Pop();
  std::cout << '\n';
}
