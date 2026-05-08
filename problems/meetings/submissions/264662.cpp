#include <bits/stdc++.h>
using namespace std;

#define int long long
#define ll long long
#define ii pair<int,int>
#define iii tuple<int,int,int>
#define fi first
#define se second
#define endl '\n'
#define debug(x) cout << #x << ": " << x << endl

#define pub push_back
#define pob pop_back
#define puf push_front
#define pof pop_front
#define lb lower_bound
#define ub upper_bound

#define rep(x,start,end) for(int x=(start)-((start)>(end));x!=(end)-((start)>(end));((start)<(end)?x++:x--))
#define all(x) (x).begin(),(x).end()
#define sz(x) (int)(x).size()

mt19937 rng(chrono::system_clock::now().time_since_epoch().count());

int n,q;
int arr[750005];
int pos[750005];
ii r[750005];

struct LINE{
    int m,c;
    
    LINE(int _m,int x,int val){
        m=_m;
        c=val-m*x;
    }
    
    int eval(int x){
        return m*x+c;
    }
};

int POI(LINE a,LINE b){ //a usually has larger gradient than b
    if (a.m==b.m){
        if (a.c<b.c) return 1e18;
        else return -1e18;
    }
    else{
        //a.m*x+a.c=b.m*x+b.c
        //x=(b.c-a.c)/(a.m-b.m)
        return (b.c-a.c)/(a.m-b.m)+1; //this is the point where we should delete
    }
}

vector<long long> minimum_costs(vector<signed> H, vector<signed> L, vector<signed> R) {
    n=sz(H),q=sz(L);
    rep(x,0,n) arr[x+1]=H[x];
    arr[0]=1e18;
    
    vector<int> idx;
    rep(x,0,n+1) idx.pub(x);
    sort(all(idx),[](int i,int j){
        return arr[i]<arr[j];
    });
    rep(x,0,n+1) pos[idx[x]]=x;
    
    rep(x,0,q) r[x]={L[x]+1,R[x]+1};
    
    vector<int> ans(q,1e18);
    
    rep(_,0,2){
        // rep(x,1,n+1) cout<<arr[x]<<" "; cout<<endl;
        // rep(x,1,n+1) cout<<pos[x]<<" "; cout<<endl;
        // rep(x,0,q) cout<<r[x].fi<<" "<<r[x].se<<endl;
        // cout<<endl;
        
        idx.clear();
        rep(x,0,q) idx.pub(x);
        sort(all(idx),[](int i,int j){
            return r[i].se>r[j].se;
        });
        
        vector<ii> stk={{0,0}}; //position, cost to start from right
        vector<LINE> lines={{(int)1e18,0,0}}; //line of optimal cost
        
        set<int> good={0};
        set<ii> change;
        
        rep(x,1,n+1){
            int best=1e18;
            while (pos[stk.back().fi]<pos[x]){
                best=min(best,lines.back().eval(x-1)+arr[x]);
                
                if (good.count(sz(stk)-1)){
                    good.erase(sz(stk)-1);
                    if (!good.empty()) change.erase({POI(lines[*(--good.end())],lines[sz(stk)-1]),*(--good.end())});
                }
                
                stk.pob();
                lines.pob();
            }
            
            stk.pub({x,stk.back().se+(x-stk.back().fi)*arr[x]});
            best=min(best,stk.back().se);
            lines.pub({arr[x],x,best});
            
            if (!good.empty()) change.insert({POI(lines[*(--good.end())],lines[sz(stk)-1]),*(--good.end())});
            good.insert(sz(stk)-1);
            
            // if (x==2) return {};
            
            while (!change.empty() && (*change.begin()).fi<=x){
                int u=(*change.begin()).se;
                auto it=good.find(u);
                
                if (it!=good.begin()){
                    auto it2=prev(it);
                    change.erase({POI(lines[*it2],lines[*it]),*it2});
                }
                if (it!=--good.end()){
                    auto it2=next(it);
                    change.erase({POI(lines[*it],lines[*it2]),*it});
                }
                if (it!=good.begin() && it!=--good.end()){
                    auto it2=prev(it);
                    auto it3=next(it);
                    change.insert({POI(lines[*it2],lines[*it3]),*it2});
                }
                
                good.erase(it);
            }
            
            while (!idx.empty() && r[idx.back()].se==x){
                int u=idx.back(); idx.pob();
                auto it=lb(all(stk),ii(r[u].fi,-1));
                
                ans[u]=min(ans[u],arr[(*it).fi]*(r[u].se-r[u].fi+1));
                
                int delta=((*it).fi-r[u].fi+1)*arr[(*it).fi]-(*it).se;
                //rep(y,it-stk.begin()+1,sz(stk)) ans[u]=min(ans[u],lines[y].eval(x)+delta);
                auto pos=good.ub(it-stk.begin());
                if (pos!=good.end()) ans[u]=min(ans[u],lines[*pos].eval(x)+delta);
            }
        }
        
        reverse(arr+1,arr+n+1);
        reverse(pos+1,pos+n+1);
        rep(x,0,q) r[x]=ii(n-r[x].se+1,n-r[x].fi+1);
    }
    
    return ans;
}
