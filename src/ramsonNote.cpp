#include "ramsonNote.hpp"
#include <unordered_map>
#include <cctype>

using namespace std;

bool canCreateNote(const string& note, const vector<string>& articles) {
    unordered_map<char, int> magazineFreq;

//frequency table
    for (const auto& article : articles) {
        for (char ch : article) {
            if (isspace(static_cast<unsigned char>(ch))) continue;
            ch = static_cast<char>(tolower(static_cast<unsigned char>(ch)));
            magazineFreq[ch]++;
        }
    }

//subtract frequencies
    for (char ch : note) {
        if (isspace(static_cast<unsigned char>(ch))) continue;
        ch = static_cast<char>(tolower(static_cast<unsigned char>(ch)));
        if (--magazineFreq[ch] < 0) return false;
    }

    return true;
}
