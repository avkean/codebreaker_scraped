#include <bits/stdc++.h>
using namespace std;

const int maxn = 200005;

int n, k;
int a[maxn];
vector<int>medianarr;

int main() {
    ios::sync_with_stdio(false);cin.tie(0);
    cin >> n >> k;
    for(int i = 0; i<n;i++){
        cin >> a[i];
    }
    long long ans = 0;
    for(int i = 0; i<k;i++){
        medianarr.clear();
        for(int j = i; j<n;j+=k){
            medianarr.push_back(abs(a[j]));
        }
        sort(medianarr.begin(),medianarr.end());
        
        int median = medianarr[medianarr.size()/2];
        for(auto x : medianarr){
            ans += abs(x - median);
        }
    }
    cout << ans;
}
