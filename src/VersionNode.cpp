#include "../include/VersionNode.hpp"

VersionNode::VersionNode(){
    commitId = -1;
    commitMessage = "";
    timestamp = time(nullptr);
}

VersionNode::VersionNode(
    int id,
    const std::string& message,
    const std::unordered_map<std::string, std::string>& snapshot
)
{
    commitId = id;
    commitMessage = message;
    timestamp = time(nullptr);
    files = snapshot;
}


int VersionNode::getCommitId() const{
    return commitId;
}
const std::string& VersionNode::getCommitMessage() const{
    return commitMessage;
}
time_t VersionNode::getTimestamp() const{
    return timestamp;
}
const std::unordered_map<std::string, std::string>& VersionNode::getFiles() const{
    return files;
}
const std::vector<VersionNode*>& VersionNode::getParents() const{
    return parents;
}
const std::vector<VersionNode*>& VersionNode::getChildren() const{
    return children;
}


void VersionNode::addParent(VersionNode* parent){
    parents.push_back(parent);
}
void VersionNode::addChild(VersionNode* child){
    children.push_back(child);
}