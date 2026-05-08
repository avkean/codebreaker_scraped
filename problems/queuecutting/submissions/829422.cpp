#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
#define l(a, b, i) for (ll i = a; i < b; i++)
#define rl(a, b, i) for (ll i = a; i >= b; i--)
#define vpair vector<pair<ll, ll>>
#define inf LLONG_MAX
#define ninf LLONG_MIN

int main() {
    ios_base::sync_with_stdio(0); cin.tie(0); cout.tie(0);
    ll Q, T, ID, X, Y, Z; cin >> Q;
    map<ll, ll> mp;
    deque<ll> dq;
    
    ll cur = -1;
    l(1, Q + 1, i) {
        cin >> T;

        if (T == 1) {
            cin >> X;
            dq.push_back(X);
        }

        else if (T == 2) {
            cin >> Y >> Z;
            mp[Z] = Y; // sau khi serve thằng Y thì đến lượt thằng Z
        }

        else if (T == 3) {
            if (cur == -1) { 
                cout << dq.front() << "\n";
                cur = dq.front();
                dq.pop_front();
            }

            else if (mp.count(cur) == 1) { // nếu sau thằng vừa được serve thì có thằng chen hàng (mình sẽ serve nó tiếp theo)
                cout << mp[cur] << "\n";
                ll temp = cur;
                cur = mp[cur];
                mp.erase(temp);
            }

            else {
                cout << dq.front() << "\n";
                cur = dq.front();
                dq.pop_front();
            }
        }
    }
}