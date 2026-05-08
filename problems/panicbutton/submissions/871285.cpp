#include <bits/stdc++.h>
using namespace std;
#define ll long long

int main() {
	ios_base::sync_with_stdio(0); cin.tie(0);
    ll a,b; cin>>a>>b;
    ll c[a];
    vector<pair<ll,ll>> d;
    for (ll i=0; i<a; i++) {
        cin>>c[i];
    }
    if (b==0) {
        for (ll i=0; i<a; i++) {
            cout << 1 << ' ';
        }
        return 0;
    }
    for (ll i=0; i<a; i++) {
        ll cn; cin>>cn;
        if ((cn-c[i])%b==0) {
            if (d.empty()) {
                d.push_back({(cn-c[i])/b,1});
            } else if (d.back().first==1 && (cn-c[i])/b==1) {
                d.back().second++;
            } else {
                d.push_back({(cn-c[i])/b,1});
            }
            
        } else {
            if (d.empty()) {
                d.push_back({(cn-c[i])/b+1,1});
            } else if (d.back().first==1 && (cn-c[i])/b+1==1) {
                d.back().second++;
            } else {
                d.push_back({(cn-c[i])/b+1,1});
            }
        }
    }
    for (ll i=0; i<d.size(); i++) {
        if (d[i].first==1) {
            for (ll j=0; j<d[i].second; j++) {
                cout << d[i].second << ' ';
            }
        } else {
            if (i==0) {
                if (d[i+1].first==1) {
                    cout << d[i+1].second+1 << ' ';
                } else {
                    cout << 1 << ' ';
                }
            } else if (i==d.size()-1) {
                if (d[i-1].first==1) {
                    cout << d[i-1].second+1 << ' ';
                } else {
                    cout << 1 << ' ';
                }
            } else {
                if (d[i+1].first==1 && d[i-1].first==1) {
                    cout << d[i+1].second+d[i-1].second+1 << ' ';
                } else if (d[i+1].first==1) {
                    cout << d[i+1].second+1 << ' ';
                } else if (d[i-1].first==1) {
                    cout << d[i-1].second+1 << ' ';
                } else {
                    cout << 1 << ' ';
                }
            }
        }
    }
}