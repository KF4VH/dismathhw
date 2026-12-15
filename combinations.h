#ifndef COMBINATIONS_H
#define COMBINATIONS_H

#include <cstdint>

namespace combinations
{

  void unrank(int n, int k, std::uint64_t idx, int *result);
  std::uint64_t rank(const int *value, int n, int k);

}

#endif
