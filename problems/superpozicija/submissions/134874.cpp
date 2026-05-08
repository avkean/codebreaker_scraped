#include <bits/stdc++.h>
using namespace std;
typedef pair<int,int> ii;
int t;
int n;
string s;
int a[100005], b[100005];
int c[200005];
int X[200005];
int id[200005];
int ans[100005];
priority_queue<ii, vector<ii>, greater<ii> >pq;
bool check(){
    int ct = 0;
    for (int i = 0; i < 2*n; i++){

        ct += c[i];
        if (ct < 0) return 0;
    }
    if (ct != 0) return 0;
    return 1;
}
int main(){
    scanf("%d",&t);
    while (t--){

        scanf("%d",&n);
        cin >> s;
        for (int i = 0; i < 2*n; i++){
            X[i] = (s[i]=='(')?1:-1;
        }
        for (int i = 0; i < 2*n; i++) {
            c[i] = 0;
            id[i] = -1;
        }
        while (pq.size()) pq.pop();
        for (int i = 0; i < n; i++) {
            scanf("%d%d",&a[i],&b[i]);
            a[i]--;
            b[i]--;
            if (X[a[i]] == X[b[i]]){
                if (X[a[i]] == 1){
                    ans[i] = 0;
                    c[a[i]] = 1;
                }
                else{
                    ans[i] = 1;
                    c[b[i]] = -1;
                }
            }
            else{
                id[a[i]] = i;
                if (X[a[i]] == -1){
                    ans[i] = 0;
                    c[a[i]] = -1;
                }
                else{
                    ans[i] = 1;
                    c[b[i]] = -1;
                }
            }
        }
        if (n % 2 == 1){
            printf("-1\n");
            continue;
        }

        int sm = 0;
        for (int i = 0; i < 2*n; i++){
            sm += c[i];
            if (id[i] != -1){
                //printf("adding %d %d\n",a[id[i]], b[id[i]]);
                pq.push({b[id[i]], id[i]});
            }
            if (sm < 0){
                int NX, ID;
                if (pq.empty()) break;
                tie(NX, ID) = pq.top(); pq.pop();
                //printf("change %d %d\n",a[ID], b[ID]);
                c[a[ID]]++;
                c[b[ID]]++;
                ans[ID] ^= 1;
                if (a[ID] <= i) sm++;
                if (b[ID] <= i) sm++;
            }
        }
        if (sm == 0){
            for (int i = 0; i < n; i++) printf("%d ",ans[i]);
            printf("\n");
        }
        else printf("-1\n");
    }
}
