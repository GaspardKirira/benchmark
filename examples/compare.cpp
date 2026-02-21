#include <benchmark/benchmark.hpp>
#include <iostream>
#include <vector>
#include <algorithm>

int main()
{
  constexpr std::size_t iterations = 100;

  auto r1 = benchmark::run("push_back", iterations, []
                           {
    std::vector<int> v;
    for (int i = 0; i < 1000; ++i)
      v.push_back(i); });

  auto r2 = benchmark::run("reserve + push_back", iterations, []
                           {
    std::vector<int> v;
    v.reserve(1000);
    for (int i = 0; i < 1000; ++i)
      v.push_back(i); });

  std::cout << r1.name << " avg (ms): "
            << benchmark::to_ms(r1.average) << "\n";

  std::cout << r2.name << " avg (ms): "
            << benchmark::to_ms(r2.average) << "\n";

  return 0;
}
