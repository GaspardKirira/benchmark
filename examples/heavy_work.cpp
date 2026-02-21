#include <benchmark/benchmark.hpp>
#include <iostream>

static std::size_t compute()
{
  std::size_t sum = 0;
  for (std::size_t i = 0; i < 100000; ++i)
    sum += i;
  return sum;
}

int main()
{
  auto result = benchmark::run("compute", 50, []
                               {
    volatile auto x = compute();
    (void)x; });

  std::cout << "Average (ms): "
            << benchmark::to_ms(result.average) << "\n";

  return 0;
}
