#include <iostream>
#include <string>
#include <vector>
#include <map>
#include <algorithm>
#include <set>
#include <cmath>
#include <climits>
#define ll long long
using namespace std;

int main(){

    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cout.tie(nullptr);

    ll n, k; cin >> n >> k;
    vector<ll> a(n), ap(n);
    for(int i = 0; i < n; i++){
        cin >> a[i];
        ap[i] = a[i];
        if(i > 0) ap[i] += ap[i-1];
    }

    ll ans = LLONG_MAX;
    int lastl = 0;

    for(int r = 0; r < n; r++){

        int l = lastl;
      
        ll cursum = ap[r] - (l == 0 ? 0 : ap[l-1]);    
        while(r > l){
            if(ap[r] - ap[l] >= k){
                cursum = ap[r] - ap[l++];
            }
            else break;
        }

        lastl = l;
        if(cursum >= k) ans = min(ans, cursum);
        
    }

    cout << ans;

    return 0;

}
  