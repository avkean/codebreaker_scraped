#include<bits/stdc++.h>
using namespace std;

int main(){

    int h, w;
    cin >> h >> w;

    vector<int> prev(w);

    for (int j = 0; j < w; j++) {
        cin >> prev[j];
    }

    for (int i = 1; i < h; i++) {
        vector<int> row(w), curr(w);

        for (int j = 0; j < w; j++) {
            cin >> row[j];
        }
        
        for (int j = 0; j < w; j++) {
            int best = prev[j];
            if (j > 0)
                best = max(best, prev[j - 1]);
            if (j < w - 1)
                best = max(best, prev[j + 1]);
            curr[j] = row[j] + best;
        }

        prev = curr;
    }

    cout << *max_element(prev.begin(), prev.end());

    return 0;
}