#include "p1.h"

#include <string>
#include <vector>

bool hasValidPrefix(const std::string &str, const std::vector<std::string> &validPrefixes) {
    const size_t prefixCount = validPrefixes.size();
    const size_t strLen = str.size();

    for (size_t i = 0; i < prefixCount; ++i) {
        const std::string &currentPrefix = validPrefixes.at(i);
        const size_t prefixLen = currentPrefix.size();

        if (strLen >= prefixLen && str.compare(0, prefixLen, currentPrefix) == 0) {
            return true;
        }
    }
    return false;
}

std::string findLongestValidCommonPrefix(const std::vector<std::string> &strs,
                                         const std::vector<std::string> &validPrefixes) {
    const size_t prefixSize = validPrefixes.size();
    const size_t strsSize = strs.size();
    std::string longestPrefix;

    for (size_t i = 0; i < prefixSize; ++i) {
        const std::string &currentPrefix = validPrefixes.at(i);
        const size_t currentPrefixLen = currentPrefix.size();

        if (currentPrefixLen <= longestPrefix.size()) {
            continue;
        }

        bool isValid = true;
        for (size_t j = 0; j < strsSize; ++j) {
            const std::string &currentStr = strs.at(j);

            if (currentStr.size() < currentPrefixLen ||
                currentStr.compare(0, currentPrefixLen, currentPrefix) != 0) {
                isValid = false;
                break;
            }
        }

        if (isValid) {
            longestPrefix = currentPrefix;
        }
    }
    return longestPrefix;
}
