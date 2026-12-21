#include "VectorUtils.h"

std::vector<std::string> VectorUtils::removeDuplicates(const std::vector<std::string>& strVec) 
{
    // Ordered set of references to the values already kept: O(log n) lookup,
    // O(n log n) overall, without copying the strings into the set.
    std::set<std::reference_wrapper<const std::string>, std::less<std::string>> seen;
    std::vector<std::string> result;
    for (const auto& str : strVec) 
    {
        if (seen.insert(std::cref(str)).second)
        {
            result.push_back(str);
        }
    }
    return result;
}

std::vector<std::string> VectorUtils::sortAndRemoveDuplicates(const std::vector<std::string>& strVec) 
{
    std::set<std::string> uniqueStrings(strVec.begin(), strVec.end());
    return std::vector<std::string>(uniqueStrings.begin(), uniqueStrings.end());
}

void VectorUtils::toVec(const char *str, std::vector<std::string> &vec, char separator)
{
    // Clear the vector to ensure it's empty.
    vec.clear();

    // Create a temporary string to hold each value.
    std::string value;

    for (const char* current = str; *current != '\0'; ++current)
    {
        if (*current == separator)
        {
            // We found a separator, so add the current value to the vector.
            vec.push_back(value);
            value.clear(); // Clear the value to start collecting the next one.
        }
        else
        {
            // Append the current character to the value.
            value.push_back(*current);
        }
    }

    // Add the last value after the loop (since there's no trailing separator).
    vec.push_back(value);    
}

// template <typename T>
// std::vector<T> VectorUtils::toVec(const std::string& src, char separator) 
// {
//     std::vector<T> result;
//     std::istringstream iss(src);
//     std::string token;
//     // while (std::getline(iss, token, ',')) 
//     while (std::getline(iss, token, separator)) 
//     {
//         std::istringstream converter(token);
//         T value;
//         converter >> value;
//         result.push_back(value);
//     }
//     return result;
// }
