#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

signed main() {
	ll a; cin>>a;
    bool q=1, pq=1, fmpq=1;
    bool l=1;
    deque<ll> b;
    multiset<ll> c,f;
    for (ll i=0; i<a; i++) {
        ll d,e; cin>>d>>e;
        if (d==1) {
            b.push_back(e);
            c.insert(e);
            f.insert(e);
        } else {
            if (q) {
                if (e!=b.front()) {
                    q=0;
                } else {
                    b.pop_front();
                }
            }
            if (pq) {
                if (e!=*prev(c.end())) {
                    pq=0;
                } else {
                    c.erase(prev(c.end()));
                }
            }
            if (fmpq) {
                if (l) {
                    if (e!=*prev(f.end())) {
                        fmpq=0;
                    } else {
                        f.erase(prev(f.end()));
                    }
                } else {
                    if (e!=*f.begin()) {
                        fmpq=0;
                    } else {
                        f.erase(f.begin());
                    }
                }
                if (l==0) {
                    l=1;
                } else {
                    l=0;
                }
            }
        }
        //cout << q << ' ' << pq << ' ' << fmpq << ' ' << l << endl;
    }
    if (q==1 && pq==0 && fmpq==0) {
        cout << "queue";
    } else if (q==0 && pq==1 && fmpq==0) {
        cout << "priority queue";
    } else if (q==0 && pq==0 && fmpq==1) {
        cout << "fickle minded priority queue";
    } else {
        cout << "unsure";
    }
}