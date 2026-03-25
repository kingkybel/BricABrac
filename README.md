![BricABrac Banner](assets/banners/bric_a_brac_banner.svg)

# BricABrac

BricABrac is a loosely curated collection of teachable C++ utility snippets and experiments. Nothing here is over-engineered—expect reusable building blocks for any-oriented operations, CSV helpers, and a handful of toy utilities that prove small ideas at compile-time or via headers only.

## Highlights

- `include/anyutil.h` exposes `util::Var`, `Interval`, and trace-friendly comparisons that thrive in testing or small DSLs.
- `include/csvutil.h`/`src/csvutil.cc` pair electrify CSV inference, alias lookup, and conversion helpers keyed on case-insensitive strings.
- `include/bit_ops_on_enums.h` centralizes bit-T operations such as `setBits`/`bitIsSet`, now safe with transparent predicates that satisfy static analyzers.
- Tests live under `test/` (e.g., `anyutil_tests.cc`, `csvutil_tests.cc`) and exercise the utilities via GoogleTest.
- Shared project defaults are imported from `cmake-common/`, and the repo pulls in `DebugTrace` for tracing macros plus the usual static linking goodies.

## Layout

- `include/` — primary headers: `anyutil.h`, `csvutil.h`, `bit_ops_on_enums.h`, etc.
- `src/` — implementation units, currently `csvutil.cc` and `anyutil.cc`.
- `test/` — GoogleTest suites plus the `run_tests` binary wired to CTest.
- `assets/` — branding assets; the `banners/` folder holds this README’s SVG.
- `cmake-common/` and `DebugTrace/` are submodules providing shared build settings and tracing helpers.

## Build

Requires CMake `>= 3.26`, a C++23-capable compiler (`g++`, `clang++`, or MSVC), and Boost (at least `filesystem`/`date_time`).

```bash
git submodule update --init --recursive
cmake -S . -B build -DCMAKE_BUILD_TYPE=RelWithDebInfo
cmake --build build --parallel
```

Headers install under `include/dkyb` if you run `cmake --install`.

## Testing

```bash
cmake --build build --target run_tests
ctest --output-on-failure --test-dir build
```

## Powered by

Static analysis keeps the codebase honest. SonarCloud scans run on every `main` push.

[![SonarQubeCloud](assets/icons/logo-sonarqube-cloud-small.png)](https://sonarcloud.io/project/overview?id=kingkybel_TypeTraits)
