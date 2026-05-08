#include <bits/stdc++.h>
using namespace std;
#define ll long long
using i128 = __int128_t;
const ll MOD = 1e9 + 7;

ll n,m;
vector<vector<ll>> Realm;
vector<vector<ll>> Monster;

vector<vector<ll>> Space;
vector<ll> PrefixRealmPower;

vector<ll> Tree; 

vector<ll> Gap={-1};

void Build(ll index, ll start, ll end){
    if(start==end){
        Tree[index]= PrefixRealmPower[start]-Gap[start];
    }
    else{
        ll mid=start+(end-start)/2;
        Build(index+1,start,mid);
        Build(index+2*(mid-start+1),mid+1,end);
        Tree[index]=min(Tree[index+1],Tree[index+2*(mid-start+1)]);
    }
}

ll Query(ll index, ll start, ll end, ll L, ll R){
    if(start>R or end<L) return LLONG_MAX;
    if(L<=start and end<=R){
        return Tree[index];
    }
    ll mid=start+(end-start)/2;
    ll Left=Query(index+1,start,mid,L,R);
    ll Right=Query(index+2*(mid-start+1),mid+1,end,L,R);
    return min(Left,Right);
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    cin >> n >> m;
    Realm.resize(n,vector<ll>(3));
    Monster.resize(m,vector<ll>(3));
    PrefixRealmPower.assign(n+1,0);

    for(ll i=0;i<n;i++) cin >> Realm[i][0];
    for(ll i=0;i<n;i++){cin >> Realm[i][1]; Realm[i][2]=0;}
    for(ll i=0;i<m;i++) cin >> Monster[i][0];
    for(ll i=0;i<m;i++){cin >> Monster[i][1]; Monster[i][2]=1;}

    

    for(auto i:Realm) Space.push_back(i);
    sort(Realm.begin(),Realm.end());
    for(ll i=0;i<n;i++){
        PrefixRealmPower[i+1]=PrefixRealmPower[i]+Realm[i][1];
    }
    for(auto i:Monster) Space.push_back(i);
    
    sort(Space.begin(),Space.end());
    ll CurrMax=0;
    ll Pos=0;
    for(auto i:Space){
        if(i[2]==0){
            if(Pos==0){Pos=1;continue;}
            Gap.push_back(CurrMax);
            CurrMax=0;
            Pos++;
        }
        else{
            if(Pos==0) continue;
            CurrMax=max(CurrMax,i[1]);
        }
    }
    Tree.resize(2*Pos+5);
    Build(1,1,n-1);
    ll ans=0;

    for(ll i=1;i<n;i++){
        
        
        ll MinimumThreshold=Query(1,1,n-1,i,n-1);
        if(PrefixRealmPower[i-1]<=MinimumThreshold){
            ans+=n-i;
        }
        else{
            ll L=i;
            ll R=n-1;
            ll k=n-1;
            while(L<=R){
                ll mid=L+(R-L)/2;
                ll Left=Query(1,1,n-1,i,mid);
                if(PrefixRealmPower[i-1]<=Left){
                    L=mid+1;
                }
                else{
                    R=mid-1;
                    k=mid;
                }

            }
            ans+=k-i;
        }
    }
    cout << ans << "\n";
}
