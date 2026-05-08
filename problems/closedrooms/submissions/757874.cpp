#include <bits/stdc++.h>
using namespace std;

#define ll long long

void BFS(vector<vector<char>>& matrix, vector<vector<ll>>& Visited, ll StartX, ll StartY, ll h, ll w, ll k){

    ll ShortestDistance=LLONG_MAX;
    vector<vector<ll>> DistanceMoved(h,vector<ll>(w));
    DistanceMoved[StartY][StartX]=0;
    Visited[StartY][StartX]=1;
    queue<pair<ll,ll>> q;
    q.push({StartX,StartY});
    vector<ll> LeftRight={0,1,0,-1};
    vector<ll> UpDown={1,0,-1,0};

    while(!q.empty())
    {
        ll CurrX=q.front().first;
        ll CurrY=q.front().second;
        ll d=min(min(CurrX,w-1-CurrX),min(CurrY,h-1-CurrY) );
        ShortestDistance = min(ShortestDistance, d);
        q.pop();
        for(ll i=0;i<4;i++){
            ll Horizontal=LeftRight[i];
            ll Vertical=UpDown[i];
            ll NewX=CurrX+Horizontal;
            ll NewY=CurrY+Vertical;
            if(NewX<0 or NewX>=w or NewY<0 or NewY>=h){
                continue;
            }
            if(matrix[NewY][NewX]=='.' and Visited[NewY][NewX]==0){
                if(DistanceMoved[CurrY][CurrX]+1<=k){
                    q.push({NewX,NewY});
                    Visited[NewY][NewX]=1;
                    DistanceMoved[NewY][NewX]=DistanceMoved[CurrY][CurrX]+1;
                }
            }
        }
    }
    
    cout << 1+(ShortestDistance+k-1)/k;

    
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    ll h,w,k;
    cin >> h >> w >> k;
    ll StartX;
    ll StartY;
    vector<vector<char>> matrix(h,vector<char>(w));
    vector<vector<ll>> Visited(h,vector<ll>(w,0));
    for(ll i=0;i<h;i++){
        for(ll j=0;j<w;j++){
            cin >> matrix[i][j];
            if(matrix[i][j]=='S'){
                StartY=i;
                StartX=j;
            }
        }
    }
    BFS(matrix,Visited,StartX,StartY,h,w,k);
    
}