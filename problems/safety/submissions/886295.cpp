#include <bits/stdc++.h>
using namespace std;

#define int long long

signed main() {
    int n; cin >> n;
    priority_queue<int, vector<int>, greater<int>> top;
    priority_queue<int> bottom;
    int offsettop = 0, offsetbottom = 0;
    int h; cin >> h;
    int ans = 0;
    int x; cin >> x;
    top.push(x);
    bottom.push(x);
    for (int i = 1; i < n; i++) {
        int x; cin >> x;
        //first, we shift all the points in the bottom to the left
        offsetbottom -= h;
        offsettop += h;
        //one by one
        if (x>=bottom.top()+offsetbottom and x <= top.top()+offsettop) {
            top.push(x-offsettop);
            bottom.push(x-offsetbottom);
        }
        else if (x > top.top()+offsettop) {
            ans += x-(top.top()+offsettop);
            bottom.push(top.top()+offsettop-offsetbottom);
            top.pop();
            top.push(x-offsettop);
            top.push(x-offsettop);
        }
        else {
            ans += (bottom.top()+offsetbottom)-x;
            top.push(bottom.top()+offsetbottom-offsettop);
            bottom.pop();
            bottom.push(x-offsetbottom);
            bottom.push(x-offsetbottom);
        }
    }
    cout << ans;
}