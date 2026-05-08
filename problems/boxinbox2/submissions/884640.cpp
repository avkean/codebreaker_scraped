#include <bits/stdc++.h>
using namespace std;
#define ll long long

int main(){
    ll x,y,z,v; cin >> x >> y >> z >> v;
    ll most = 0;
    for (ll a = 1; a <= x; a++){ //max 2000 times
        if (v%a == 0){
            for (ll b = 1; b <= y; b++){ //max 2000 times
                if ((v/a)%b == 0){
                    ll c = v/(a*b);
                    if ((x-a+1)*(y-b+1)*(z-c+1) > most){
                        most = (x-a+1)*(y-b+1)*(z-c+1);
                    }
                }
            }
        }
    }
    cout << most;
    return 0;
}