#include "tmatrix.h"
#include <gtest.h>

TEST(TDynamicVector, can_create_vector_with_positive_length)
{
    ASSERT_NO_THROW(TDynamicVector<int> v(5));
}

TEST(TDynamicVector, cant_create_too_large_vector)
{
    ASSERT_ANY_THROW(TDynamicVector<int> v(MAX_VECTOR_SIZE + 1));
}

TEST(TDynamicVector, throws_when_create_vector_with_negative_length)
{
    ASSERT_ANY_THROW(TDynamicVector<int> v(-5));
}

TEST(TDynamicVector, can_create_copied_vector)
{
    TDynamicVector<int> v(10);
    ASSERT_NO_THROW(TDynamicVector<int> v1(v));
}

TEST(TDynamicVector, copied_vector_is_equal_to_source_one)
{
    // Arrange
    TDynamicVector<int> v(5);
    for (size_t i = 0; i < v.size(); i++)
        v[i] = i * 10;
    // Act
    TDynamicVector<int> v1(v);
    // Assert
    EXPECT_EQ(v, v1);
}

TEST(TDynamicVector, copied_vector_has_its_own_memory)
{
    // Arrange
    TDynamicVector<int> v(5);
    for (size_t i = 0; i < v.size(); i++)
        v[i] = i * 10;
    TDynamicVector<int> v1(v);
    // Act
    v1[0] = 999;
    // Assert
    EXPECT_NE(v[0], v1[0]);
    EXPECT_EQ(0, v[0]);
}

TEST(TDynamicVector, can_get_size)
{
    TDynamicVector<int> v(4);
    EXPECT_EQ(4, v.size());
}

TEST(TDynamicVector, can_set_and_get_element)
{
    TDynamicVector<int> v(4);
    v[0] = 4;
    EXPECT_EQ(4, v[0]);
}

TEST(TDynamicVector, throws_when_set_element_with_negative_index)
{
    TDynamicVector<int> v(5);
    ASSERT_ANY_THROW(v.at((size_t)-1) = 10);
}

TEST(TDynamicVector, throws_when_set_element_with_too_large_index)
{
    TDynamicVector<int> v(5);
    ASSERT_ANY_THROW(v.at(10) = 10);
}

TEST(TDynamicVector, can_assign_vector_to_itself)
{
    // Arrange
    TDynamicVector<int> v(5);
    for (size_t i = 0; i < v.size(); i++)
        v[i] = i;
    // Act
    v = v;
    // Assert
    for (size_t i = 0; i < v.size(); i++)
        EXPECT_EQ((int)i, v[i]);
}

TEST(TDynamicVector, can_assign_vectors_of_equal_size)
{
    // Arrange
    TDynamicVector<int> v1(5), v2(5);
    for (size_t i = 0; i < v1.size(); i++)
    {
        v1[i] = i;
        v2[i] = i * 10;
    }
    // Act
    v2 = v1;
    // Assert
    EXPECT_EQ(v1, v2);
}

TEST(TDynamicVector, assign_operator_change_vector_size)
{
    // Arrange
    TDynamicVector<int> v1(3), v2(7);
    // Act
    v2 = v1;
    // Assert
    EXPECT_EQ(3, v2.size());
}

TEST(TDynamicVector, can_assign_vectors_of_different_size)
{
    // Arrange
    TDynamicVector<int> v1(3), v2(7);
    for (size_t i = 0; i < v1.size(); i++)
        v1[i] = i;
    for (size_t i = 0; i < v2.size(); i++)
        v2[i] = i * 10;
    // Act
    v2 = v1;
    // Assert
    EXPECT_EQ(v1, v2);
    EXPECT_EQ(3, v2.size());
}

TEST(TDynamicVector, compare_equal_vectors_return_true)
{
    // Arrange
    TDynamicVector<int> v1(5), v2(5);
    for (size_t i = 0; i < v1.size(); i++)
    {
        v1[i] = i;
        v2[i] = i;
    }
    // Act & Assert
    EXPECT_TRUE(v1 == v2);
}

TEST(TDynamicVector, compare_vector_with_itself_return_true)
{
    // Arrange
    TDynamicVector<int> v(5);
    for (size_t i = 0; i < v.size(); i++)
        v[i] = i;
    // Act & Assert
    EXPECT_TRUE(v == v);
}

TEST(TDynamicVector, vectors_with_different_size_are_not_equal)
{
    // Arrange
    TDynamicVector<int> v1(5), v2(7);
    // Act & Assert
    EXPECT_TRUE(v1 != v2);
}

TEST(TDynamicVector, can_add_scalar_to_vector)
{
    // Arrange
    TDynamicVector<int> v(5);
    for (size_t i = 0; i < v.size(); i++)
        v[i] = i;
    // Act
    TDynamicVector<int> res = v + 10;
    // Assert
    for (size_t i = 0; i < res.size(); i++)
        EXPECT_EQ((int)i + 10, res[i]);
}

TEST(TDynamicVector, can_subtract_scalar_from_vector)
{
    // Arrange
    TDynamicVector<int> v(5);
    for (size_t i = 0; i < v.size(); i++)
        v[i] = i + 10;
    // Act
    TDynamicVector<int> res = v - 10;
    // Assert
    for (size_t i = 0; i < res.size(); i++)
        EXPECT_EQ((int)i, res[i]);
}

TEST(TDynamicVector, can_multiply_scalar_by_vector)
{
    // Arrange
    TDynamicVector<int> v(5);
    for (size_t i = 0; i < v.size(); i++)
        v[i] = i;
    // Act
    TDynamicVector<int> res = v * 3;
    // Assert
    for (size_t i = 0; i < res.size(); i++)
        EXPECT_EQ((int)i * 3, res[i]);
}

TEST(TDynamicVector, can_add_vectors_with_equal_size)
{
    // Arrange
    TDynamicVector<int> v1(5), v2(5);
    for (size_t i = 0; i < v1.size(); i++)
    {
        v1[i] = i;
        v2[i] = i * 10;
    }
    // Act
    TDynamicVector<int> res = v1 + v2;
    // Assert
    for (size_t i = 0; i < res.size(); i++)
        EXPECT_EQ((int)i + (int)i * 10, res[i]);
}

TEST(TDynamicVector, cant_add_vectors_with_not_equal_size)
{
    // Arrange
    TDynamicVector<int> v1(5), v2(7);
    // Act & Assert
    ASSERT_ANY_THROW(v1 + v2);
}

TEST(TDynamicVector, can_subtract_vectors_with_equal_size)
{
    // Arrange
    TDynamicVector<int> v1(5), v2(5);
    for (size_t i = 0; i < v1.size(); i++)
    {
        v1[i] = i * 10;
        v2[i] = i;
    }
    // Act
    TDynamicVector<int> res = v1 - v2;
    // Assert
    for (size_t i = 0; i < res.size(); i++)
        EXPECT_EQ((int)i * 10 - (int)i, res[i]);
}

TEST(TDynamicVector, cant_subtract_vectors_with_not_equal_size)
{
    // Arrange
    TDynamicVector<int> v1(5), v2(7);
    // Act & Assert
    ASSERT_ANY_THROW(v1 - v2);
}

TEST(TDynamicVector, can_multiply_vectors_with_equal_size)
{
    // Arrange
    TDynamicVector<int> v1(5), v2(5);
    for (size_t i = 0; i < v1.size(); i++)
    {
        v1[i] = i;
        v2[i] = i;
    }
    // Act
    int res = v1 * v2;
    // Assert: 0*0 + 1*1 + 2*2 + 3*3 + 4*4 = 30
    EXPECT_EQ(30, res);
}

TEST(TDynamicVector, cant_multiply_vectors_with_not_equal_size)
{
    // Arrange
    TDynamicVector<int> v1(5), v2(7);
    // Act & Assert
    ASSERT_ANY_THROW(v1 * v2);
}