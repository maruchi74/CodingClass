// -- Ransome Note --

#include <string>
#include <vector>
#include <iostream>

using std::string;
using std::vector;
using std::cout;
using std::endl;


bool canConstruct(string& ransomNote, string& magazine)
{
    vector<int> charCounts(26, 0);

    for (char c : magazine)
        charCounts[c - 'a']++;

    for (char c : ransomNote)
    {
        charCounts[c - 'a']--;
        if (charCounts[c - 'a'] < 0)
            return false;
    }
    return true;  
}


int main() {
    // Example 1:
    string rn1 = "a";
    string mag1 = "b";
    cout << "ransomNote: \"" << rn1 << "\", magazine: \"" << mag1 << "\" -> " 
              << (canConstruct(rn1, mag1) ? "true" : "false") << endl; // Expected: false

    // Custom Example:
    string rn4 = "hello";
    string mag4 = "ollehworld";
    cout << "ransomNote: \"" << rn4 << "\", magazine: \"" << mag4 << "\" -> "
              << (canConstruct(rn4, mag4) ? "true" : "false") << endl; // Expected: true

    string rn5 = "apple";
    string mag5 = "aple";
    cout << "ransomNote: \"" << rn5 << "\", magazine: \"" << mag5 << "\" -> "
              << (canConstruct(rn5, mag5) ? "true" : "false") << endl; // Expected: false (missing an 'p')

    return 0;
}