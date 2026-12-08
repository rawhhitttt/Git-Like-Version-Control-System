#include <iostream>
#include "include/HashMap.hpp"
#include "include/VersionNode.hpp"
#include "include/BranchManager.hpp"
#include "include/CommitManager.hpp"
#include "include/MergeEngine.hpp"
#include "include/DiffEngine.hpp"
#include "include/VersionControlSystem.hpp"

using namespace std;

int main()
{
    VersionControlSystem vcs;

    vcs.createFile("main.cpp", "Hello");
    vcs.commit("Commit 1");

    vcs.createFile("login.cpp", "Login Code");
    vcs.commit("Commit 2");

    vcs.updateFile("main.cpp", "Hello\nWorld");
    vcs.commit("Commit 3");

    cout << "\n=== DIFF 1 -> 2 ===\n";
    vcs.diff(1, 2);

    cout << "\n=== DIFF 2 -> 3 ===\n";
    vcs.diff(2, 3);

    cout << "\n=== DIFF 3 -> 1 ===\n";
    vcs.diff(1, 3);
    return 0;
}