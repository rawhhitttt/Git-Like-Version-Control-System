#pragma once

#include <string>
#include <vector>
#include <ctime>
#include <unordered_map>

class VersionNode{
private:
    int commitId; // Unique commit identifier
    std::string commitMessage; // Commit message
    time_t timestamp; // Time when commit was created

    // Repository snapshot at this commit
    // filename -> file content
    std::unordered_map<std::string, std::string> files;

    // DAG connections
    std::vector<VersionNode*> parents;
    std::vector<VersionNode*> children;

public:
    // Constructors
    VersionNode();
    VersionNode(
        int id,
        const std::string& message,
        const std::unordered_map<std::string, std::string>& snapshot
    );

    // Getters
    int getCommitId() const;
    const std::string& getCommitMessage() const;
    time_t getTimestamp() const;
    const std::unordered_map<std::string, std::string>& getFiles() const;
    const std::vector<VersionNode*>& getParents() const;
    const std::vector<VersionNode*>& getChildren() const;

    // DAG Operations
    void addParent(VersionNode* parent);
    void addChild(VersionNode* child);
};