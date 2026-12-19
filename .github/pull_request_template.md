Closes #

## Checklist

- [ ] One logical change; the commit messages follow Conventional Commits
- [ ] `CHANGELOG.md` has an entry under `[Unreleased]`, or the change is not noticeable
- [ ] `cmake --preset ci-gcc && cmake --build --preset ci-gcc` builds without warnings
- [ ] New or changed behaviour is covered by tests in `Tests/`; `ctest --preset debug` passes
