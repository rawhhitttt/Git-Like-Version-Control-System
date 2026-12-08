#pragma once

#include <string>
#include <vector>

class DiffEngine
{
public:

    std::vector<std::string> generateDiff(
        const std::string& oldContent,
        const std::string& newContent
    );
};