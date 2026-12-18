#include "brackets.h"

#include <iostream>

int main()
{
  std::cout << "Введите скобочную последовательность из (){}[] без пробелов: ";
  std::string sequence;
  if (!std::getline(std::cin, sequence))
  {
    std::cerr << "Ошибка чтения строки.\n";
    return 1;
  }

  if (IsBalanced(sequence))
    std::cout << "Правильная скобочная последовательность.\n";
  else
    std::cout << "Неправильная скобочная последовательность.\n";
}
