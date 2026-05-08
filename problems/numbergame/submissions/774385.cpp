

#include <bits/stdc++.h>
using namespace std;
typedef long long int ll;
const ll maxn = 1005;

ll N,X,a[maxn],b[maxn],c[maxn];
ll ans = -1;
int main() {
    ios_base::sync_with_stdio(0);cin.tie(0);cout.tie(0);
    cin >> N >> X;
    for(int i=0;i<N;i++) cin >> a[i];
    for(int i=0;i<N;i++) cin >> b[i];
    for(int i=0;i<N;i++) cin >> c[i];

    sort(c,c+N);
    for(int i=0;i<N;i++) for(int j=0;j<N;j++){
        ll cur = a[i]*b[j];
        ll ub = lower_bound(c,c+N,X-cur)-c;
        ll lb = ub-1;

        if(ub<N && (ans==-1 || abs(X-ans)>=abs(X-cur-c[ub]))){
            if(abs(X-ans)==abs(X-cur+c[ub])) ans = max(ans,cur+c[ub]);
            else ans = cur+c[ub];
        }
        if(lb>=0 && (ans==-1 || abs(X-ans)>=abs(X-cur-c[lb]))){
            if(abs(X-ans)==abs(X-cur-c[lb])) ans = max(ans,cur+c[lb]);
            else ans = cur+c[lb];
        }

    }
    cout << ans << '\n';

}
