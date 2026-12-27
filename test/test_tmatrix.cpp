#include "tmatrix.h"

#include <gtest.h>

TEST(TDynamicMatrix, can_create_matrix_with_positive_length)
{
  ASSERT_NO_THROW(TDynamicMatrix<int> m(5));
}

TEST(TDynamicMatrix, cant_create_too_large_matrix)
{
  ASSERT_ANY_THROW(TDynamicMatrix<int> m(MAX_MATRIX_SIZE + 1));
}

TEST(TDynamicMatrix, throws_when_create_matrix_with_negative_length)
{
  ASSERT_ANY_THROW(TDynamicMatrix<int> m(-5));
}

TEST(TDynamicMatrix, can_create_copied_matrix)
{
  TDynamicMatrix<int> m(5);

  ASSERT_NO_THROW(TDynamicMatrix<int> m1(m));
}

TEST(TDynamicMatrix, copied_matrix_is_equal_to_source_one)
{
  TDynamicMatrix<int> a(3);
  a[0][0] = 7;
  TDynamicMatrix<int> b(a);
  EXPECT_EQ(a, b);
}

TEST(TDynamicMatrix, copied_matrix_has_its_own_memory)
{
  TDynamicMatrix<int> a(3);
  TDynamicMatrix<int> b(a);
  b[0][0] = 7;
  EXPECT_EQ(0, a[0][0]);
}

TEST(TDynamicMatrix, can_get_size)
{
  TDynamicMatrix<int> a(4);
  EXPECT_EQ(4, a.size());
}

TEST(TDynamicMatrix, can_set_and_get_element)
{
  TDynamicMatrix<int> a(3);
  a[1][2] = 4;
  EXPECT_EQ(4, a[1][2]);
}

TEST(TDynamicMatrix, throws_when_set_element_with_negative_index)
{
  TDynamicMatrix<int> a(3);
  ASSERT_ANY_THROW(a.at(-1).at(0) = 1);
}

TEST(TDynamicMatrix, throws_when_set_element_with_too_large_index)
{
  TDynamicMatrix<int> a(3);
  ASSERT_ANY_THROW(a.at(3).at(0) = 1);
}

TEST(TDynamicMatrix, can_assign_matrix_to_itself)
{
  TDynamicMatrix<int> a(3);
  ASSERT_NO_THROW(a = a);
  EXPECT_EQ(3, a.size());
}

TEST(TDynamicMatrix, can_assign_matrices_of_equal_size)
{
  TDynamicMatrix<int> a(3), b(3);
  ;a[0][0] = 7;
  b = a;
  EXPECT_EQ(a, b);
}

TEST(TDynamicMatrix, assign_operator_change_matrix_size)
{
  TDynamicMatrix<int> a(3), b(5);
  ;a = b;
  EXPECT_EQ(5, a.size());
}

TEST(TDynamicMatrix, can_assign_matrices_of_different_size)
{
  TDynamicMatrix<int> a(3), b(5);
  ;b[0][0] = 7;
  a = b;
  EXPECT_EQ(b, a);
}

TEST(TDynamicMatrix, compare_equal_matrices_return_true)
{
  TDynamicMatrix<int> a(3), b(3);
  ;EXPECT_TRUE(a == b);
}

TEST(TDynamicMatrix, compare_matrix_with_itself_return_true)
{
  TDynamicMatrix<int> a(3);
  EXPECT_TRUE(a == a);
}

TEST(TDynamicMatrix, matrices_with_different_size_are_not_equal)
{
  TDynamicMatrix<int> a(3), b(5);
  ;EXPECT_FALSE(a == b);
}

TEST(TDynamicMatrix, can_add_matrices_with_equal_size)
{
  TDynamicMatrix<int> a(3), b(3);
  ;a[0][0] = 5;
  b[0][0] = 2;
  EXPECT_EQ(7, (a + b)[0][0]);
}

TEST(TDynamicMatrix, cant_add_matrices_with_not_equal_size)
{
  TDynamicMatrix<int> a(3), b(5);
  ;ASSERT_ANY_THROW(a + b);
}

TEST(TDynamicMatrix, can_subtract_matrices_with_equal_size)
{
  TDynamicMatrix<int> a(3), b(3);
  ;a[0][0] = 5;
  b[0][0] = 2;
  EXPECT_EQ(3, (a - b)[0][0]);
}

TEST(TDynamicMatrix, cant_subtract_matrixes_with_not_equal_size)
{
  TDynamicMatrix<int> a(3), b(5);
  ;ASSERT_ANY_THROW(a - b);
}


TEST(TDynamicMatrix, can_multiply_matrices)
{
  TDynamicMatrix<int> a(2), b(2);
  a[0][0] = 1; a[0][1] = 2; a[1][0] = 3; a[1][1] = 4;
  b[0][0] = 5; b[0][1] = 6; b[1][0] = 7; b[1][1] = 8;
  TDynamicMatrix<int> c = a * b;
  EXPECT_EQ(19, c[0][0]);
  EXPECT_EQ(22, c[0][1]);
  EXPECT_EQ(43, c[1][0]);
  EXPECT_EQ(50, c[1][1]);
}

TEST(TDynamicMatrix, can_multiply_matrix_by_vector_and_scalar)
{
  TDynamicMatrix<int> a(2);
  TDynamicVector<int> v(2);
  a[0][0] = 1; a[0][1] = 2; a[1][0] = 3; a[1][1] = 4;
  v[0] = 5; v[1] = 6;
  EXPECT_EQ(17, (a * v)[0]);
  EXPECT_EQ(39, (a * v)[1]);
  EXPECT_EQ(8, (a * 2)[1][1]);
}
