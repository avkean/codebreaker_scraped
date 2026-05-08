#include <iostream>
#include <climits>
#include <vector>
#include <algorithm>
#include <unordered_set>
#include <queue>
#include <set>
using namespace std;
using i64 = long long;

void solve(){
    int q, k;
    cin >> q >> k;
    vector<int> pl, pr;
    for (int i = 2; i <= k; i++){
        bool no = false;
        for (int j : pl){
            if (i % j == 0){
                no = true;
                break;
            }
        }
        if (!no){
            for (int j : pr){
                if (i % j == 0){
                    no = true;
                    break;
                }
            }
            if (!no){
                pl.push_back(i);
                swap(pl, pr);
            }
        }
    }
    vector<i64> nl, nr;
    for (i64 i : pl){
        vector<i64> nx = nl;
        for (i64 j = i;; j *= i){
            nx.push_back(j);
            for (i64 k : nl){
                if (double(j) * double(k) <= 2e18){
                    nx.push_back(j * k);
                }
            }
            if (double(j) * double(i) > 1e18){
                break;
            }
        }
        nl = nx;
    }
    for (i64 i : pr){
        vector<i64> nx = nr;
        for (i64 j = i;; j *= i){
            nx.push_back(j);
            for (i64 k : nr){
                if (double(j) * double(k) <= 2e18){
                    nx.push_back(j * k);
                }
            }
            if (double(j) * double(i) > 1e18){
                break;
            }
        }
        nr = nx;
    }
    nl.push_back(1);
    nr.push_back(1);
    sort(nl.begin(), nl.end());
    sort(nr.begin(), nr.end());
    for (i64 l, r; q--;){
        cin >> l >> r;
        i64 res = 0;
        for (i64 i : nl){
            res += upper_bound(nr.begin(), nr.end(), r / i) - lower_bound(nr.begin(), nr.end(), (l - 1) / i + 1);
        }
        cout << res << '\n';
    }
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    
    int tt;
    tt = 1;
    //cin >> tt;
    while (tt--){
        solve();
    }
}
