#include <bits/stdc++.h>
using namespace std;
typedef long long int ll;
struct MedianHeap{
    priority_queue<ll> _left;
    priority_queue<ll,vector<ll>,greater<ll>> _right;
    ll lftsum = 0,rgtsum = 0;
    void balance(){
        if(_left.size()<_right.size()){
            lftsum += _right.top();
            _left.push(_right.top());
            rgtsum -= _right.top();
            _right.pop();
        }
        if(_left.top() > _right.top()){
            lftsum += _right.top();
            _left.push(_right.top());
            rgtsum += _left.top();
            _right.push(_left.top());
            lftsum -= _left.top();
            _left.pop();
            rgtsum -= _right.top();
            _right.pop();
        }
    }
    void push(ll x){
        rgtsum += x;
        _right.push(x);
        balance();
    }
    void reset(){
        lftsum = rgtsum = 0;
        while(!_left.empty()) _left.pop();
        while(!_right.empty()) _right.pop();
    }
    ll get(){
        ll med = _left.top();
        return med*_left.size()-lftsum+rgtsum-med*_right.size();
    }
};

const ll maxn = 1e5+5;

ll K,N;
vector<pair<ll,ll>> arr;

MedianHeap wudder;
ll pre[maxn],suff[maxn];

int main() {
    ios_base::sync_with_stdio(0);cin.tie(0);cout.tie(0);
    cin >> K >> N;

    ll ans = 0;
    for(int i=0;i<N;i++){
        char p,q;ll s,t;
        cin >> p >> s >> q >> t;
        if(p==q){
            ans += abs(s-t);
        }
        else{
            arr.push_back({min(s,t),max(s,t)});
            ans++;
        }
    }
    sort(arr.begin(),arr.end(),[](pair<ll,ll> a,pair<ll,ll> b){
        return a.first+a.second < b.first+b.second;
    });

    wudder.reset();
    for(int i=0;i<arr.size();i++){
        wudder.push(arr[i].first);
        wudder.push(arr[i].second);
        pre[i] = wudder.get();
    }
    wudder.reset();
    for(int i=arr.size()-1;i>=0;i--){
        wudder.push(arr[i].first);
        wudder.push(arr[i].second);
        suff[i] = wudder.get();
    }

    ll ans2 = pre[arr.size()-1];
    if(K==2){
        for(int i=1;i<arr.size();i++){
            ans2 = min(ans2,pre[i-1]+suff[i]);
        }
    }
    cout << ans+ans2 << '\n';
}