# Git-Inspired Version Control System

A C++17 learning project that implements version-control concepts using custom
data structures and algorithms.

## Architecture

- `VersionNode`: commit data and DAG relationships
- `BranchManager`: branch pointers and current-branch tracking
- `HashMap`: separate-chaining hash map
- `Heap`: heap-backed file analytics
- `DiffEngine`: line-based LCS diffing
- `MergeEngine`: merge-base discovery and three-way merging
- `VersionControlSystem`: application-level orchestration

## Build

```powershell
cmake -S . -B build
cmake --build build
ctest --test-dir build --output-on-failure
```

## Roadmap

1. Refactor and establish clean ownership boundaries
2. Complete the production custom hash map
3. Implement commits and commit messages
4. Add branches and HEAD tracking
5. Build the commit DAG
6. Add merge-base discovery
7. Implement three-way merge and conflict resolution
8. Add the LCS diff engine
9. Add logs, rollback, and heap-based analytics
