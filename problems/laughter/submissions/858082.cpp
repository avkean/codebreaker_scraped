#include<bits/stdc++.h>
#define ll long long
#define vll vector<ll>
#define pll pair<ll,ll>
using namespace std;

int main(){
    ios_base::sync_with_stdio(0);
    cin.tie(0); cout.tie(0);
    ll n, m, k;
    cin>>n>>m>>k;
    vector <pll> arr(k);
    for(ll i = 0; i<k; i++){
        cin>>arr[i].first>>arr[i].second;
    }
    ll l = 0, r = max(m,n);
    ll res = 0;
    while(l<=r){
        ll mid = (l+r)/2;
        multiset <ll> s;
        //storing jokers for adding and deleting for each fix x
        map<ll,vector<pll>> sw;
        for(ll i = 0; i<k; i++){
            sw[max(arr[i].first-mid,1ll)].push_back({0,arr[i].second});
            sw[arr[i].first+mid+1].push_back({1,arr[i].second});
        }

        ll minx = INT_MAX, maxx = -1, miny = INT_MAX, maxy = -1;
        s.insert(-mid);
        s.insert(m+mid+1);
        // line sweep x
        for(auto i:sw[1]){
            if(i.first==0){
                s.insert(i.second);
            }
            else{
                auto temp = s.find(i.second);
                if(*next(temp)-*prev(temp)>2*mid+1){
                    miny = min(miny,*prev(temp)+mid+1);
                    maxy = max(maxy,*next(temp)-mid-1);
                }
                s.erase(temp);
            }
        }
        for(auto it = s.begin(); it != s.end(); ++it){
                if(next(it)!=s.end()&&*next(it)-*it>2*mid+1){
                    miny = min(miny,*it+mid+1);
                    maxy = max(maxy, *next(it)-mid-1);
                }
        }
        for(auto&[x,v]:sw){
            if(x==1) continue;
            if(x>n) break;
            sort(v.begin(),v.end());
            for(auto i:v){
                if(i.first==0){
                    s.insert(i.second);
                }
                else{
                    auto temp = s.find(i.second);
                    if(*next(temp)-*prev(temp)>2*mid+1){
                        miny = min(miny,*prev(temp)+mid+1);
                        maxy = max(maxy,*next(temp)-mid-1);
                    }
                    s.erase(temp);
                }
            }
        }
        // linesweep y
        sw.clear();
        s.clear();
        for(ll i = 0; i<k; i++){
            sw[max(arr[i].second-mid,1ll)].push_back({0,arr[i].first});
            sw[arr[i].second+mid+1].push_back({1,arr[i].first});
        }
        s.insert(0-mid);
        s.insert(n+mid+1);
        for(auto i:sw[1]){
            if(i.first==0){
                    s.insert(i.second);
                }
                else{
                auto temp = s.find(i.second);
                if(*next(temp)-*prev(temp)>2*mid+1){
                    minx = min(minx,*prev(temp)+mid+1);
                    maxx = max(maxx, *next(temp)-mid-1);
                }
                s.erase(temp);
            }
        }
        for(auto it = s.begin(); it != s.end(); ++it){
            if(next(it)!=s.end()&&*next(it)-*it>2*mid+1){
                minx = min(minx,*it+mid+1);
                maxx = max(maxx,*next(it)-mid-1);
            }
        }
        for(auto&[y,v]:sw){
            if(y==1) continue;
            if(y>m) break;
            sort(v.begin(),v.end());
            for(auto i:v){
                if(i.first==0){
                    s.insert(i.second);
                }
                else{
                    auto temp = s.find(i.second);
                    if(*next(temp)-*prev(temp)>2*mid+1){
                        minx = min(minx,*prev(temp)+mid+1);
                        maxx = max(maxx, *next(temp)-mid-1);
                    }
                    s.erase(temp);
                }
            }
        }
        if(maxx-minx<=2*mid&&maxy-miny<=2*mid){
            res = mid;
            r = mid - 1;
        }else{
            l = mid + 1;
        }
    }
    cout<<res<<endl ;
    return 0;
}
