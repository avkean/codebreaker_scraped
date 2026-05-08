#include <bits/stdc++.h>
using namespace std;
#define ll long long 
const int maxn=5e6;
int fl[maxn+2],fr[maxn+2];
int lst[maxn+2],suf[maxn+2],pref[maxn+2];

ll count_subperm(int n, vector<int> a) {
    a.insert(a.begin(),-1);

    vector<int>one; one.push_back(0);
    // cari setiap idx terjauh berbeda sampai mana
    int pos=1;
    for(int q=1;q<=n;q++){
        if(a[q]==1)one.push_back(q);
        while(pos<=n && lst[a[pos]]==0){
            lst[a[pos]]=pos; pos++;
        }
        fl[q]=pos-1; lst[a[q]]=0;
    }
    pos=n;
    for(int q=n;q>=1;q--){
        while(pos && lst[a[pos]]==0){
            lst[a[pos]]=pos; pos--;
        }
        fr[q]=pos+1; lst[a[q]]=0; 
    }
    ll ans=0;

    // bagi jadi range
    one.push_back(n+1);
    for(int q=1;q<(int)(one.size())-1;q++){
        int posl=one[q-1]+1,posr=one[q+1]-1;
       
        // suffix max dari one[q] ke posl
        suf[one[q]]=1; 
        for(int w=one[q]-1;w>=posl;w--){
            suf[w]=max(suf[w+1],a[w]);
        }
        
        // prefix max dari one[q] ke posr
        pref[one[q]]=1;
        for(int w=one[q]+1;w<=posr;w++){
            pref[w]=max(pref[w-1],a[w]);
        }
        
        ans++;
        for(int w=posl;w<one[q];w++){
            int nxt=w+suf[w]-1;
            if(fl[w]>=nxt && nxt>=one[q]){
                if(suf[w]>pref[nxt])ans++;
            }
        }
        for(int w=one[q]+1;w<=posr;w++){
            int nxt=w-pref[w]+1;
            if(fr[w]<=nxt && nxt<=one[q]){
                if(pref[w]>suf[nxt])ans++;
            }
        }
    }
    return ans;
}
