#include <bits/stdc++.h>

using namespace std;

#define int long long
#define pb push_back
#define elif else if
#define haruka ios_base::sync_with_stdio(false);cin.tie(0);cout.tie(0);
#define pqa priority_queue<int, vector<int>,greater<int> >
#define f(i,n) for(int i = 0; i < n;i++)
#define endl "\n"
#define sz(x) ((int)x.size())
#define all(v) (v).begin(),(v).end()
#define pi pair<int,int>
#define mem(v,x) memset(v,(long long)(x), sizeof(v))
#define inf LLONG_MAX/20


void solve(){
	int n,m;cin>>n>>m;
    vector<int> a;
    int t = 0;
    f(i,n){
        int temp;cin>>temp;
        t += temp;
        a.pb(temp);
    }
    sort(all(a));
    vector<pi> v;
    f(i,m){
        int w,vi;cin>>w>>vi;
        auto it = lower_bound(all(a),w);
        if(it != a.end()){
            v.pb({distance(it,a.end()),vi});
        }
    }
    sort(all(v));
    multiset<int> pq;//a priority queue storing the current elements. If our current element is > the lowest but the slot is taken up, pop
    int current = 0;
    int res = 0;
    for(auto item : v){
        if(pq.empty()){
            pq.insert(item.second);
            current += item.second;
        }else{
            if(sz(pq) >= item.first){
                int cur = 0;
                int j = 0;
                for(auto x : pq){
                    //we need to repeatedly see if removing the current one will make it fit in
                    if(sz(pq) - j < item.first){
                        break;
                    }else{
                        if(cur + x > item.second){
                            break;
                        }
                        cur += x;
                        j += 1;
                    }
                }

                if(sz(pq) - j < item.first){
                    f(i,j){
                        current -= *pq.begin();
                        pq.erase(pq.begin());
                    }
                    current += item.second;
                    pq.insert(item.second);

                }
            }else{
                current += item.second;
                pq.insert(item.second);
            }
        }
        res = max(current,res);
    }
    cout << t - res;
}

signed main(){
	haruka;
	solve();
}
