# Releasing

How to release version `X.Y.Z` of this fork. Version numbers follow
[Semantic Versioning](https://semver.org/): a version with new features
raises `Y`, a version with fixes only raises `Z`.

Each release has its own issue, `chore: release X.Y.Z`. It gets two pull
requests: the release itself and the start of the next development version.

## Before the release

1. Every issue meant for the version is closed, and no known bug stops the
   game from being played.
2. CI passes on `master`:

   ```
   gh run list --repo d-handy/lugaru --branch master --limit 3
   ```

3. Build the release preset from a fresh build directory and play:

   ```
   rm -rf build/release
   cmake --preset release
   cmake --build --preset release
   ./build/release/lugaru --windowed
   ```

   - The main menu appears, and the options menu opens and closes.
   - The tutorial starts.
   - The first campaign level loads, and a fight works.
   - Esc opens the pause menu, and the game continues from it.
   - Ctrl+G releases and grabs the mouse in the window.
   - `./build/release/lugaru --fullscreen` starts in fullscreen; Alt+Enter
     switches back to the window.
   - The manual checks listed in the pull requests merged since the last
     release.

## Release pull request

On the branch `chore/<issue>-release-X.Y.Z`:

1. [CHANGELOG.md](../CHANGELOG.md): rename `[Unreleased]` to
   `[X.Y.Z] - YYYY-MM-DD` and add an empty `[Unreleased]` above it. Update the
   links at the end:

   ```
   [Unreleased]: https://github.com/d-handy/lugaru/compare/vX.Y.Z...HEAD
   [X.Y.Z]: https://github.com/d-handy/lugaru/compare/vPREVIOUS...vX.Y.Z
   ```

2. [CMakeLists.txt](../CMakeLists.txt): `LUGARU_VERSION_MAJOR`, `_MINOR` and
   `_PATCH` are `X.Y.Z`, and `LUGARU_VERSION_SUFFIX` is `""` (stable), so the
   version shows no git hash.
3. [Dist/OSX/Info.plist](../Dist/OSX/Info.plist): `CFBundleShortVersionString`
   is `X.Y.Z`.
4. Commit as `chore: release X.Y.Z` with `Refs #<issue>`, open the pull
   request, and merge it when CI passes.

## Tag and GitHub release

The tag points to the merged release commit on `master`. An annotated tag
records who tagged the version and when; `git describe` uses it.

```
git switch master
git pull
git tag -a vX.Y.Z -m "Lugaru X.Y.Z"
git push origin vX.Y.Z
gh release create vX.Y.Z --repo d-handy/lugaru --title "Lugaru X.Y.Z" --notes "Changes in this version: https://github.com/d-handy/lugaru/blob/vX.Y.Z/CHANGELOG.md"
gh workflow run metrics.yml --repo d-handy/lugaru
```

The release notes link to the CHANGELOG, so the changes are written down in
one place. The `Metrics` workflow runs on pushes to `master` only; starting
it by hand marks the new tag in the chart of the README.

## Next development version

On the branch `build/<issue>-start-X.Y+1.0-dev`: set the version in
`CMakeLists.txt` and `Info.plist` to the next minor version, and
`LUGARU_VERSION_SUFFIX` to `"-dev"`. Commit as
`build: start version X.Y+1.0-dev` with `Closes #<issue>`.
