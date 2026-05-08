#include <bits/stdc++.h>
using namespace std;
using ll = long long;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    ll Q;
    cin >> Q;

    list<ll> q; 
    unordered_map<ll, list<ll>::iterator> pos;

    while(Q--) {
        ll cmd;
        cin >> cmd;

        if(cmd == 1) {
            ll x;
            cin >> x;
            q.push_back(x);
            pos[x] = prev(q.end());
        }
        else if(cmd == 2) {
            ll x;
            cin >> x;
            q.erase(pos[x]);
            pos.erase(x);
        }
        else {
            ll front = q.front();
            cout << front << " ";
            q.pop_front();
            pos.erase(front);
        }
    }
}