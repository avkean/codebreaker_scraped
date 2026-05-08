#include <iostream>
#include <vector>
#include <unordered_set>

int main() {
    int n;
    std::cin >> n;

    std::vector<int> r(n);
    for (int i = 0; i < n; ++i) {
        std::cin >> r[i];
    }

    std::unordered_set<int> seen;
    int i = n - 1;
    while (i >= 0 && seen.find(r[i]) == seen.end()) {
        seen.insert(r[i]);
        --i;
    }

    std::cout << (i + 1) << '\n'; // Number of elements to remove from the front
    return 0;
}
