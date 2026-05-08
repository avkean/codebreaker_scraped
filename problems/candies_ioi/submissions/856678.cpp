#include "candies_ioi.h"

#include <bits/stdc++.h>
using namespace std;
#define pb push_back
#define mp make_pair
#define pii pair<ll, ll>
#define fi first
#define se second
#define elif else if
#define show(x) cout<<#x<<" is "<<x<<"\n";
#define show2(x,y) cout<<#x<<" is "<<x<<" "<<#y<<" is "<<y<<"\n";
#define show3(x,y,z) cout<<#x<<" is "<<x<<" "<<#y<<" is "<<y<<" "<<#z<<" is "<<z<<"\n";
#define showarr(x) cout<<#x<<": ";for(auto &i:x)cout<<i<<" ";cout<<"\n";
typedef long long ll;
typedef unsigned long long ull;

const ll infi = 10000000000000016;

inline ll read(){
    ll x=0,f=1;char ch=getchar();
    while(!isdigit(ch))f=(ch=='-')?-1:1,ch=getchar();
    while(isdigit(ch))x=(x<<3)+(x<<1)+(ch^48),ch=getchar();
    return x*f;
}

vector<ll> normalise(const vector<ll>& orivect) {
    vector<pair<ll, ll>> pairedvect(orivect.size());
    for (ll i = 0; i < pairedvect.size(); i++) {
        pairedvect[i] = mp(orivect[i], i);
    }
    sort(pairedvect.begin(), pairedvect.end());
    ll cnt = 0, las = pairedvect[0].fi;
    vector<ll> ansvect(orivect.size());
    for (ll i = 0; i < pairedvect.size(); i++) {
        if (las < pairedvect[i].fi) {
            las = pairedvect[i].fi;
            cnt++;
        }
        ansvect[pairedvect[i].se] = cnt;
    }
    return ansvect;
}

struct node {
    ll s, e, m, val, lazy, minn, maxx, minidx, maxidx;
    node *l, *r;

    node(ll S, ll E){
        s=S,e=E,m=(s+e)/2;
        val=0;lazy=0;minn=0;maxx=0;
        l=nullptr;r=nullptr;
        minidx = maxidx = e;
    }

    void prop(){
        if (s<e) {
            if (l == nullptr) {
                l = new node(s, m);
                r = new node(m+1, e);
            }
        }
        if (lazy != 0) {
            l->lazy += lazy;
            r->lazy += lazy;
            l->val += lazy*(m-s+1);
            r->val += lazy*(e-m);
            l->minn += lazy;
            r->minn += lazy;
            l->maxx += lazy;
            r->maxx += lazy;
            lazy = 0;
        }
    }

    void up(ll left, ll right, ll nv) {
        if (left <= s && e <= right) {
            val += nv*(e-s+1);
            lazy += nv;
            minn += nv;
            maxx += nv;
            return;
        } else if (right < s || e < left) {
            return;
        } else {
            prop();
            l->up(left, right, nv);
            r->up(left, right, nv);
            val = l->val+r->val;
            minidx = r->minidx;
            if (l->minn < r->minn) minidx = l->minidx;
            maxidx = r->maxidx;
            if (l->maxx > r->maxx) maxidx = l->maxidx;
            minn = min(l->minn, r->minn);
            maxx = max(l->maxx, r->maxx);
        }
    }

    ll query(ll left, ll right) {
        if (left <= s && e <= right) {
            return val;
        } else if (right < s || e < left) {
            return 0;
        } else {
            prop();
            return (l->query(left, right) + r->query(left, right));
        }
    }

    // ll getmin(ll left, ll right, ll nv) {
    //     if (left <= s && e <= right) {
    //         prop();
    //         if (r->diff <= nv) return r->getmin(left, right, nv);
    //         if (diff <= nv) return l->getmin(left, right, nv);
    //         return -1;
    //     } else if (right < s || e < left) {
    //         return -1;
    //     } else {
    //         prop();
    //         ll temp = -1;
    //         if (s <= left && right <= m) temp = min(temp, l->getmin(left, right, nv));
    //         if (m+1 <= left && right <= e) temp = min(temp, r->getmin(left, right, nv));
    //         return temp;
    //     }
    // }

    // ll getmax(ll left, ll right, ll nv) {
    //     show3(s, e, diff);
    //     if (left <= s && e <= right) {
    //         show3(maxx, nv, maxidx);
    //         show2(left, right);
    //         if (diff >= nv) return maxidx;
    //         return -1;
    //     } else if (right < s || e < left) {
    //         return -1;
    //     } else {
    //         prop();
    //         ll temp = -1;
    //         temp = max(temp, l->getmax(left, right, nv));
    //         temp = max(temp, r->getmax(left, right, nv));
    //         return temp;
    //     }
    // }

    pii getmaxval(ll left, ll right) {
        if (left <= s && e <= right) {
            return mp(maxx, maxidx);
        } else if (right < s || e < left) {
            return mp(-infi, -1);
        } else {
            prop();
            pii haha = mp(-infi, -1);
            pii temp = mp(-infi, -1);
            temp = l->getmaxval(left, right);
            if (temp.fi > haha.fi) haha = temp;
            temp = mp(-infi, -1);
            temp = r->getmaxval(left, right);
            if (temp.fi > haha.fi) haha = temp;
            return haha;
        }
    }

    pii getminval(ll left, ll right) {
        if (left <= s && e <= right) {
            return mp(minn, minidx);
        } else if (right < s || e < left) {
            return mp(infi, -1);
        } else {
            prop();
            pii haha = mp(infi, -1);
            pii temp = mp(infi, -1);
            temp = l->getminval(left, right);
            if (temp.fi < haha.fi) haha = temp;
            temp = mp(infi, -1);
            temp = r->getminval(left, right);
            if (temp.fi < haha.fi) haha = temp;
            return haha;
        }
    }

    pii binsermax(ll nv) {
        ll lo = s, hi = e, mid;
        // bool notfound = true;
        while (lo < hi) {
            mid = (lo+hi+1)/2;;
            // show(mid);
            // show2(getmaxval(mid, e).fi, getminval(mid, e).fi);
            pii tempx = getmaxval(mid, e), tempy = getminval(mid, e);
            if (tempx.se == -1 || tempy.se == -1) while (true) {}
            ll tempp = getmaxval(mid, e).fi - getminval(mid, e).fi;
            // show(tempp)
            if (tempp >= nv) {
                lo = mid;
                // notfound = false;
            } else {
                hi = mid-1;
            }
        }
        // show(lo);
        ll tempp = getmaxval(lo, e).fi - getminval(lo, e).fi;
        // show2(tempp, nv);
        if (tempp < nv)  return mp(-1, -1);
        pii tempy = getmaxval(lo, e);
        pii tempy2 = getminval(lo, e);
        // show2(tempy.se, tempy2.se);
        return mp(tempy.se, tempy2.se);
    }
};

vector<int> distribute_candies(vector<int> c, vector<int> l,
                                vector<int> r, vector<int> v)
{
    ll n = c.size();
    ll q = l.size();
    vector<vector<pii>> boxslide(n);
    node* days = new node(0, q);
    for (ll i = 0; i < q; i++) {
        boxslide[l[i]].pb(mp(i+1, v[i]));
        if (r[i]+1 < n) boxslide[r[i]+1].pb(mp(i+1, -v[i]));
    }
    vector<int> s(n);
    for (ll i = 0; i < n; i++) {
        for (ll j = 0; j < boxslide[i].size(); j++) {
            days->up(boxslide[i][j].fi, q, boxslide[i][j].se);
        }
        pii temp = days->binsermax(c[i]);
        if (temp.fi == temp.se && temp.fi == -1) {
            pii tempy = days->getminval(0, q);
            // show2(tempy.fi, tempy.se);
            s[i] = (days->query(q, q) - days->query(tempy.se, tempy.se));
        } else if (temp.fi < temp.se) { // hits floor
            s[i] = (days->query(q, q) - days->query(temp.se, temp.se));
        } else {
            s[i] = c[i] + (days->query(q, q) - days->query(temp.fi, temp.fi));
        }
    }
    return s;
}

/*
- Use getline(cin, [string var]); to grab the ENTIRE string because it is safer
- "typedef" to shorten data types, ex long long -> ll
- #define to change commands
- __LINE__ shows the line of code it's currently running
- #v shows the name of the variable itself
- vector<data_type> variable_name(n, x) creates a vector of size n, all containing value x
- stable_partition(l, r, f) means that from iterator l to r, a function f will be executed. {a<ll>, b<ll>}.
* If f's value if true, the value of iterator relocated to a. else go to b. replaces the value of iterator from l to r.
- LLONG_MAX is max of long long

RUNNING INTERACTIVE PROBLEMS:
- Modes:
- In terminal:
|-- "cd [folder_name]" to transverse
|-- g++ [headerfiles] [funct files] [grader file]
|-- ./[exec file created]
- In geany (move ANY unused code in other folder out of the layer (go to the directory below, above, or its siblings)):
|-- Change `g++ -Wall -o "%e" "%f"` to `g++ -Wall -o "%e" "*.cpp"`
- In VS Code (edit tasks.json):
|-- change """-g "${file}",""" to """-g "${fileDirname}\\*.cpp","""

GCC 15.2.0 DEPENDENCY BUG (my case: Geany using gcc of MINGW MSYS2)
- "The procedure entry point clock_gettime64 could not be located in the dynamic link library": known bug in GCC 15.1.0 and 15.2.0
- Solution — Copying DLLs
- Copy dlls from "bin" to "lib\gcc\x86_64-w64-mingw32\15.2.0\":
cd C:\msys64\ucrt64\bin
copy *.dll C:\msys64\ucrt64\lib\gcc\x86_64-w64-mingw32\15.2.0\
- Article: https://medium.com/@chandanarajiv01/solved-c-code-not-compiling-in-vs-code-clock-gettime64-entry-point-not-found-error-gcc-15-2-0-b98ad83f42a2
*/