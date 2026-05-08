#include <iostream>
#include <vector>
#include <algorithm>

int main() {
    // N can be up to 10^18, so long long is required
    long long n;
    if (!(std::cin >> n)) return 0;

    // Denominations converted entirely to cents
    // 1, 5, 10, 50, 100, 500, 1000, 5000, 10000, 50000, 100000, 500000, 1000000
    std::vector<long long> denoms = {
        1, 5, 10, 50, 100, 500, 1000, 5000, 10000, 
        50000, 100000, 500000, 1000000
    };

    long long count = 0;

    // Iterate from the largest denomination to the smallest
    for (int i = denoms.size() - 1; i >= 0; --i) {
        if (n >= denoms[i]) {
            count += n / denoms[i]; // Add the number of these coins/notes used
            n %= denoms[i];         // Keep the remaining cents
        }
    }

    std::cout << count << std::endl;

    return 0;
}