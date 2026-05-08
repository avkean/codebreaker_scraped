#include <bits/stdc++.h>
using namespace std;

int main() {
	int n; cin >> n;
    string s;
    for(int i = 0; i < n; i++) cin >> s;

    int score = 0, streak = 0, longest = 0;
    for(int i = 0; i < n; i++) {
        if(s[i] == 'o') {
            score += 10;
            ++streak;
        }
        if(s[i] == 'x') {
            longest = max(longest, streak);
            streak = 0;
        }
    }
    longest = max(longest, streak);
    score += longest * 5;
    cout << score;
}