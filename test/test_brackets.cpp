#include "brackets.h"

#include <gtest/gtest.h>

TEST(Brackets, accepts_empty_sequence)
{
  EXPECT_TRUE(IsBalanced(""));
}

TEST(Brackets, accepts_consecutive_pairs)
{
  EXPECT_TRUE(IsBalanced("(){}[]"));
}

TEST(Brackets, accepts_mixed_nesting)
{
  EXPECT_TRUE(IsBalanced("{[()()]([])}"));
}

TEST(Brackets, rejects_crossed_pairs)
{
  EXPECT_FALSE(IsBalanced("([)]"));
}

TEST(Brackets, rejects_unexpected_closing_bracket)
{
  EXPECT_FALSE(IsBalanced("[])"));
}

TEST(Brackets, rejects_unclosed_pair)
{
  EXPECT_FALSE(IsBalanced("{[]"));
}

TEST(Brackets, rejects_other_characters)
{
  EXPECT_FALSE(IsBalanced("(a)"));
}

TEST(Brackets, accepts_nesting_beyond_initial_stack_capacity)
{
  EXPECT_TRUE(IsBalanced(std::string(100, '[') + std::string(100, ']')));
}
