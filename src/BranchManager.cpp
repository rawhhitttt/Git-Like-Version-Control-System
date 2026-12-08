#include "../include/BranchManager.hpp"
using namespace std;

BranchManager::BranchManager(){
    currentBranch = "main";
    branches["main"] = nullptr;
}

void BranchManager::createBranch(
    const std::string& branchName,
    VersionNode* currentHead
)
{
    if (!branchExists(branchName)) branches[branchName] = currentHead;   
}

bool BranchManager::checkout(
    const std::string& branchName
)
{
    if (!branchExists(branchName)) return false;
    currentBranch = branchName;
    return true;
}

bool BranchManager::branchExists(
    const std::string& branchName
) const
{
    return branches.find(branchName) != branches.end();
}

const std::string& BranchManager::getCurrentBranch() const{
    return currentBranch;
}

VersionNode* BranchManager::getCurrentHead() const{
    auto it = branches.find(currentBranch);

    if (it == branches.end()) return nullptr;
    return it->second;
}

void BranchManager::updateCurrentHead (VersionNode* newHead){
    branches[currentBranch] = newHead;
}

VersionNode* BranchManager::getBranchHead(const std::string& branchName) const
{
    auto it = branches.find(branchName);

    if (it == branches.end()) return nullptr;
    return it->second;
}

vector<string> BranchManager::getAllBranches() const{

    vector<string> result;
    for(const auto& branch : branches){
        result.push_back(branch.first);
    }

    return result;
}

bool BranchManager::deleteBranch(const std::string& branchName)
{
    if(branchName == "main") return false;
    if(branchName == currentBranch) return false;

    auto it = branches.find(branchName);

    if(it == branches.end()) return false;
    branches.erase(it);
    
    return true;
}