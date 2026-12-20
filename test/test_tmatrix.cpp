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
    // Arrange
    TDynamicMatrix<int> m(3);
    for (size_t i = 0; i < m.size(); i++)
        for (size_t j = 0; j < m.size(); j++)
            m[i][j] = i * 10 + j;
    // Act
    TDynamicMatrix<int> m1(m);
    // Assert
    EXPECT_EQ(m, m1);
}

TEST(TDynamicMatrix, copied_matrix_has_its_own_memory)
{
    // Arrange
    TDynamicMatrix<int> m(3);
    for (size_t i = 0; i < m.size(); i++)
        for (size_t j = 0; j < m.size(); j++)
            m[i][j] = i * 10 + j;
    TDynamicMatrix<int> m1(m);
    // Act
    m1[0][0] = 999;
    // Assert
    EXPECT_NE(m[0][0], m1[0][0]);
    EXPECT_EQ(0, m[0][0]);
}

TEST(TDynamicMatrix, can_get_size)
{
    TDynamicMatrix<int> m(4);
    EXPECT_EQ(4, m.size());
}

TEST(TDynamicMatrix, can_set_and_get_element)
{
    TDynamicMatrix<int> m(3);
    m[0][0] = 42;
    EXPECT_EQ(42, m[0][0]);
}

TEST(TDynamicMatrix, throws_when_set_element_with_negative_index)
{
    TDynamicMatrix<int> m(3);
    ASSERT_ANY_THROW(m[0].at((size_t)-1) = 10);
}

TEST(TDynamicMatrix, throws_when_set_element_with_too_large_index)
{
    TDynamicMatrix<int> m(3);
    ASSERT_ANY_THROW(m[0].at(10) = 10);
}

TEST(TDynamicMatrix, can_assign_matrix_to_itself)
{
    // Arrange
    TDynamicMatrix<int> m(3);
    for (size_t i = 0; i < m.size(); i++)
        for (size_t j = 0; j < m.size(); j++)
            m[i][j] = i * 10 + j;
    // Act
    m = m;
    // Assert
    for (size_t i = 0; i < m.size(); i++)
        for (size_t j = 0; j < m.size(); j++)
            EXPECT_EQ((int)(i * 10 + j), m[i][j]);
}

TEST(TDynamicMatrix, can_assign_matrices_of_equal_size)
{
    // Arrange
    TDynamicMatrix<int> m1(3), m2(3);
    for (size_t i = 0; i < m1.size(); i++)
        for (size_t j = 0; j < m1.size(); j++)
        {
            m1[i][j] = i * 10 + j;
            m2[i][j] = (i * 10 + j) * 100;
        }
    // Act
    m2 = m1;
    // Assert
    EXPECT_EQ(m1, m2);
}

TEST(TDynamicMatrix, assign_operator_change_matrix_size)
{
    // Arrange
    TDynamicMatrix<int> m1(3), m2(7);
    // Act
    m2 = m1;
    // Assert
    EXPECT_EQ(3, m2.size());
}

TEST(TDynamicMatrix, can_assign_matrices_of_different_size)
{
    // Arrange
    TDynamicMatrix<int> m1(3), m2(7);
    for (size_t i = 0; i < m1.size(); i++)
        for (size_t j = 0; j < m1.size(); j++)
            m1[i][j] = i * 10 + j;
    for (size_t i = 0; i < m2.size(); i++)
        for (size_t j = 0; j < m2.size(); j++)
            m2[i][j] = (i * 10 + j) * 100;
    // Act
    m2 = m1;
    // Assert
    EXPECT_EQ(m1, m2);
    EXPECT_EQ(3, m2.size());
}

TEST(TDynamicMatrix, compare_equal_matrices_return_true)
{
    // Arrange
    TDynamicMatrix<int> m1(3), m2(3);
    for (size_t i = 0; i < m1.size(); i++)
        for (size_t j = 0; j < m1.size(); j++)
        {
            m1[i][j] = i * 10 + j;
            m2[i][j] = i * 10 + j;
        }
    // Act & Assert
    EXPECT_TRUE(m1 == m2);
}

TEST(TDynamicMatrix, compare_matrix_with_itself_return_true)
{
    // Arrange
    TDynamicMatrix<int> m(3);
    for (size_t i = 0; i < m.size(); i++)
        for (size_t j = 0; j < m.size(); j++)
            m[i][j] = i * 10 + j;
    // Act & Assert
    EXPECT_TRUE(m == m);
}

TEST(TDynamicMatrix, matrices_with_different_size_are_not_equal)
{
    // Arrange
    TDynamicMatrix<int> m1(3), m2(5);
    // Act & Assert
    EXPECT_TRUE(m1 != m2);
}

TEST(TDynamicMatrix, can_add_matrices_with_equal_size)
{
    // Arrange
    TDynamicMatrix<int> m1(3), m2(3);
    for (size_t i = 0; i < m1.size(); i++)
        for (size_t j = 0; j < m1.size(); j++)
        {
            m1[i][j] = i * 10 + j;
            m2[i][j] = (i * 10 + j) * 100;
        }
    // Act
    TDynamicMatrix<int> res = m1 + m2;
    // Assert
    for (size_t i = 0; i < res.size(); i++)
        for (size_t j = 0; j < res.size(); j++)
            EXPECT_EQ((int)(i * 10 + j) + (int)(i * 10 + j) * 100, res[i][j]);
}

TEST(TDynamicMatrix, cant_add_matrices_with_not_equal_size)
{
    // Arrange
    TDynamicMatrix<int> m1(3), m2(5);
    // Act & Assert
    ASSERT_ANY_THROW(m1 + m2);
}

TEST(TDynamicMatrix, can_subtract_matrices_with_equal_size)
{
    // Arrange
    TDynamicMatrix<int> m1(3), m2(3);
    for (size_t i = 0; i < m1.size(); i++)
        for (size_t j = 0; j < m1.size(); j++)
        {
            m1[i][j] = (i * 10 + j) * 100;
            m2[i][j] = i * 10 + j;
        }
    // Act
    TDynamicMatrix<int> res = m1 - m2;
    // Assert
    for (size_t i = 0; i < res.size(); i++)
        for (size_t j = 0; j < res.size(); j++)
            EXPECT_EQ((int)(i * 10 + j) * 100 - (int)(i * 10 + j), res[i][j]);
}

TEST(TDynamicMatrix, cant_subtract_matrixes_with_not_equal_size)
{
    // Arrange
    TDynamicMatrix<int> m1(3), m2(5);
    // Act & Assert
    ASSERT_ANY_THROW(m1 - m2);
}