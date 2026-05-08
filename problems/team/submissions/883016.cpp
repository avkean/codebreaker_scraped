#include <bits/stdc++.h>
#define int long long
#define debug(x) cout << #x << " is " << x << endl;
#define fi first 
#define se second
using namespace std;
main(){
    int N;
    cin >> N;
    int XX[N+5], YY[N+5], ZZ[N+5];
    pair<int, int> X[N+5], Y[N+5], Z[N+5];
    for(int i=0;i<N;i++){
        cin >> X[i].fi >> Y[i].fi >> Z[i].fi;
        X[i].se = Y[i].se = Z[i].se = i;
        XX[i] = X[i].fi;
        YY[i] = Y[i].fi;
        ZZ[i] = Z[i].fi;
    }
    sort(X, X+N, greater<pair<int, int>>());
    sort(Y, Y+N, greater<pair<int, int>>());
    sort(Z, Z+N, greater<pair<int, int>>());
    bool ok[N];
    memset(ok, 1, sizeof(ok));
    int a = 0;
    int b = 0;
    int c = 0;
    while(true){
        if(max({a, b, c}) >= N){
            cout << "-1\n";
            return 0;
        }
        if(!ok[X[a].se]){
            a++;
            continue;
        }
        if(!ok[Y[b].se]){
            b++;
            continue;
        }
        if(!ok[Z[c].se]){
            c++;
            continue;
        }
        int x = X[a].se;
        int y = Y[b].se;
        int z = Z[c].se;
        if(YY[x] == Y[b].fi || ZZ[x] == Z[c].fi){
            ok[x] = 0;
            a++;
            continue;
        }
        if(XX[y] == X[a].fi || ZZ[y] == Z[c].fi){
            ok[y] = 0;
            b++;
            continue;
        }
        if(XX[z] == X[a].fi || YY[z] == Y[b].fi){
            ok[z] = 0;
            c++;
            continue;
        }
        cout << X[a].fi + Y[b].fi + Z[c].fi << '\n';
        return 0;
    }
}