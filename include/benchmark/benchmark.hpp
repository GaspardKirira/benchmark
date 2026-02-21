#pragma once
#include <chrono>
#include <cstddef>
#include <functional>
#include <string>
#include <vector>
#include <numeric>
#include <algorithm>

namespace benchmark
{

  using clock = std::chrono::high_resolution_clock;
  using duration_ns = std::chrono::nanoseconds;

  /**
   * @brief Result of a benchmark run.
   */
  struct Result
  {
    std::string name;
    std::size_t iterations = 0;
    duration_ns total{};
    duration_ns average{};
    duration_ns min{};
    duration_ns max{};
  };

  /**
   * @brief Run a benchmark on a callable.
   *
   * @param name Benchmark name
   * @param iterations Number of iterations
   * @param fn Callable to measure
   * @return Result Aggregated statistics
   */
  template <typename Fn>
  Result run(const std::string &name,
             std::size_t iterations,
             Fn &&fn)
  {
    std::vector<duration_ns> samples;
    samples.reserve(iterations);

    for (std::size_t i = 0; i < iterations; ++i)
    {
      auto start = clock::now();
      fn();
      auto end = clock::now();

      samples.push_back(
          std::chrono::duration_cast<duration_ns>(end - start));
    }

    duration_ns total =
        std::accumulate(samples.begin(), samples.end(),
                        duration_ns{0});

    auto [min_it, max_it] =
        std::minmax_element(samples.begin(), samples.end());

    Result r;
    r.name = name;
    r.iterations = iterations;
    r.total = total;
    r.average = duration_ns(total.count() / iterations);
    r.min = *min_it;
    r.max = *max_it;

    return r;
  }

  /**
   * @brief Convert nanoseconds to milliseconds (double).
   */
  inline double to_ms(duration_ns d)
  {
    return d.count() / 1'000'000.0;
  }

  /**
   * @brief Convert nanoseconds to microseconds (double).
   */
  inline double to_us(duration_ns d)
  {
    return d.count() / 1'000.0;
  }

  /**
   * @brief Convert nanoseconds to seconds (double).
   */
  inline double to_s(duration_ns d)
  {
    return d.count() / 1'000'000'000.0;
  }

} // namespace benchmark
