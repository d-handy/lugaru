# Changelog

All notable changes to this fork of Lugaru are documented in this file.

The format is based on [Keep a Changelog](https://keepachangelog.com/en/1.1.0/),
and this project adheres to [Semantic Versioning](https://semver.org/spec/v2.0.0.html).
Version numbers count from 0.1.0, the first release of this fork. Changes made
by the OSS Lugaru project up to its version 1.2 are in
[RELEASE-NOTES.md](RELEASE-NOTES.md).

## [Unreleased]

### Changed

- The difficulty menu has a heading image, the three choices in Fira Sans
  with the game speed of each below, and an Ember bar under the choice in
  focus (#103).
- Menu text buttons get their hit box from the width of the text in the
  menu font instead of 10 units per character (#103).
- The campaign map marks playable levels with an Ember disc and finished
  levels with a dark disc, both with a light ring, instead of red circles.
  The line to a playable level is Ember, lines between finished levels are
  dark (#101).

### Fixed

- The Linux build instructions now explain that CMake creates the `Data/`
  link automatically (#20).
- Escape in the player menu goes to the main menu when there is no player,
  instead of opening the campaign menu, which aborted the game (#104).
- `Menu::setText` keeps an explicit width and height instead of ignoring
  them (#103).
- Removing an expired decal no longer reads past the end of the decal list.
  A debug build could abort during a level with a `std::vector` assertion
  (#99).

## [0.2.0] - 2026-12-19

Tests, CI checks and code metrics, a new main menu, the choice of the
display, and fixes for the mouse and for loading data.

### Added

- The game starts at the desktop resolution when there is no config file,
  instead of a 1024x768 window (#16).
- Edges of characters and objects are smoothed by 8x multisample
  anti-aliasing; alpha-tested foliage is not (#25).
- New main menu artwork: logo, buttons, background and cursor in a dark
  design (#28).
- The main menu uses the full-resolution artwork at the positions of the
  menu redesign, and menus use the Fira Sans font (#34).
- A banner with the new menu artwork at the top of the README (#32).
- The CMake option `LUGARU_WARNINGS_AS_ERRORS` turns compiler warnings into
  errors (#40).
- CMake presets `debug`, `release`, `asan`, `ci-gcc` and `ci-clang`; each
  builds into `build/<preset>` (#42).
- The CMake option `LUGARU_SANITIZE` builds with the given sanitizers, e.g.
  `address,undefined` (#42).
- `.editorconfig` with the whitespace and indentation rules of the project,
  and a pull request template with a checklist (#44).
- `.git-blame-ignore-revs` lets `git blame` skip the formatting commit (#45).
- `.clang-tidy` with the bugprone, modernize and performance checks; CI
  checks the lines a pull request changes (#46).
- Unit tests with GoogleTest in `Tests/`, starting with the vector
  functions in `Math/XYZ.hpp`; CI runs them with GCC, Clang and the
  sanitizers. The CMake option `LUGARU_BUILD_TESTS` builds them; the presets
  turn it on (#47).
- Test coverage: the `coverage` preset and the CMake option
  `LUGARU_COVERAGE` instrument the code for gcov, and CI attaches a gcovr
  report to every run (#48).
- The window opens on the display with the most pixels instead of always
  on the first one; `--display N` chooses the display, counted from 1 (#68).
- The options menu chooses the display for the next start, automatic or a
  connected one by number and name; it is stored in `config.txt`, and
  `--display` takes precedence (#70).
- `Docs/design.md`: the design concept for all screens of the game, from the
  menus and the loading screen to the text in game and the images in the
  documentation (#83).
- `Tools/progress_metrics.py` prints code metrics of git refs as a Markdown
  table, to follow how the code changes from version to version (#86).
- The README shows a chart of the code metrics for every merge on master
  since the fork; a workflow redraws it after every push to master (#90).
- `Docs/releasing.md`: the steps to release a version, from the manual
  check to the tag and the next development version (#94).

### Changed

- The screen size from the config may be as large as the largest display
  mode of all connected displays, instead of a fixed 8000 px; 4K displays no
  longer fall back to 1024x768 (#16, #19).
- A screen size outside the limits is replaced as a whole by the desktop
  resolution and reported on stderr; before, each invalid dimension was set
  to 640 or 480 on its own (#19).
- The code is built as C++26 (#21, #51).
- CMake 3.30 or newer is required (#51).
- CI builds with GCC and Clang through the presets `ci-gcc` and `ci-clang`
  on Ubuntu 26.04, and warnings fail the build (#43).
- `.gitattributes` stores all text files with LF and marks images, sounds,
  models and animations as binary (#44).
- All C and C++ sources are formatted with clang-format with lines of at
  most 120 characters; the project style now also applies to C files, and
  CI checks the formatting (#45).
- The version follows the numbering of this fork and always includes the
  patch number: the main menu and `--version` show `0.2.0-dev` instead of
  `1.3-dev`, the macOS bundle `0.2.0` instead of `1.2` (#38).
- Compiler warnings are set on the `lugaru` target instead of globally, also
  apply to the C sources, and include `-Wparentheses` again (#40).
- `Version.hpp` is generated in the build directory instead of `Source/`.
  Delete a `Source/Version.hpp` left from an earlier build: `main.cpp`
  would include it before the generated one (#41).
- The screen size, the display modes, the command line options and the
  window event handling are defined in the core library instead of
  `main.cpp`, so tests can link any part of the game (#77).

### Fixed

- Aerial acrobatics compared the yaw angle with animation values, so their
  condition was always true while running (#22).
- Menus are no longer stretched horizontally on wide screens (#30).
- A data file that ends too early is read as zeros instead of
  indeterminate memory, and the game reports it on stderr (#40).
- After a libpng error, loading or saving a PNG no longer uses values
  that `longjmp` may have left undefined (#40).
- Animations without weapon targets, 60 of the original files, no longer
  print 424 short-read messages at every start; their weapon targets are
  zero (#74).
- Without an active player account, the start no longer reports "Tried to
  set active account to -1" (#75).
- The menu cursor moves like the desktop pointer, with its speed and
  acceleration, instead of slower; the mouse speed setting now applies to
  the camera only. In fullscreen menus on GNOME Wayland the cursor is
  visible again (#18, #81).
- Ctrl+G no longer turns on relative mouse mode in menus, where it hid the
  cursor on Wayland; a mouse released with Ctrl+G stays released when a menu
  opens or closes (#85).

## [0.1.0] - 2026-11-23

First release of this fork, based on OSS Lugaru 1.2 and its later changes.

### Added

- A README for this fork; the upstream README is in
  `Docs/README-upstream.md` (#8).
- A GitHub Actions workflow builds the game for every push and pull request
  to `master` (#10).
- Issue templates (#1) and contributing guidelines (#14).

### Changed

- CMake settings are scoped to the `lugaru` target (#12).

### Removed

- The upstream CI configurations for AppVeyor, GitLab CI and Doozer (#10).

### Fixed

- A freshly built game loads its textures when started from the build
  directory: the `Data` directory is linked into the build tree (#5).
- `.gitignore` no longer ignores every file whose name starts with `build`
  (#2).

[Unreleased]: https://github.com/d-handy/lugaru/compare/v0.2.0...HEAD
[0.2.0]: https://github.com/d-handy/lugaru/compare/v0.1.0...v0.2.0
[0.1.0]: https://github.com/d-handy/lugaru/releases/tag/v0.1.0
