#pragma once

#include <unordered_map>
#include <vector>
#include <string>

#include "VersionNode.hpp"

class CommitManager{
private:
    // Auto-increment commit IDs
    int nextCommitId;

    // commitId -> VersionNode*
    std::vector<VersionNode*> allCommits;

public:

    // Constructor
    CommitManager();

    // Create a new commit
    VersionNode* commit(
        VersionNode* parent,
        const std::string& message,
        const std::unordered_map<std::string, std::string>& snapshot
    );
    // Create a merge commit
    VersionNode* createMergeCommit(
        VersionNode* firstParent,
        VersionNode* secondParent,
        const std::string& message,
        const std::unordered_map<std::string,std::string>& snapshot
    );

    // Find commit by ID
    VersionNode* getCommit(int commitId) const;

    // Print commit history
    void log(VersionNode* startNode) const;

};