#include <bits/stdc++.h>
using namespace std;
#define int long long

signed main(){
	ios_base::sync_with_stdio(0);
	cin.tie(0);
	int N,t,s;
	cin >> N;
	s = 1;
	vector<int> arr(N+1),pre(N+1),Q(N+1);
	pre[0] = 0;
	for(int i = 1; i<=N;i++){
		cin >> arr[i];
		pre[i] = pre[i-1] + arr[i];
	}
	for(int i = 0; i <= N; i++){
		Q[i] = pre[i] - 2*i;
	}
	int cnt[2*N+1] = {0};
	int ans = 0;
	for(int i = 0; i <= N; i++){
		ans += cnt[Q[i] + N];
		cnt[Q[i] + N]++;
	}
	t = ans;
	for(int i = 1;i<=N;i++){
		if(arr[i] != 2){
			if(arr[i]==arr[i-1]){
				s++;
			}
			else{
				s = 1;
			}
			t += s;
		}
	
	}
	cout << t;
	return 0;
}