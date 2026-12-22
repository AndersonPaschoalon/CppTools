#ifndef _VECTOR_UTILS_
#define _VECTOR_UTILS_ 1

#include <vector>
#include <string>
#include <iostream>
#include <sstream>
#include <string>
#include <fstream>
#include <set>
#include <functional>

class VectorUtils
{
    public:

        /// @brief Remove duplicate elements, keeping the first occurrence of each
        /// value in its original position: {"b","a","b"} -> {"b","a"}.
        /// Complexity: O(n log n) string comparisons.
        /// @param strVec input vector (not modified).
        /// @return a new vector without duplicates, in the original order.
        static std::vector<std::string> removeDuplicates(const std::vector<std::string>& strVec);

        /// @brief Remove duplicate elements and sort the result in ascending
        /// (lexicographic) order: {"b","a","b"} -> {"a","b"}. Useful when the
        /// vector is a set and a deterministic order is wanted.
        /// Complexity: O(n log n).
        /// @param strVec input vector (not modified).
        /// @return a new sorted vector without duplicates.
        static std::vector<std::string> sortAndRemoveDuplicates(const std::vector<std::string>& strVec);

        /// @brief Convert a std vector to a CSV list.
        /// @param src vector of objects, such as int, double or strings (any type
        /// with operator<< to std::ostream).
        /// @param separator CSV separator, default is comma (,)
        /// @return CSV string.
        template <typename T>
        static std::string toCsv(const std::vector<T>& src, char separator = ',');

        /// @brief Convert a CSV string to an std::vector. 
        /// @param src CSV string list.
        /// @param separator CSV separator, default is comma (,)
        /// @return 
        //template <typename T>
        //static std::vector<T> toVec(const std::string& src, char separator);


        /// @brief Split a separated string into a vector. Fields are not trimmed
        /// and empty fields are kept: "a,,b" -> {"a","","b"}; "" -> {""}.
        /// @param str input string.
        /// @param vec output vector (cleared first).
        /// @param separator field separator, default is comma (,)
        static void toVec(const char* str, std::vector<std::string>& vec, char separator=',');

    private:
};

// Templates must be visible to the code that instantiates them, so the
// definition lives in the header.
template <typename T>
std::string VectorUtils::toCsv(const std::vector<T>& src, char separator) 
{
    std::ostringstream oss;
    for (size_t i = 0; i < src.size(); ++i) 
    {
        if (i > 0) 
        {
            oss << separator;
        }
        oss << src[i];
    }
    return oss.str();
}

#endif // _VECTOR_UTILS_