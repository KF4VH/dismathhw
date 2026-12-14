#include "permutation.h"

#include <iostream>
#include <stdexcept>

int main()
{
  try
  {
    constexpr int n = 4;
    std::vector<int> value = permutations::unrank(n, 0);

    do
    {
      for (int element : value)
      {
        std::cout << element << ' ';
      }
      std::cout << '\n';
    } while (permutations::next(value, n));

    std::cout << "count = " << permutations::count(n) << '\n';
  }
  catch (const std::exception &error)
  {
    std::cerr << "Error: " << error.what() << '\n';
    return 1;
  }
  return 0;
}
