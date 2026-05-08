#include <bits/stdc++.h>
#define int long long
#define ll long long
#define el '\n'
#define all(x) (x).begin(), (x).end()
#define rall(x) ((x).rbegin(), (x).rend())
#define rg(i,a,b) for (long long (i)=(a);(i)<(b);(i)++)
#define rge(i,a,b) for (long long (i)=(a);(i)<=(b);(i)++)
#define check cout << "hi :)";
#pragma GCC optimise("Ofast")
using namespace std;
using vi = vector<int>;
using vvi = vector<vi>;
using sti = stack<int>;
using qi = queue<int>;
using dqi = deque<int>;
using pii = pair<int,int>;
using vpii = vector<pii>;
using vvpii = vector<vpii>;
using mii = map<int,int>;
using msi = map<string,int>;
using mis = map<int,string>;
using mipii = map<int,pii>;
using pqi = priority_queue<int>;
using pqpii = priority_queue<pii>;
using si = set<int>;
using spii = set<pii>;
const int inf = LLONG_MAX;

signed main() {
    cin.tie(0);
    cout.tie(0);
    int n,m,k,d; cin >> n >> m >> k >> d;
    vi x(k+1); rg(i,1,k+1) cin >> x[i];
    vi v(n); vi t(n);
    rg(i,0,n) cin >> v[i] >> t[i];
    map<int,pair<int,pqi>> mp;
    rg(i,0,n) {
        int type = t[i];
        mp[type].first = x[type];
        mp[type].second.push(v[i]);
    }
    pqi sumt;
    for (auto [t,v]: mp) {
        int x = v.first;
        pqi pq = v.second;
        int max = d/x;
        int sum = 0; int limit = 0;
            if (max != 0){
            while (!pq.empty()) {
                int yahu = pq.size();
                rg(i,0,yahu) {
                    int temp = pq.top();
                    sum += temp;
                    pq.pop();
                    limit++;
                    if (limit == max) {
                        limit = 0;
                        sumt.push(sum);
                        sum = 0;
                    }
                }
            }
                sumt.push(sum);
            }
    }
    int ans = 0;
    if (!sumt.empty()) {
        int size = sumt.size();
        m = min(m, size);
        rg(i,0,m) {
            int temp = sumt.top();
            ans += temp;
            sumt.pop();
        }
    }
    cout << ans;
}