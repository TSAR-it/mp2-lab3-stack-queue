#include "tqueue.h"

#include <gtest/gtest.h>
#include <stdexcept>

TEST(TQueue, rejects_zero_capacity)
{
  EXPECT_THROW(TQueue(0), std::invalid_argument);
}

TEST(TQueue, rejects_negative_capacity)
{
  EXPECT_THROW(TQueue(-1), std::invalid_argument);
}

TEST(TQueue, is_empty_after_creation)
{
  TQueue queue;

  EXPECT_TRUE(queue.IsEmpty());
}

TEST(TQueue, cannot_pop_from_empty_container)
{
  TQueue queue;

  EXPECT_THROW(queue.Pop(), std::underflow_error);
}

TEST(TQueue, cannot_read_from_empty_container)
{
  TQueue queue;

  EXPECT_THROW(queue.Front(), std::underflow_error);
}

TEST(TQueue, uses_all_available_space)
{
  TQueue queue(1);
  queue.Push(3);

  EXPECT_TRUE(queue.IsFull());
}

TEST(TQueue, rejects_push_when_full)
{
  TQueue queue(1);
  queue.Push(3);

  EXPECT_THROW(queue.Push(8), std::overflow_error);
}

TEST(TQueue, can_reuse_single_slot)
{
  TQueue queue(1);
  queue.Push(3);
  queue.Pop();
  queue.Push(-5);

  EXPECT_EQ(-5, queue.Pop());
}

TEST(TQueue, reads_without_removing)
{
  TQueue queue(2);
  queue.Push(3);
  queue.Push(7);
  queue.Front();

  EXPECT_EQ(2, queue.GetSize());
}

TEST(TQueue, reads_next_element)
{
  TQueue queue(2);
  queue.Push(3);
  queue.Push(7);

  EXPECT_EQ(3, queue.Front());
}

TEST(TQueue, removes_in_correct_order)
{
  TQueue queue(2);
  queue.Push(3);
  queue.Push(7);

  EXPECT_EQ(3, queue.Pop());
}

TEST(TQueue, advances_after_pop)
{
  TQueue queue(2);
  queue.Push(3);
  queue.Push(7);
  queue.Pop();

  EXPECT_EQ(7, queue.Pop());
}

TEST(TQueue, copy_has_independent_storage)
{
  TQueue queue(1);
  queue.Push(3);
  TQueue copy(queue);
  copy.Pop();
  copy.Push(9);

  EXPECT_EQ(3, queue.Pop());
}

TEST(TQueue, assignment_replaces_capacity)
{
  TQueue queue(2);
  queue.Push(3);
  queue.Push(7);
  TQueue target(4);
  target = queue;

  EXPECT_TRUE(target.IsFull());
}

TEST(TQueue, self_assignment_keeps_elements)
{
  TQueue queue(2);
  queue.Push(3);
  queue.Push(7);
  queue = queue;

  EXPECT_EQ(3, queue.Pop());
}

TEST(TQueue, oldest_element_stays_first_after_wraparound)
{
  TQueue queue(2);
  queue.Push(3);
  queue.Push(7);
  queue.Pop();
  queue.Push(11);

  EXPECT_EQ(7, queue.Front());
}

TEST(TQueue, copy_preserves_wrapped_order)
{
  TQueue queue(2);
  queue.Push(3);
  queue.Push(7);
  queue.Pop();
  queue.Push(11);
  TQueue copy(queue);
  copy.Pop();

  EXPECT_EQ(11, copy.Pop());
}

TEST(TQueue, assignment_preserves_wrapped_order)
{
  TQueue queue(2);
  queue.Push(3);
  queue.Push(7);
  queue.Pop();
  queue.Push(11);
  TQueue target(1);
  target = queue;

  EXPECT_EQ(7, target.Pop());
}
