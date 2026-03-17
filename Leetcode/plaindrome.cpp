//
// Created by andrew on 25/05/25.
//
#include <iostream>
#include <vector>

void createVector(vector<int>&, const int&);
bool check(const vector<int>&, const int&);
bool isPalindrome(int);

int main() {

    std::cout << isPalindrome(121) << std::endl;

    return 0;
}

void createVector(vector<int>& v, const int& n) {
    int r = -1, prev_r = 0;
    int d = 10;
    while (prev_r != n) {
        r = ((n % d) - prev_r) / (d / 10);
        prev_r = n % d;
        v.push_back(r);
        // std::cout << r << std::endl;
        d *= 10;
    }
}

bool check(const vector<int>& v, const int& n) {

    int q = v.size() / 2;

    int n1 = 0, n2 = 0, d = 1;
    for (int i = 0; i < q; ++i) {
        n1 += v[i] * d;
        d *= 10;
    }

    q += v.size() % 2 == 0 ? 0 : 1;
    for (int i = v.size() - 1; i > q; --i) {
        n2 += v[i] / d;
        d /= 10;
    }

    return (n1 - n2) == 0;
}

bool isPalindrome(int x) {

    vector<int> v;
    createVector(v, x);

    if (v.size() > 1) {
        return check(v, x);
    } else {
        return true;
    }
}