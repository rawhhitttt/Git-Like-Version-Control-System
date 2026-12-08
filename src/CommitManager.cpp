#include "../include/CommitManager.hpp"

#include <iostream>

CommitManager::CommitManager()
{
    nextCommitId = 1;
}
VersionNode* CommitManager::commit(
    VersionNode* parent,
    const std::string& message,
    const std::unordered_map<std::string,std::string>& snapshot
)
{
    VersionNode* newCommit =
        new VersionNode(
            nextCommitId,
            message,
            snapshot
        );

    if(parent != nullptr)
    {
        newCommit->addParent(parent);
        parent->addChild(newCommit);
    }

    allCommits.push_back(newCommit);

    nextCommitId++;

    return newCommit;
}
VersionNode* CommitManager::createMergeCommit(
    VersionNode* firstParent,
    VersionNode* secondParent,
    const std::string& message,
    const std::unordered_map<std::string,std::string>& snapshot
)
{
    VersionNode* mergeCommit = new VersionNode(
                                nextCommitId,
                                message,
                                snapshot
                            );

    if(firstParent != nullptr){
        mergeCommit->addParent(firstParent);
        firstParent->addChild(mergeCommit);
    }

    if(secondParent != nullptr){
        mergeCommit->addParent(secondParent);
        secondParent->addChild(mergeCommit);
    }

    allCommits.push_back(mergeCommit);
    nextCommitId++;

    return mergeCommit;
}



VersionNode* CommitManager::getCommit(int commitId) const{
    if(commitId <= 0 || commitId > allCommits.size()) return nullptr;
    return allCommits[commitId - 1];
}

void CommitManager::log(VersionNode* startNode) const{
    VersionNode* current = startNode;
    while (current != nullptr){
        std::cout << "Commit " << current->getCommitId() << '\n';
        std::cout << "Message: " << current->getCommitMessage() << '\n';
        std::cout << "--------------------------" << '\n';

        const auto& parents = current->getParents();
        if (parents.empty()) break;
        current = parents[0];
    }
}

