#include <bits/stdc++.h>
using namespace std;
#define int long long

signed main(){
	ios_base::sync_with_stdio(0); cin.tie(0);
    int n; cin >> n;
    int e = 0;
    int o = 0;
    for (int i = 1; i < n+1; i++){
        int num; cin >> num;
        if (num % 2 == 0){
            e+=1;
        }
        else{
            o+=1;
        }
    }
    cout << o << " " << e;
}