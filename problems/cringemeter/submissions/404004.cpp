#include <bits/stdc++.h>
using namespace std;
typedef pair<int,int> pii;
#define mp make_pair
int a[200000],b[200000],l[200000],r[200000];
set<pii> S;
int main() {
    int i;
    int t=1,n,c;
    while (t--) {
        scanf("%d %d",&n,&c);
        for (i = 0; i < n; i++) scanf("%d",&a[i]);
        if (c >= 0) {
            sort(a,a+n);
            for (i = 0; i < n; i++) printf("%d%c",a[i],(i == n-1) ? '\n':' ');
            continue;
        }

        sort(a,a+n,greater<int>());
        b[0] = a[0];
        for (i = 0; i < n; i++) l[i] = (i+n-1) % n,r[i] = (i+1) % n;
        for (i = 2; i < n-1; i++) {
            if (a[l[i]]-a[r[i]] <= -c) S.insert(mp(a[i],i));
        }
        for (i = 1; i < n; i++) {
            int u;
            auto it = S.lower_bound(mp(b[i-1]+c,0));
            if (it == S.end()) u = r[0];
            else u = it->second,S.erase(it);
            b[i] = a[u];
            int x = l[u],y = r[u];
            r[x] = y,l[y] = x;
            S.erase(mp(a[x],x)),S.erase(mp(a[y],y));
            if ((x != 0) && (l[x] != 0) && (r[x] != 0) && (a[l[x]]-a[r[x]] <= -c)) S.insert(mp(a[x],x));
            if ((y != 0) && (l[y] != 0) && (r[y] != 0) && (a[l[y]]-a[r[y]] <= -c)) S.insert(mp(a[y],y));
        }
        for (i = 0; i < n; i++) printf("%d%c",b[i],(i == n-1) ? '\n':' ');
    }
    return 0;
}