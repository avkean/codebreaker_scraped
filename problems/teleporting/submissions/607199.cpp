#include <bits/stdc++.h>
using namespace std;
long long q,n,pref[1000005];
int bin(long long n,long long len){
    long long l = 1, r= len,mid;
    while (l < r){
        mid = (l+r)/2;
        if (pref[mid] < n){
            l = mid+1;
        }
        else{
            r = mid;
        }
    }
    return r;
}
int main(){
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    cin >> n >> q;
    long long x;
    pref[0] = 0;
    for (int i = 1; i <= n ;i++){
        cin >> x;
        pref[i] = pref[i-1] + x;
    }
    for (int i = 1; i <= q; i++){
        cin >> x;
        cout << bin(x,n) << '\n';
    }
}