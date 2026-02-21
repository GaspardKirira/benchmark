#include <benchmark/benchmark.hpp>

#include <cassert>
#include <cstddef>
#include <iostream>

static void test_run_basic()
{
  auto r = benchmark::run("noop", 5, [] {});

  assert(r.name == "noop");
  assert(r.iterations == 5);

  // total should be >= 0, and min/max should be set
  assert(r.total.count() >= 0);
  assert(r.average.count() >= 0);
  assert(r.min.count() >= 0);
  assert(r.max.count() >= 0);

  // min <= avg <= max is generally expected for non-negative samples
  assert(r.min.count() <= r.average.count());
  assert(r.average.count() <= r.max.count());
}

static void test_conversions()
{
  benchmark::duration_ns d{1'000'000}; // 1 ms

  const double ms = benchmark::to_ms(d);
  const double us = benchmark::to_us(d);
  const double s = benchmark::to_s(d);

  assert(ms == 1.0);
  assert(us == 1000.0);
  assert(s == 0.001);
}

static void test_nonzero_work()
{
  volatile std::size_t sink = 0;

  auto r = benchmark::run("loop", 10, [&]
                          {
    for (std::size_t i = 0; i < 1000; ++i)
      sink += i; });

  assert(r.iterations == 10);
  assert(r.total.count() >= 0);
  assert(r.max.count() >= r.min.count());
}

int main()
{
  test_run_basic();
  test_conversions();
  test_nonzero_work();

  std::cout << "All tests passed\n";
  return 0;
}
