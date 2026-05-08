#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
int main() {
    ios_base::sync_with_stdio(false); 
    cin.tie(NULL);
    ll q;
    cin >> q;
    multiset<ll> a;
    multiset<ll> b;
    while(q--){
        string type1;
        cin >> type1;
        if (type1 == "insert"){
            char c;
            cin >> c;
            ll x;
            cin >> x;
            if (c == 'A'){
                a.insert(x);
            }
            else if (c == 'B'){
                b.insert(x);
            }

        }
        else if (type1 == "erase"){
            char d;
            cin >> d;
            ll y;
            cin >> y;
            if (d == 'A'){
                a.erase(y);
            }
            else if (d == 'B'){
                b.erase(y);
            }

        }
        
        if (a.empty() || b.empty()) {
            cout << "impossible" << '\n';
            continue;
        }
        else {
            ll max1 = *a.begin() * (*b.begin());
            ll max2 = *a.rbegin() * (*b.rbegin());
            ll max3 = *a.rbegin() * (*b.begin());
            ll max4 = *a.begin() * (*b.rbegin());
            cout << max(max4, max(max3, max(max1, max2))) << '\n';
        }
    }
    
}