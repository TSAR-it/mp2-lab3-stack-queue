#include "tdeque.h"

#include <gtest/gtest.h>
#include <string>

TEST(TDeque, rejects_zero_capacity)
{
  EXPECT_THROW(TDeque<int>(0), const char*);
}

TEST(TDeque, empty_deque_has_no_front)
{
  TDeque<int> deque;
  EXPECT_THROW(deque.Front(), const char*);
}

TEST(TDeque, empty_deque_has_no_back)
{
  TDeque<int> deque;
  EXPECT_THROW(deque.Back(), const char*);
}

TEST(TDeque, cannot_pop_front_from_empty_deque)
{
  TDeque<int> deque;
  EXPECT_THROW(deque.PopFront(), const char*);
}

TEST(TDeque, cannot_pop_back_from_empty_deque)
{
  TDeque<int> deque;
  EXPECT_THROW(deque.PopBack(), const char*);
}

TEST(TDeque, reuses_single_slot_from_either_end)
{
  TDeque<int> deque(1);
  deque.PushFront(1);
  EXPECT_EQ(1, deque.PopBack());
  deque.PushBack(2);
  EXPECT_EQ(2, deque.PopFront());
  EXPECT_TRUE(deque.IsEmpty());
}

TEST(TDeque, grows_at_front_after_wraparound)
{
  TDeque<int> deque(3);
  deque.PushBack(2);
  deque.PushBack(3);
  deque.PushFront(1);
  deque.PushFront(0);

  EXPECT_EQ(6, deque.GetCapacity());
  for (int i = 3; i >= 0; --i)
    ASSERT_EQ(i, deque.PopBack());
}

TEST(TDeque, grows_at_back_after_wraparound)
{
  TDeque<int> deque(3);
  deque.PushFront(2);
  deque.PushFront(1);
  deque.PushBack(3);
  deque.PushBack(4);

  for (int i = 1; i <= 4; ++i)
    ASSERT_EQ(i, deque.PopFront());
}

TEST(TDeque, front_and_back_do_not_remove_elements)
{
  TDeque<std::string> deque(2);
  deque.PushFront("first");
  deque.PushBack("last");

  EXPECT_EQ("first", deque.Front());
  EXPECT_EQ("last", deque.Back());
  EXPECT_EQ(2, deque.GetSize());
}

TEST(TDeque, copy_is_independent_after_wraparound)
{
  TDeque<int> deque(4);
  deque.PushBack(2);
  deque.PushFront(1);
  TDeque<int> copy(deque);
  deque.PopBack();
  deque.PushBack(3);

  EXPECT_EQ(2, copy.PopBack());
  EXPECT_EQ(1, copy.PopFront());
}

TEST(TDeque, assignment_preserves_order_when_full)
{
  TDeque<int> source(2), target;
  source.PushFront(1);
  source.PushBack(2);
  target = source;
  target.PushFront(0);

  for (int i = 0; i <= 2; ++i)
    ASSERT_EQ(i, target.PopFront());
}

TEST(TDeque, indexes_from_head_across_array_boundary)
{
  TDeque<int> deque(4);
  deque.PushBack(2);
  deque.PushBack(3);
  deque.PushFront(1);
  const auto& view = deque;

  for (int i = 0; i < view.GetSize(); ++i)
    EXPECT_EQ(i + 1, view[i]);
}

TEST(TDeque, index_returns_writable_reference)
{
  TDeque<std::string> deque(2);
  deque.PushFront("first");
  deque.PushBack("last");
  deque[1] = "changed";

  EXPECT_EQ("changed", deque.Back());
}

TEST(TDeque, indexes_follow_removal_and_growth)
{
  TDeque<int> deque(2);
  deque.PushBack(1);
  deque.PushBack(2);
  deque.PopFront();
  deque.PushBack(3);
  deque.PushBack(4);

  for (int i = 0; i < deque.GetSize(); ++i)
    EXPECT_EQ(i + 2, deque[i]);
}

TEST(TDeque, rejects_index_into_empty_deque)
{
  TDeque<int> deque;
  EXPECT_THROW(deque[0], const char*);
}

TEST(TDeque, rejects_negative_index)
{
  TDeque<int> deque;
  deque.PushBack(1);
  EXPECT_THROW(deque[-1], const char*);
}

TEST(TDeque, const_index_rejects_unused_capacity)
{
  TDeque<int> deque(4);
  deque.PushBack(1);
  const auto& view = deque;
  EXPECT_THROW(view[view.GetSize()], const char*);
}
