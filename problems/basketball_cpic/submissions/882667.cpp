#include <iostream>

using namespace std;

int main() {
    // Fast I/O optimization
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    int n;
    if (!(cin >> n)) return 0;

    int count = 0;
    for (int i = 0; i < n; i++) {
        long long s;
        cin >> s;
        
        // A score is possible if and only if it is even
        if (s % 2 == 0) {
            count++;
        }
    }

    cout << count << endl;

    return 0;
}
