#include <benchmark/benchmark.h>
#include "cache/LRUCache.hpp"
#include <memory>
#include <string>

using namespace cacheit;

static void BM_Put(benchmark::State& state) {
    auto cache = std::make_shared<LRUCache>(100000);

    for (auto _ : state) {
        for (int i = 0; i < state.range(0); ++i) {
            cache->put("key_" + std::to_string(i), "value");
        }
    }

    state.SetItemsProcessed(state.iterations() * state.range(0));
}

static void BM_Get(benchmark::State& state) {
    auto cache = std::make_shared<LRUCache>(100000);
    for (int i = 0; i < state.range(0); ++i) {
        cache->put("key_" + std::to_string(i), "value");
    }

    for (auto _ : state) {
        for (int i = 0; i < state.range(0); ++i) {
            benchmark::DoNotOptimize(cache->get("key_" + std::to_string(i)));
        }
    }

    state.SetItemsProcessed(state.iterations() * state.range(0));
}

// register benchmarks with different sizes
BENCHMARK(BM_Put)->Arg(1000)->Arg(10000)->Arg(50000);
BENCHMARK(BM_Get)->Arg(1000)->Arg(10000)->Arg(50000);

BENCHMARK_MAIN();