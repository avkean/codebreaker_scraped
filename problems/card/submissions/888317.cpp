#include <bits/stdc++.h>
using namespace std;

int main() {
    int m, k;
    string move;
    cin >> m >> k >> move;
    if (!move.empty() && move.back() == '.') move.pop_back();
    deque<int> d;
    for (int i = 0; i < m; i++){
    d.push_back(i);
    }
    for (char c : move) {
        if (c == 'A') {
            d.push_back(d.front());
            d.pop_front();
        } else {
            int second = d[1];
            d.erase(d.begin() + 1);
            d.push_back(second);
        }
    }
    
    cout << d[k-1] << " " << d[k] << " " << d[k+1] << endl;
    return 0;
}