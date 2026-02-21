# benchmark

Lightweight header-only C++ benchmarking utility.

Designed for modern C++ applications that need simple and reliable
micro-benchmarking without external dependencies.

This library provides:

-   Repeated function benchmarking
-   Total, average, min, max timings
-   Nanosecond precision
-   Simple unit conversion helpers

## Installation

### Using Vix Registry

``` bash
vix add gaspardkirira/benchmark
```

### Manual download

Download the latest release:

👉 https://github.com/GaspardKirira/benchmark/releases

Or clone:

``` bash
git clone https://github.com/GaspardKirira/benchmark.git
```

Add the `include/` directory to your project.

## Quick Example

``` cpp
#include <benchmark/benchmark.hpp>
#include <iostream>

int main()
{
  auto result = benchmark::run("sum", 1000, []{
    volatile int x = 0;
    for (int i = 0; i < 1000; ++i)
      x += i;
  });

  std::cout << "Average (us): "
            << benchmark::to_us(result.average) << "\n";
}
```

## Features

-   Header-only
-   Zero dependencies
-   C++17 compatible
-   Nanosecond precision
-   Total, average, min, max
-   Simple API
-   Deterministic behavior

## What this library provides

### Run a benchmark

``` cpp
auto result = benchmark::run("test", 1000, []{
  do_work();
});
```

Returns:

-   `name`
-   `iterations`
-   `total`
-   `average`
-   `min`
-   `max`

All durations are stored as `std::chrono::nanoseconds`.

## Convert units

``` cpp
benchmark::to_ms(result.total);
benchmark::to_us(result.average);
benchmark::to_s(result.total);
```

## Complexity

Each benchmark run executes the callable N times.

  Operation     Complexity
  ------------- ------------
  run           O(N)
  conversions   O(1)

Where N is the number of iterations.

## Design Philosophy

This is a minimal benchmarking helper.

It is not:

-   A statistical analysis framework
-   A profiler
-   A sampling-based performance tool
-   A replacement for Google Benchmark

The goal is:

-   Simplicity
-   Zero dependency
-   Small size
-   Easy embedding
-   Quick local measurements

It is ideal for:

-   Comparing two implementations
-   Testing algorithm improvements
-   Measuring hot paths
-   CI performance regression checks

## Tests

Run tests with:

``` bash
vix tests
```

## Examples

See the `examples/` directory:

-   basic.cpp
-   compare.cpp
-   heavy_work.cpp

Run an example:

``` bash
vix run examples/basic.cpp
```

## Why use this benchmark utility?

-   No heavy framework
-   No build system complexity
-   No macros
-   No reflection tricks
-   No global state

Just call a function and measure.

## Roadmap

Possible future additions:

-   Median
-   Percentiles
-   Warmup iterations
-   Throughput mode (ops/sec)
-   JSON export

## License

MIT License.

