#include <benchmark/benchmark.hpp>
#include <iostream>

int main()
{
  auto result = benchmark::run("noop", 1000, [] {});

  std::cout << "Benchmark: " << result.name << "\n";
  std::cout << "Iterations: " << result.iterations << "\n";
  std::cout << "Total (ms): " << benchmark::to_ms(result.total) << "\n";
  std::cout << "Avg   (us): " << benchmark::to_us(result.average) << "\n";
  std::cout << "Min   (us): " << benchmark::to_us(result.min) << "\n";
  std::cout << "Max   (us): " << benchmark::to_us(result.max) << "\n";

  return 0;
}
