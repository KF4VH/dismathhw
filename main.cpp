#include "arrangements.h"
#include "combinations.h"
#include "permutation.h"

#include <cassert>
#include <cstdint>
#include <iostream>

void test_permutations()
{
    int expected[6][3] = {
        {0, 1, 2}, {0, 2, 1}, {1, 0, 2},
        {1, 2, 0}, {2, 0, 1}, {2, 1, 0},
    };
    int value[3];

    for (int i = 0; i < 6; ++i)
    {
        permutations::unrank(3, i, value);
        for (int j = 0; j < 3; ++j)
        {
            assert(value[j] == expected[i][j]);
        }
        assert(permutations::rank(value, 3) ==
               static_cast<std::uint64_t>(i));
    }
}

void test_arrangements()
{
    int expected[6][2] = {
        {0, 1}, {0, 2}, {1, 0}, {1, 2}, {2, 0}, {2, 1},
    };
    int value[2];

    for (int i = 0; i < 6; ++i)
    {
        arrangements::unrank(3, 2, i, value);
        for (int j = 0; j < 2; ++j)
        {
            assert(value[j] == expected[i][j]);
        }
        assert(arrangements::rank(value, 3, 2) ==
               static_cast<std::uint64_t>(i));
    }

    arrangements::unrank(4, 0, 0, nullptr);
    assert(arrangements::rank(nullptr, 4, 0) == 0);
}

void test_combinations()
{
    int expected[6][2] = {
        {0, 1}, {0, 2}, {0, 3}, {1, 2}, {1, 3}, {2, 3},
    };
    int value[2];

    for (int i = 0; i < 6; ++i)
    {
        combinations::unrank(4, 2, i, value);
        for (int j = 0; j < 2; ++j)
        {
            assert(value[j] == expected[i][j]);
        }
        assert(combinations::rank(value, 4, 2) ==
               static_cast<std::uint64_t>(i));
    }

    combinations::unrank(4, 0, 0, nullptr);
    assert(combinations::rank(nullptr, 4, 0) == 0);
}

int main()
{
    test_permutations();
    test_arrangements();
    test_combinations();
    std::cout << "All tests passed\n";
}
