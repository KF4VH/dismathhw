#ifndef PERMUTATION_H
#define PERMUTATION_H

#include <cstdint>

namespace permutations
{

  void unrank(int n, std::uint64_t idx, int *result);
  std::uint64_t rank(const int *value, int n);

}

#endif