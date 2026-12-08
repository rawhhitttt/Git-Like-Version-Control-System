#pragma once

#include<string>
#include <unordered_set>

#include "VersionNode.hpp"

class MergeEngine
{
private:

    void collectAncestors(
        VersionNode* node,
        std::unordered_set<VersionNode*>& ancestors
    );

public:

    VersionNode* findMergeBase(
        VersionNode* first,
        VersionNode* second
    );

    std::unordered_map<std::string, std::string> simpleMerge(
        VersionNode* current,
        VersionNode* other
    );
};