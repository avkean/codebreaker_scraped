#include<bits/stdc++.h>
#define int int64_t
using namespace std;
signed main(){
    int n,k;
    vector<int> n1;
    vector<int> pre;
    cin>>n>>k;
    n1.resize(n);
    pre.resize(n+1);
    int ans = 0;
    for (int i = 0;i<n;i++) {cin>>n1[i];n1[i]-=i;}
    pre[0]  =0;
    for (int i=1;i<=n;i++) pre[i] = pre[i-1]+n1[i-1];
    int ans1 = 0;
    int c=  0;
    int r = 0;
    int s = 1;
    deque<pair<int,int> > c1;
    c1.push_back(make_pair(n1[0],0));
    for (int i = 0;i<n;i++){
    
        if (i!=0){
            s--;
            if (c1.front().second==i-1) {
                int x = c1.front().first;
                c1.pop_front();
                if (s!=0){
                    c-=s*(x-c1.front().first);
                }

            }
            else{
                c-=c1.front().first-n1[i-1];
            }
        }

        if (c<=k) ans = max(ans,r-i);
        while (c<=k){
            r++;
            if (r>n-1)  break;
            if (n1[r]>c1.front().first){
                c = c+s*(n1[r]-c1.front().first);
            }
            else{
                c = c+c1.front().first-n1[r];
            }
            while (!c1.empty() and c1.back().first<n1[r]) c1.pop_back();
            c1.push_back(make_pair(n1[r],r));
            s++;
    
            if (c<=k) ans = max(ans,r-i);
        }

        if (r>n-1) break;

    }
    cout<<ans;
    return 0;

}
