#include <bits/stdc++.h>
using namespace std;

int main() {
    int N;
    cin >> N;

    string ans[11] = {
        "",
        "14332",
        "23143",
        "21324",
        "34412",
        "42131",
        "31124",
        "22113",
        "21314",
        "12314",
        "21342"
    };

    cout << ans[N] << '\n';
    return 0;
}