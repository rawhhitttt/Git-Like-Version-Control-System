#include "../include/MergeEngine.hpp"

void MergeEngine::collectAncestors(
    VersionNode* node,
    std::unordered_set<VersionNode*>& ancestors
)
{
    if (node == nullptr) return;
    if (ancestors.find(node) != ancestors.end()) return;
    
    ancestors.insert(node);

    const auto& parents = node->getParents();
    for (VersionNode* parent : parents){
        collectAncestors(parent,ancestors);
    }
}

VersionNode* MergeEngine::findMergeBase(
    VersionNode* first,
    VersionNode* second
)
{
    if (first == nullptr || second == nullptr){
        return nullptr;
    }
    std::unordered_set<VersionNode*> ancestors;
    collectAncestors(first,ancestors);

    std::vector<VersionNode*> stack;
    stack.push_back(second);

    while (!stack.empty()){
        VersionNode* current =stack.back();
        stack.pop_back();

        if (ancestors.find(current) != ancestors.end()){
            return current;
        }

        const auto& parents =current->getParents();
        for (VersionNode* parent : parents){
            stack.push_back(parent);
        }
    }
    return nullptr;
}

std::unordered_map<std::string, std::string> MergeEngine::simpleMerge(
    VersionNode* current,
    VersionNode* other
)
{
    std::unordered_map<std::string, std::string> mergedFiles;

    if(current != nullptr){
        mergedFiles = current->getFiles();
    }

    if(other != nullptr){
        const auto& otherFiles = other->getFiles();

        for(const auto& file : otherFiles){
            mergedFiles[file.first] = file.second;
        }
    }

    return mergedFiles;
}