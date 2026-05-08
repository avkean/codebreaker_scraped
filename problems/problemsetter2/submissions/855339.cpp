#include<bits/stdc++.h>
using namespace std;
#define ll long long
const int nx = 2e5+5;
int c, p, m, s, idx;
ll ans;
vector<pair<int, int> > con;

int main(){
    cin.tie(0)->sync_with_stdio(0);
    cin>>c>>p;
    vector<pair<pair<int, int>, int>  > qn(p);
    for(int i=0;i<c;i++){
        cin>>m>>s;
        con.push_back({m, s});
    }
    sort(con.begin(), con.end());
    for(int i=0;i<p;i++){
        cin>>qn[i].first.first>>qn[i].first.second;
        qn[i].second = i;
    }
    sort(qn.begin(), qn.end());
    multiset<int> avail;
    for(int i=0;i<p;i++){
        
        int q = qn[i].first.first;
        int d = qn[i].first.second;

        while(idx<c && con[idx].first<=q){
            avail.insert(con[idx].second);
            idx++;
        }
        if(!avail.empty()){
            auto it = avail.end();
            --it;
            int a = *it;
            if(a>d){
                ans += (a-d);
                avail.erase(it);
                avail.insert(d);
            }
        }
    }
    cout<<ans;
}