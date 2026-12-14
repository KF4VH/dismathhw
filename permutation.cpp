#include "permutation.h"

#include <algorithm>
#include <stdexcept>

namespace permutations
{

    namespace
    {

        void validate_n(int n)
        {
            if (n < 1)
            {
                throw std::invalid_argument("n must be positive");
            }
        }

        void checked_multiply(Index a, Index b, Index &result)
        {
            if (a != 0 && b > UINT64_MAX / a)
            {
                throw std::overflow_error("uint64_t overflow");
            }
            result = a * b;
        }

        bool is_permutation(const std::vector<int> &value, int n)
        {
            if (static_cast<int>(value.size()) != n)
            {
                return false;
            }

            std::vector<bool> used(static_cast<std::size_t>(n), false);
            for (int element : value)
            {
                if (element < 0 || element >= n ||
                    used[static_cast<std::size_t>(element)])
                {
                    return false;
                }
                used[static_cast<std::size_t>(element)] = true;
            }
            return true;
        }

    } // namespace

    Index factorial(int n)
    {
        if (n == 0)
        {
            return 1;
        }
        validate_n(n);

        Index result = 1;
        for (int i = 2; i <= n; ++i)
        {
            checked_multiply(result, static_cast<Index>(i), result);
        }
        return result;
    }

    Index count(int n)
    {
        validate_n(n);
        return factorial(n);
    }

    std::vector<int> unrank(int n, Index idx)
    {
        validate_n(n);
        const Index count_value = count(n);
        if (idx >= count_value)
        {
            throw std::out_of_range("permutation index is out of range");
        }

        std::vector<int> available;
        available.reserve(static_cast<std::size_t>(n));
        for (int i = 0; i < n; ++i)
        {
            available.push_back(i);
        }

        std::vector<int> result;
        result.reserve(static_cast<std::size_t>(n));

        for (int remaining = n; remaining > 0; --remaining)
        {
            const Index block = factorial(remaining - 1);
            const std::size_t position = static_cast<std::size_t>(idx / block);
            idx %= block;

            result.push_back(available[position]);
            available.erase(
                available.begin() + static_cast<std::ptrdiff_t>(position));
        }

        return result;
    }

    bool next(std::vector<int> &value, int n)
    {
        validate_n(n);
        if (!is_permutation(value, n))
        {
            throw std::invalid_argument(
                "object is not a permutation of 0..n-1");
        }

        int i = static_cast<int>(value.size()) - 2;
        while (i >= 0 &&
               value[static_cast<std::size_t>(i)] >=
                   value[static_cast<std::size_t>(i + 1)])
        {
            --i;
        }
        if (i < 0)
        {
            return false;
        }

        int j = static_cast<int>(value.size()) - 1;
        while (value[static_cast<std::size_t>(j)] <=
               value[static_cast<std::size_t>(i)])
        {
            --j;
        }

        std::swap(value[static_cast<std::size_t>(i)],
                  value[static_cast<std::size_t>(j)]);

        int left = i + 1;
        int right = static_cast<int>(value.size()) - 1;
        while (left < right)
        {
            std::swap(value[static_cast<std::size_t>(left)],
                      value[static_cast<std::size_t>(right)]);
            ++left;
            --right;
        }

        return true;
    }

} // namespace permutations
