#include "permutation.h"

namespace permutations
{

    namespace
    {

        std::uint64_t factorial(int n)
        {
            std::uint64_t result = 1;
            for (int i = 2; i <= n; ++i)
            {
                result *= static_cast<std::uint64_t>(i);
            }
            return result;
        }

    }

    void unrank(int n, std::uint64_t idx, int *result)
    {
        for (int position = 0; position < n; ++position)
        {
            const std::uint64_t block = factorial(n - position - 1);
            std::uint64_t selected = idx / block;
            idx %= block;

            for (int candidate = 0; candidate < n; ++candidate)
            {
                bool used = false;
                for (int i = 0; i < position; ++i)
                {
                    if (result[i] == candidate)
                    {
                        used = true;
                        break;
                    }
                }
                if (!used)
                {
                    if (selected == 0)
                    {
                        result[position] = candidate;
                        break;
                    }
                    --selected;
                }
            }
        }
    }

    std::uint64_t rank(const int *value, int n)
    {
        std::uint64_t result = 0;
        for (int position = 0; position < n; ++position)
        {
            std::uint64_t smaller_unused =
                static_cast<std::uint64_t>(value[position]);
            for (int i = 0; i < position; ++i)
            {
                if (value[i] < value[position])
                {
                    --smaller_unused;
                }
            }

            result += smaller_unused * factorial(n - position - 1);
        }
        return result;
    }

}
