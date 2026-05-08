#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

ll p[20][200005];

int main(){
    ios::sync_with_stdio(0); cin.tie(0); cout.tie(0);

    ll r,c,n;
    cin >> r >> c >> n;
    vector<pair<ll,ll>> s;
    for (int i=0;i<n;i++){
        ll a,b;
        cin >> a >> b;
        s.push_back({a,b});
    }
    sort(s.begin(),s.end());
    set<pair<ll,ll>> prev;
    queue<pair<ll,ll>> q;
    for (int i=n-1;i>=0;i--){
        auto b = prev.lower_bound(make_pair(s[i].second,-1));
        if (b!=prev.end()){
            pair<ll,ll> bb = *b;
            p[0][i] = bb.second;
            //cout << i << ' ' << bb.second << "\n";
        }
        else p[0][i] = i;
        q.push({s[i].second,i});
        if (i==0) continue;
        if (s[i-1].first+1==s[i].first){
            prev.clear();
            while (!q.empty()){
                prev.insert(q.front());
                q.pop();
            }
        }
        else if (s[i-1].first+1<s[i].first){
            prev.clear();
            while (!q.empty()) q.pop();
        }
    }

    for (int i=1;i<20;i++){
        for (int j=0;j<n;j++){
            p[i][j] = p[i-1][p[i-1][j]];
        }
    }

    ll q1;
    cin >> q1;
    while (q1--){
        ll x1,y1,x2,y2;
        cin >> x1 >> y1 >> x2 >> y2;
        if (x1>x2 || y1>y2) {
            cout << "No\n";
            continue;
        }
		if (x1==x2) {
			cout << "Yes\n";
			continue;
		}
        auto it = lower_bound(s.begin(),s.end(),make_pair(x1,y1));
        if (it==s.end() || (*it).first != x1){
            if (x1==x2) {
                cout << "Yes\n";
                continue;
            }
            else{
                cout << "No\n";
                continue;
            }
        }
        pair<ll,ll> start = *it;
        ll ind = it-s.begin();
        //earliest trampoline on x2-1
        for (int lg=19;lg>=0;lg--){
            if (s[p[lg][ind]].first>=x2-1) continue;
            ind = p[lg][ind];
        }
        if (s[ind].first != x2-1) ind = p[0][ind];
        if (s[ind].first < x2-1) cout << "No\n";
        else{
            if (s[ind].second <= y2) cout << "Yes\n";
            else cout << "No\n";
        }
    }



}