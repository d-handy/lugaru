<p align="center">
  <img src="Docs/banner_readme_2560x640@2x.png" alt="Lugaru HD" width="1280">
</p>

# Lugaru – Modernization Fork
[![Build](https://github.com/d-handy/lugaru/actions/workflows/build.yml/badge.svg)](https://github.com/d-handy/lugaru/actions/workflows/build.yml)

A personal fork of the open source game [Lugaru](https://github.com/osslugaru/lugaru),
used to learn modern C++ by refactoring a real-world codebase step by step.

## About this fork

This repository is a fork of the open source game Lugaru, developed by Wolfire Games in 2005. I mainly forked it to dive deeper into C++ and practice my refactoring skills.

## Goals

As it is mainly a practice project, I do not have a clear vision or deadline. The code is built as C++26 to explore the newest language features. I will certainly implement tests and CI, and a modern OpenGL renderer. After that, I will focus on skills relevant to my own profession (software development in the geosciences), such as processing digital elevation models and large rasters, and making C++ tools usable from Python.

## Status

Early stage: builds and runs like upstream; tooling is being set up.

How the code has changed since the fork, one step per merged pull request:

![Tests, extern declarations, manual memory management and code lines for every merge on master since the fork](https://github.com/d-handy/lugaru/raw/metrics/progress.svg)

## Building

Dependencies are listed in [COMPILING.md](COMPILING.md). On Linux:

```bash
cmake --preset release
cmake --build --preset release
./build/release/lugaru
```

## Contributing

Right now, I welcome helpful contributions and discussions. Please open an issue before opening a pull request, and keep in mind that this fork mainly exists to practice refactoring and explore modern C++.

## License and credits

Code: GPL-2.0-or-later ([COPYING.txt](COPYING.txt)) · Assets: CC-BY-SA ([CONTENT-LICENSE.txt](CONTENT-LICENSE.txt)) · Original: Wolfire Games / [osslugaru](https://github.com/osslugaru/lugaru) · Original README: [Docs/README-upstream.md](Docs/README-upstream.md)
