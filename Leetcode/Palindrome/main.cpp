#include <iostream>
#include <map>

int main() {

    std::string s = "LVIII";
    auto roman = std::map<char, int>{{'I', 1}, {'V', 5}, {'X', 10}, {'L', 50}, {'C', 100}, {'D', 500}, {'M', 1000}};
    int total = 0;
    int prev = 0;
    for (int i = s.length() - 1; i >= 0; --i) {
        if (roman[s[i]] < prev) {
            total -= roman[s[i]];
        } else {
            total += roman[s[i]];
        }
        prev = roman[s[i]];
    }

    // for (int i = 0; i < s.length() - 1; ++i) {
    //     if (roman[s[i]] < roman[s[i + 1]]) {
    //         total -= roman[s[i]];
    //     } else {
    //         total += roman[s[i]];
    //     }
    // }
    // total += roman[s[s.length() - 1]];

    std::cout << total << std::endl;
    return 0;
}
