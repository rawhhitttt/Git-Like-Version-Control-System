#pragma once

#include <string>
#include <unordered_map>

#include "BranchManager.hpp"
#include "CommitManager.hpp"
#include "MergeEngine.hpp"
#include "DiffEngine.hpp"

class VersionControlSystem{
private:

    // Current state of repository
    // filename -> content
    std::unordered_map<std::string, std::string> workingDirectory;

    // Handles all commit operations
    CommitManager commitManager;

    // Handles all branch operations
    BranchManager branchManager;

    // Handles all merge operations
    MergeEngine mergeEngine;

    // Handles diff operations
    DiffEngine diffEngine;

public:
    VersionControlSystem();

    // File operations
    void createFile(
        const std::string& fileName,
        const std::string& content
    );
    void updateFile(
        const std::string& fileName,
        const std::string& content
    );
    void deleteFile(const std::string& fileName);

    // Commit operations
    void commit(const std::string& message);
    void log() const;

    // Branch operations
    void branch(const std::string& branchName);
    bool checkout(const std::string& branchName);

    // Utility
    bool fileExists(const std::string& fileName) const;
    int getCurrentCommitId() const;

    // Rollback
    bool rollback(int commitId);

    // Merge operations
    VersionNode* getCurrentHead() const;
    VersionNode* getBranchHead(
        const std::string& branchName
    ) const;

    void printMergeBase(
        const std::string& firstBranch,
        const std::string& secondBranch
    );

    void merge(const std::string& branchName);

    // Diff operations
    void diff(
        int firstCommitId,
        int secondCommitId
    );

    void listBranches() const;
    void currentBranch() const;

    // visualization
    void printCommitGraph() const;

    bool deleteBranch(
        const std::string& branchName
    );
};