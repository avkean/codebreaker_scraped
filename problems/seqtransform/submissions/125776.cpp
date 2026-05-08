#include <bits/stdc++.h>
#define int long long
using namespace std;
int n,x,y;
int w[400005];
string s;
vector<int> V[400005];
int ct = 0;
int o = 0;
int W = 0;
int lv = 0;
int mx, mxlv;
priority_queue<int> pq;
int test(int X){
    ///printf("testing %lld\n", X);
    int ans = 0;
    while (pq.size()) pq.pop();
    int mn = 2000000000, mx = -1, mxlv = -1;
    if (X != -1){
        mn = X;
        pq.push(X);
        mx = X;
        mxlv = lv-1;
    }
    for (int i = lv; i <= n; i++){
        for (auto x : V[i]){
            if (x > mx){
                mx = x;
                mxlv = i;
            }
        }
    }
    ///printf("mx %lld, mxlv = %lld\n",mx, mxlv);
    for (int i = lv; i <= n; i++){
        for (auto x : V[i]) {
            pq.push(x);
            mn = min(mn, x);
        }
        if (pq.empty()) break;
        if (i >= mxlv){
            if (pq.size() == 1) break;
            int top = pq.top(); pq.pop();
            ans += pq.top(); pq.pop();
            pq.push(top);
        }
        else{
            ans += pq.top(); pq.pop();
        }
        ans += (long long)mn*(pq.size()-1);
    }
    return ans;
}
main(){
	scanf("%lld%lld%lld",&n,&x,&y);
	cin >> s;
	for (int i = 0; i < n; i++){
		scanf("%lld",&w[i]);
	}
	long long ans = 0;
	for (int i = 0; i < 2*n; i++){
		if (s[i] == ')') W--;
		else {
            W++;
			V[W].push_back(w[o++]);
		}
	}
	if (y == 1){
		ans = 0;
		long long sum = 0;
		int mn = 2000000000;
		for (int i = 1; i <= n; i++){
			for (auto x : V[i]) {
				pq.push(x);
				mn = min(mn, x);
				sum += x;
			}
			if (pq.empty()) break;
			sum -= pq.top();
			if (x == 1) ans += pq.top();
			pq.pop();
			ans += sum;
			if (x == 1) ans += (long long)mn*(pq.size()-1);
		}
		printf("%lld\n",ans);
		return 0;
	}
	else if (x == 0 && y == 0){ printf("0\n"); }
	else{
		ans = 0;
		int MN = 2000000000;
		int MX = 0;
		int sm = 0;
		int sz = 0;
		lv = n+1;
		for (int i = 1; i <= n; i++){
            sz += V[i].size();
            ///printf("level %lld: %lld\n",i,sz);
            if (sz == 2){
                for (auto x : V[i]){
                    MN = min(MN, x);
                    MX = max(MX, x);
                    sm += x;
                }
            }
            else if (sz > 2){
                lv = i;
                break;
            }
            sz--;
		}
        if (lv == n+1){

            ans = sm - MX;
        }
		else if (sm){
            ans = test(MN) + sm - MN;
            ans = min(ans,test(MX) + sm - MX);
		}
		else{
            ans = test(-1);
		}

		printf("%lld\n",ans);
	}

}
