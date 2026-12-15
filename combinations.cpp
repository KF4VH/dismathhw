#include "combinations.h"

#include <algorithm>
#include <numeric>

namespace combinations
{

    namespace
    {

        std::uint64_t count(int n, int k)
        {
            k = std::min(k, n - k);

            std::uint64_t result = 1;
            for (int i = 1; i <= k; ++i)
            {
                std::uint64_t numerator =
                    static_cast<std::uint64_t>(n - k + i);
                std::uint64_t denominator = static_cast<std::uint64_t>(i);

                const std::uint64_t common = std::gcd(numerator, denominator);
                numerator /= common;
                denominator /= common;

                const std::uint64_t result_common =
                    std::gcd(result, denominator);
                result /= result_common;
                denominator /= result_common;

                result *= numerator;
            }
            return result;
        }

    }

    void unrank(int n, int k, std::uint64_t idx, int *result)
    {
        int next_candidate = 0;
        for (int position = 0; position < k; ++position)
        {
            const int remaining = k - position - 1;
            const int last_candidate = n - remaining - 1;
            for (int candidate = next_candidate;
                 candidate <= last_candidate; ++candidate)
            {
                const std::uint64_t block =
                    count(n - candidate - 1, remaining);
                if (idx < block)
                {
                    result[position] = candidate;
                    next_candidate = candidate + 1;
                    break;
                }
                idx -= block;
            }
        }
    }

    std::uint64_t rank(const int *value, int n, int k)
    {
        std::uint64_t result = 0;
        int next_candidate = 0;
        for (int position = 0; position < k; ++position)
        {
            const int element = value[position];
            const int remaining = k - position - 1;
            for (int candidate = next_candidate; candidate < element;
                 ++candidate)
            {
                result += count(n - candidate - 1, remaining);
            }
            next_candidate = element + 1;
        }
        return result;
    }

}
