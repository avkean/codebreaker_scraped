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

    int n; cin >> n;
    vector<ll> h(n), hp(n), s(n), sp(n);

    for(int i = 0; i < n; i++){
        cin >> h[i]; 
        hp[i] = h[i];
        if(i > 0) hp[i] +=hp[i-1];
    }

    for(int i = 0; i < n; i++){
        cin >> s[i]; 
        sp[i] = s[i];
        if(i > 0) sp[i] += sp[i-1];
    }

    ll ans = LLONG_MIN, cur = 0;

    for(int i = 0; i < n; i++){
        if(i == 1) cur = (h[i] - h[i-1])*s[i-1];
        else if(i > 0) cur += (h[i] - h[i-1]) * sp[i-1];
        ans = max(ans, cur);
        //cout << cur << " ";
    }

    cout << ans << " ";

    return 0;

}
  