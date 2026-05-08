#include <bits/stdc++.h>
using namespace std;
typedef long long int ll;
const ll maxn = 1e5+5;
ll N;
pair<ll,ll> ab[maxn];
ll clr[maxn];
vector<ll> magik;

int main(){
    cin >> N;
    for(int i=0;i<N;i++) cin >> ab[i].first >> ab[i].second;
    
    sort(ab,ab+N,[](pair<ll,ll> a,pair<ll,ll> b){
        return a.second < b.second;
    });
    for(int i=0;i<N;i++){
        //j<i and a[j]<=a[i]
        /*memset(used,0,sizeof(used));
        for(int j=0;j<i;j++){
            if(ab[i].first<ab[j].first){
                used[clr[j]] = true;
            }
        }
        ll cur = 1;
        while(used[cur]){
            cur++;
        }*/
        if(magik.empty() || magik.back()<-ab[i].first){
            magik.push_back(-ab[i].first);
        }
        else{
            ll pos = lower_bound(magik.begin(),magik.end(),-ab[i].first)-magik.begin();
            magik[pos] = -ab[i].first;
        }
        clr[i] = magik.size();
    }
    cout << *max_element(clr,clr+N) << '\n';
}