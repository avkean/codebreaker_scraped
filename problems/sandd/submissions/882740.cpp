#include "sandd.h"
#include <algorithm>

// Function provided by grader: long long supply(int p);
// Function provided by grader: long long demand(int p);

int getPrice(int P) {
    long long low = 0;
    long long high = P;
    int ans = 0;

    while (low <= high) {
        int mid = low + (high - low) / 2;
        
        long long s = supply(mid);
        long long d = demand(mid);

        if (s <= d) {
            // Supply is less than or equal to demand, 
            // the equilibrium might be at this price or higher.
            ans = mid;
            low = (long long)mid + 1;
        } else {
            // Supply is greater than demand, price is too high.
            high = (long long)mid - 1;
        }
    }

    return ans;
}
