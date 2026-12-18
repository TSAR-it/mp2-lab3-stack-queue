#include "brackets.h"
#include "tstack.h"

bool IsBalanced(const std::string& sequence)
{
  // На вершине хранится закрывающая скобка, которую ждём следующей.
  TStack<char> expected;
  for (char bracket : sequence)
  {
    switch (bracket)
    {
    case '(':
      expected.Push(')');
      break;
    case '[':
      expected.Push(']');
      break;
    case '{':
      expected.Push('}');
      break;
    case ')':
    case ']':
    case '}':
      if (expected.IsEmpty() || expected.Pop() != bracket)
        return false;
      break;
    default:
      return false;
    }
  }
  return expected.IsEmpty();
}
