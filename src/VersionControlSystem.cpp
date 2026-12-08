#include <iostream>
#include "../include/VersionControlSystem.hpp"

using namespace std;

VersionControlSystem::VersionControlSystem(){}

void VersionControlSystem::createFile(
    const std::string& fileName,
    const std::string& content
)
{
    workingDirectory[fileName] = content;
}

void VersionControlSystem::updateFile(
    const std::string& fileName,
    const std::string& content
)
{
    auto it = workingDirectory.find(fileName);
    if (it != workingDirectory.end()) it->second = content;
}

void VersionControlSystem::deleteFile(
    const std::string& fileName
)
{
    workingDirectory.erase(fileName);
}

void VersionControlSystem::commit(
    const std::string& message
)
{
    VersionNode* parent = branchManager.getCurrentHead();

    VersionNode* newCommit =
        commitManager.commit(
            parent,
            message,
            workingDirectory
        );

    branchManager.updateCurrentHead(newCommit);
}

void VersionControlSystem::log() const{
    commitManager.log(branchManager.getCurrentHead());
}

void VersionControlSystem::branch (const std::string& branchName)
{
    branchManager.createBranch(
        branchName,
        branchManager.getCurrentHead()
    );
}
bool VersionControlSystem::checkout (const std::string& branchName)
{
    bool done = branchManager.checkout(branchName);
    if (!done) return false;
    
    VersionNode* head =branchManager.getCurrentHead();
    if (head != nullptr) workingDirectory =head->getFiles();

    return true;
}

bool VersionControlSystem::fileExists (const std::string& fileName) const
{
    return workingDirectory.find(fileName) != workingDirectory.end();
}

bool VersionControlSystem::rollback(int commitId)
{
    VersionNode* target = commitManager.getCommit(commitId);
    if (target == nullptr) return false;

    workingDirectory = target->getFiles();
    branchManager.updateCurrentHead(target);
    return true;
}
int VersionControlSystem::getCurrentCommitId() const
{
    VersionNode* head = branchManager.getCurrentHead();

    if(head == nullptr) return -1;
    return head->getCommitId();
}

VersionNode* VersionControlSystem::getCurrentHead() const{
    return branchManager.getCurrentHead();
}

VersionNode* VersionControlSystem::getBranchHead(const std::string& branchName) const
{
    return branchManager.getBranchHead(branchName);
}

void VersionControlSystem::printMergeBase(
    const std::string& firstBranch,
    const std::string& secondBranch
)
{
    VersionNode* firstHead = branchManager.getBranchHead(firstBranch);
    VersionNode* secondHead = branchManager.getBranchHead(secondBranch);

    VersionNode* mergeBase =mergeEngine.findMergeBase(firstHead,secondHead);

    if (mergeBase == nullptr){
        std::cout << "No common ancestor found\n";
        return;
    }
    std::cout
        << "Merge Base Commit ID: "
        << mergeBase->getCommitId()
        << '\n';

    std::cout
        << "Message: "
        << mergeBase->getCommitMessage()
        << '\n';
}

void VersionControlSystem::merge(
    const std::string& branchName
)
{
    VersionNode* currentHead = branchManager.getCurrentHead();

    VersionNode* otherHead = branchManager.getBranchHead(branchName);

    if(otherHead == nullptr){
        std::cout << "Branch not found\n";
        return;
    }

    std::unordered_map<std::string, std::string>
        mergedSnapshot =
            mergeEngine.simpleMerge(
                currentHead,
                otherHead
            );

    VersionNode* mergeCommit =
        commitManager.createMergeCommit(
            currentHead,
            otherHead,
            "Merge branch " + branchName,
            mergedSnapshot
        );

    branchManager.updateCurrentHead(mergeCommit);
    workingDirectory = mergedSnapshot;
}

void VersionControlSystem::diff(
    int firstCommitId,
    int secondCommitId
)
{
    VersionNode* firstCommit = commitManager.getCommit(firstCommitId);
    VersionNode* secondCommit = commitManager.getCommit(secondCommitId);

    if(!firstCommit || !secondCommit){
        cout << "Invalid Commit ID\n";
        return;
    }

    const auto& firstFiles = firstCommit->getFiles();
    const auto& secondFiles = secondCommit->getFiles();

    
    for(const auto& file : firstFiles){
        const string& fileName = file.first;
        auto it = secondFiles.find(fileName);

        if(it == secondFiles.end()){
            cout << "\nDeleted File: " << fileName << '\n';
            continue;
        }

        cout << "\nFile: " << fileName << '\n';
        auto result = diffEngine.generateDiff(file.second,it->second);

        for(const auto& line : result){
            cout << line << '\n';
        }
    }

    for(const auto& file : secondFiles){
        if(firstFiles.find(file.first) == firstFiles.end()){
            cout << "\nAdded File: " << file.first << '\n';
        }
    }
}

void VersionControlSystem::listBranches() const{

    auto branchList = branchManager.getAllBranches();
    string current = branchManager.getCurrentBranch();

    for(const auto& branch : branchList){
        if(branch == current) cout << "* ";
        else cout << "  ";

        cout << branch << '\n';
    }
}
void VersionControlSystem::currentBranch() const{
    cout << "Current Branch: " << branchManager.getCurrentBranch() << '\n';
}

void VersionControlSystem::printCommitGraph() const{
    auto branches = branchManager.getAllBranches();

    cout << "\n===== COMMIT GRAPH =====\n\n";

    for(const auto& branch : branches){
        VersionNode* current = branchManager.getBranchHead(branch);

        cout << branch << " -> ";

        if(current == nullptr){
            cout << "Empty\n\n";
            continue;
        }

        cout << "Commit "
                  << current->getCommitId()
                  << '\n';

        while(current){
            cout << "   |\n";
            cout << "Commit "
                      << current->getCommitId()
                      << '\n';

            const auto& parents = current->getParents();

            if(parents.empty()) break;
            current = parents[0];
        }
        cout << '\n';
    }
}

bool VersionControlSystem::deleteBranch(const std::string& branchName){
    return branchManager.deleteBranch(branchName);
}