/* Utilities.h: Declares small string and input helpers shared by the whole program (trim, case conversion, promt, split).
Author: Ronnie Tienda
*/

#ifndef UTILITIES_H
#define UTILITIES_H
#include <string>
#include <vector>

namespace utilities {
    std::string trim(const std::string& s);    // removes spaces, tabs, \r, \n, from both ends of a string.

    std::string toUpper(const std::string& s);    // Return a copy of s with ASCII letters converted to uppercase.

    std::string toLower(const std::string& s);    // Return a copy of s with ASCII letters converted to lowercase.

    bool equalsIgnoreCase(const std::string& a, const std::string& b);    // True if a and b mathc when capitalization is ignored.

    std::vector<std::string> splitFields(const std::string& line, char delim = '|');    // split a line on delim, keeping empty fields.

    bool promptLine(const std::string& prompt, std::string& out);    // Returns false if input has reached end of file.
}

#endif
