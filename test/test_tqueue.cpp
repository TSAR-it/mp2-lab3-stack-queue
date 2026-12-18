#include "tqueue.h"
#include "tstack.h"
#include <string>

#include <gtest/gtest.h>

TEST(TQueue, rejects_zero_capacity)
{
  EXPECT_THROW(TQueue(0), const char*);
}

TEST(TQueue, rejects_negative_capacity)
{
  EXPECT_THROW(TQueue(-1), const char*);
}

TEST(TQueue, is_empty_after_creation)
{
  TQueue queue;

  EXPECT_TRUE(queue.IsEmpty());
}

TEST(TQueue, cannot_pop_from_empty_container)
{
  TQueue queue;

  EXPECT_THROW(queue.Pop(), const char*);
}

TEST(TQueue, cannot_read_from_empty_container)
{
  TQueue queue;

  EXPECT_THROW(queue.Front(), const char*);
}

TEST(TQueue, uses_all_available_space)
{
  TQueue queue(1);
  queue.Push(3);

  EXPECT_TRUE(queue.IsFull());
}

TEST(TQueue, doubles_capacity_when_full)
{
  TQueue queue(1);
  queue.Push(3);

  queue.Push(8);

  EXPECT_EQ(2, queue.GetCapacity());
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

TEST(TQueue, preserves_order_through_multiple_expansions)
{
  TQueue queue(1);
  for (int i = 0; i < 100; ++i)
    queue.Push(i);

  for (int i = 0; i < 100; ++i)
    ASSERT_EQ(i, queue.Pop());
}

TEST(TQueue, grows_after_wraparound_and_keeps_fifo_order)
{
  TQueue queue(3);
  for (int i = 1; i <= 3; ++i)
    queue.Push(i);
  queue.Pop();
  queue.Pop();
  queue.Push(4);
  queue.Push(5);
  queue.Push(6);

  for (int i = 3; i <= 6; ++i)
    ASSERT_EQ(i, queue.Pop());
}

TEST(TQueue, reuses_free_slots_before_growing)
{
  TQueue queue(3);
  for (int i = 0; i < 3; ++i)
    queue.Push(i);
  for (int i = 0; i < 100; ++i)
  {
    queue.Pop();
    queue.Push(i);
  }

  EXPECT_EQ(3, queue.GetCapacity());
}

TEST(TQueue, assigned_queue_can_grow_after_source_is_destroyed)
{
  TQueue target(1);
  {
    TQueue source(2);
    source.Push(3);
    source.Push(4);
    target = source;
  }
  target.Push(5);

  for (int i = 3; i <= 5; ++i)
    ASSERT_EQ(i, target.Pop());
}

TEST(TQueue, preserves_records_when_growing_after_wraparound)
{
  struct Student
  {
    std::string name;
    int group;
  };

  TQueue<Student> queue(2);
  queue.Push({"Alice", 1});
  queue.Push({"Bob", 2});
  queue.Pop();
  queue.Push({"Carol", 3});
  queue.Push({"Dave", 4});

  EXPECT_EQ("Bob", queue.Pop().name);
  EXPECT_EQ("Carol", queue.Pop().name);
  EXPECT_EQ(4, queue.Pop().group);
}

TEST(TQueue, stores_independent_copies_of_stacks)
{
  TStack<std::string> stack(1);
  stack.Push("first");
  TQueue<TStack<std::string>> queue(1);
  queue.Push(stack);
  stack.Push("second");
  queue.Push(stack);

  EXPECT_EQ("first", queue.Pop().Top());
  EXPECT_EQ("second", queue.Pop().Top());
}
