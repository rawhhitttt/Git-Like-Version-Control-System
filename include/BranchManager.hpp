#pragma once

#include <string>
#include <vector>
#include <unordered_map>

#include "VersionNode.hpp"

class BranchManager{
private:

    // branch name -> latest commit on that branch
    std::unordered_map<std::string, VersionNode*> branches;

    // active branch
    std::string currentBranch;

public:

    // Constructor
    BranchManager();

    // Create a new branch
    void createBranch(
        const std::string& branchName,
        VersionNode* currentHead
    );

    // Switch active branch
    bool checkout(
        const std::string& branchName
    );

    // Check if branch exists
    bool branchExists(
        const std::string& branchName
    ) const;

    // Get current branch name
    const std::string& getCurrentBranch() const;

    // Get HEAD of current branch
    VersionNode* getCurrentHead() const;

    // Update current branch HEAD after commit
    void updateCurrentHead(
        VersionNode* newHead
    );

    // Get HEAD of a specific branch
    VersionNode* getBranchHead(
        const std::string& branchName
    ) const;

    std::vector<std::string> getAllBranches() const;

    bool deleteBranch(const std::string& branchName);
};