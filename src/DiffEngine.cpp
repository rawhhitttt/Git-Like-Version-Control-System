#include "../include/DiffEngine.hpp"

#include <vector>
#include <string>
#include <sstream>
#include <algorithm>

using namespace std;

vector<string> DiffEngine::generateDiff(
    const string& oldContent,
    const string& newContent
)
{
    vector<string> oldLines;
    vector<string> newLines;

    stringstream oldStream(oldContent);
    stringstream newStream(newContent);

    string line;

    while(getline(oldStream, line)) oldLines.push_back(line);
    while(getline(newStream, line)) newLines.push_back(line);
    
    int n = oldLines.size();
    int m = newLines.size();

    vector<vector<int>> dp(n+1,vector<int>(m+1, 0));

    for(int i = 1; i <= n; i++){
        for(int j = 1; j <= m; j++){

            if(oldLines[i-1] == newLines[j-1]){
                dp[i][j] = 1 + dp[i-1][j-1];
            }
            else{
                dp[i][j] =max(dp[i-1][j],dp[i][j-1]);
            }

        }
    }

    vector<string> diff;

    int i = n;
    int j = m;

    while(i > 0 && j > 0){
        if(oldLines[i-1] == newLines[j-1]){
            diff.push_back("  " + oldLines[i-1]);
            i--;
            j--;
        }
        else if(dp[i-1][j] >= dp[i][j-1]){
            diff.push_back("- " + oldLines[i - 1]);
            i--;
        }
        else{
            diff.push_back("+ " + newLines[j-1]);
            j--;
        }
    }

    while(i > 0){
        diff.push_back("- " + oldLines[i-1]);
        i--;
    }

    while(j > 0){
        diff.push_back("+ " + newLines[j-1]);
        j--;
    }

    reverse(diff.begin(),diff.end());

    return diff;
}