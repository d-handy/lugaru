# Contributing

## Workflow

1. Open an issue first, using one of the issue templates.
2. Create a branch from the current `master`:
   `<type>/<issue-number>-<short-description>`, e.g. `fix/42-uninitialized-yaw`.
3. Write commit messages following [Conventional Commits](https://www.conventionalcommits.org/):

   ```
   fix: initialize player yaw before use

   The level loader read playerYaw before it was set.

   Closes #42
   ```

   - Types: `feat`, `fix`, `refactor`, `perf`, `test`, `build`, `ci`, `docs`, `chore`
   - Summary in lowercase and imperative mood, no trailing period
   - The body explains why the change is needed
   - `Closes #<nr>` only in the commit that resolves the issue, otherwise `Refs #<nr>`
4. Keep one logical change per commit.
5. Record changes that players or contributors notice in
   [CHANGELOG.md](CHANGELOG.md) under `[Unreleased]`, with the issue number.

## Building

See the [README](README.md) and [COMPILING.md](COMPILING.md).
Before opening a pull request, build from a fresh build directory and
make sure no new compiler warnings appear.

## Design

Changes to menus, text in game or images in the documentation follow the
[design concept](Docs/design.md).

## Formatting

C and C++ sources follow [.clang-format](.clang-format), and CI checks them
with clang-format 21. Format your staged changes before committing:

```
git clang-format
```

To check all sources as CI does:

```
git ls-files -z -- 'Source/*.cpp' 'Source/*.hpp' 'Source/*.c' 'Source/*.h' 'Tests/*.cpp' \
  ':!:Source/Thirdparty/**' | xargs -0 clang-format --dry-run --Werror
```

Commits that only reformat are listed in
[.git-blame-ignore-revs](.git-blame-ignore-revs), so that `git blame` shows
the change before them. GitHub uses the file directly; locally, enable it once:

```
git config blame.ignoreRevsFile .git-blame-ignore-revs
```

## Tests

Unit tests live in `Tests/`, mirror the layout of `Source/` (tests for
`Source/Math/XYZ.hpp` are in `Tests/Math/XYZTest.cpp`) and use GoogleTest.
CI runs them with GCC, Clang and the sanitizers. New behaviour needs a test,
and every bug fix needs a test that fails without the fix.

- Compare floating point results with `EXPECT_NEAR` and an explicit
  tolerance, never with `==`.
- Check that a new test can fail: break the code it tests and run it once.
  A test that passes for wrong code tests nothing.

To see which code the tests run, build the `coverage` preset and run gcovr,
which reads its settings from [gcovr.cfg](gcovr.cfg). Open
`build/coverage/coverage.html` for the report; CI attaches it to every run
as the artifact `coverage-report`.

```
cmake --preset coverage
cmake --build --preset coverage
ctest --preset coverage
gcovr
```

## Code metrics

[Tools/progress_metrics.py](Tools/progress_metrics.py) prints code metrics
of one or more git refs as a Markdown table: code lines, extern
declarations, `new` and `delete`, `malloc` and `free`, and the number of
tests. Its docstring says what is counted. It reads the files with git and
does not touch the working tree.

```
python3 Tools/progress_metrics.py v0.1.0 master
```

[Tools/metrics_chart.py](Tools/metrics_chart.py) draws some of these
metrics for every commit since the fork as an SVG chart. After every push to
`master` the workflow `Metrics` draws it and replaces the branch `metrics`
with it; the README shows the chart from there.

```
python3 Tools/metrics_chart.py progress.svg
```

The tests of the scripts in `Tools/` use `unittest`; CI runs them:

```
python3 -m unittest discover -s Tools
```

## Static analysis

CI runs clang-tidy with the checks in [.clang-tidy](.clang-tidy) on the
lines a pull request changes; every finding there fails the build. The
existing code has many findings, which are cleaned up in their own issues.
Check your branch before opening a pull request:

```
cmake --preset ci-clang
git diff -U0 master -- Source Tests | clang-tidy-diff-21.py -p1 -path build/ci-clang -quiet
```

## Pull requests

- Reference the issue in the description (`Closes #<nr>`).
- The CI build must pass; `master` is protected and only accepts
  pull requests with a green build. CI builds the presets `ci-gcc` and
  `ci-clang`, in which warnings are errors; run them locally with
  `cmake --preset ci-gcc && cmake --build --preset ci-gcc`.
- Pull requests are squash-merged, so the commit messages become the
  documentation in the history.

## Releases

Releases follow the checklist in [Docs/releasing.md](Docs/releasing.md).
