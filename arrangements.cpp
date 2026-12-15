#include "arrangements.h"

namespace arrangements
{

    namespace
    {

        std::uint64_t count(int n, int k)
        {
            std::uint64_t result = 1;
            for (int i = 0; i < k; ++i)
            {
                result *= static_cast<std::uint64_t>(n - i);
            }
            return result;
        }

    }

    void unrank(int n, int k, std::uint64_t idx, int *result)
    {
        for (int position = 0; position < k; ++position)
        {
            const std::uint64_t block =
                count(n - position - 1, k - position - 1);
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

    std::uint64_t rank(const int *value, int n, int k)
    {
        std::uint64_t result = 0;
        for (int position = 0; position < k; ++position)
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

            result += smaller_unused * count(n - position - 1, k - position - 1);
        }
        return result;
    }

}
