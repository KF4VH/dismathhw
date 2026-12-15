#ifndef ARRANGEMENTS_H
#define ARRANGEMENTS_H

#include <cstdint>

namespace arrangements
{

  void unrank(int n, int k, std::uint64_t idx, int *result);
  std::uint64_t rank(const int *value, int n, int k);

}

#endif
