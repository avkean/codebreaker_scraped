#include <bits/stdc++.h>
using namespace std;
#define ll long long
#define ld long double
const ll MOD=1000000007;

ll n;
vector<ll> ChildrenCnt;
vector<ll> ParentLst;
vector<ll> State;
vector<vector<ll>> AdjLst;

void DFS(ll start, ll Parent){
    ParentLst[start]=Parent;
    for(ll i:AdjLst[start]){
        if(i!=Parent){
            ChildrenCnt[start]++;
            DFS(i,start);
        }
    }
}

int main(){
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);

    cin >> n;
    AdjLst.resize(n+1);
    for(ll i=0;i<n-1;i++){
        ll a,b;
        cin >> a >> b;
        AdjLst[a].push_back(b);
        AdjLst[b].push_back(a);
    }
    ChildrenCnt.assign(n+1,0);
    ParentLst.resize(n+1);
    State.resize(n+1,0);
    ll m;
    cin >> m;
    ll cnt=1;
    DFS(1,-1);
    while(m--){
        ll num;
        cin >> num;

        ll Node=abs(num);
        ll Increment=-1;
        ll Decrement=1;
        if(num>0){
            ll ParentNode=ParentLst[Node];
            if(ParentNode!=-1){
                if(State[ParentNode]==0){
                    Increment++; 
                }
                ChildrenCnt[ParentNode]--;
            }
            Increment+=ChildrenCnt[Node];
            State[Node]=1;
            cnt+=Increment;
            cout << cnt << "\n";
        }
        else{
            ll ParentNode=ParentLst[Node];
            if(ParentNode!=-1){
                if(State[ParentNode]==0){
                    Decrement--; 
                }
                ChildrenCnt[ParentNode]++;
            }
            Decrement-=ChildrenCnt[Node];
            State[Node]=0;
            cnt+=Decrement;
            cout << cnt << "\n";
        }
    }
    

}
