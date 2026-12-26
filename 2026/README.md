## New Day Boilerplate Setup

Copy the template of the desired language into a new day

```bash
cp -rL temp.C day1
```

## Build and Execute

From this directory (e.g. 2026), generate the build files
whenever any CMakeLists.txt changes:

```bash
cmake -S . -B build
```

Build all days/parts. This typically builds `part1` and `test` in the dayX directory:

```bash
cmake --build build --parallel
```

## Unit Tests
The utils lib defines unit tests. Run them as follows:

```bash
ctest --test-dir build --output-on-failure
```


