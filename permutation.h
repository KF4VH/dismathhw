#ifndef PERMUTATION_H
#define PERMUTATION_H

#include <cstddef>
#include <cstdint>
#include <vector>

namespace permutations
{

  using Index = std::uint64_t;

  Index count(int n);
  Index factorial(int n);
  std::vector<int> unrank(int n, Index idx);
  bool next(std::vector<int> &value, int n);

}

#endif