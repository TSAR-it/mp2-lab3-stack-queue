#include "tstack.h"

#include <gtest/gtest.h>
#include <stdexcept>

TEST(TStack, rejects_zero_capacity)
{
  EXPECT_THROW(TStack(0), std::invalid_argument);
}

TEST(TStack, rejects_negative_capacity)
{
  EXPECT_THROW(TStack(-1), std::invalid_argument);
}

TEST(TStack, is_empty_after_creation)
{
  TStack stack;

  EXPECT_TRUE(stack.IsEmpty());
}

TEST(TStack, cannot_pop_from_empty_container)
{
  TStack stack;

  EXPECT_THROW(stack.Pop(), std::underflow_error);
}

TEST(TStack, cannot_read_from_empty_container)
{
  TStack stack;

  EXPECT_THROW(stack.Top(), std::underflow_error);
}

TEST(TStack, uses_all_available_space)
{
  TStack stack(1);
  stack.Push(3);

  EXPECT_TRUE(stack.IsFull());
}

TEST(TStack, doubles_capacity_when_full)
{
  TStack stack(1);
  stack.Push(3);

  stack.Push(8);

  EXPECT_EQ(2, stack.GetCapacity());
}

TEST(TStack, can_reuse_single_slot)
{
  TStack stack(1);
  stack.Push(3);
  stack.Pop();
  stack.Push(-5);

  EXPECT_EQ(-5, stack.Pop());
}

TEST(TStack, reads_without_removing)
{
  TStack stack(2);
  stack.Push(3);
  stack.Push(7);
  stack.Top();

  EXPECT_EQ(2, stack.GetSize());
}

TEST(TStack, reads_next_element)
{
  TStack stack(2);
  stack.Push(3);
  stack.Push(7);

  EXPECT_EQ(7, stack.Top());
}

TEST(TStack, removes_in_correct_order)
{
  TStack stack(2);
  stack.Push(3);
  stack.Push(7);

  EXPECT_EQ(7, stack.Pop());
}

TEST(TStack, advances_after_pop)
{
  TStack stack(2);
  stack.Push(3);
  stack.Push(7);
  stack.Pop();

  EXPECT_EQ(3, stack.Pop());
}

TEST(TStack, copy_has_independent_storage)
{
  TStack stack(1);
  stack.Push(3);
  TStack copy(stack);
  copy.Pop();
  copy.Push(9);

  EXPECT_EQ(3, stack.Pop());
}

TEST(TStack, assignment_replaces_capacity)
{
  TStack stack(2);
  stack.Push(3);
  stack.Push(7);
  TStack target(4);
  target = stack;

  EXPECT_TRUE(target.IsFull());
}

TEST(TStack, self_assignment_keeps_elements)
{
  TStack stack(2);
  stack.Push(3);
  stack.Push(7);
  stack = stack;

  EXPECT_EQ(7, stack.Pop());
}

TEST(TStack, preserves_order_through_multiple_expansions)
{
  TStack stack(1);
  for (int i = 0; i < 100; ++i)
    stack.Push(i);

  for (int i = 0; i < 100; ++i)
    ASSERT_EQ(99 - i, stack.Pop());
}
