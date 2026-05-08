#include <bits/stdc++.h>
using namespace std;
int main() {
    string s;
    cin >> s;
    int n;
	cin >> n;
    set <string> Substring;
    for (int i = 0; i < s.length(); i++) {
        for (int l = 1; l <= n && i + l <= s.length(); l++) {
            Substring.insert(s.substr(i, l));
        }
    }
	auto it = next (Substring.begin(), n - 1);
    cout << *it;
}
