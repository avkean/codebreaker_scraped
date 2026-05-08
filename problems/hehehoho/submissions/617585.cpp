#include <bits/stdc++.h>
using namespace std;
long long comp1(int nm2, int nm1, int n0, int n1, int n2) {
	return min(nm2,nm1+n0+n1+n2)+min(nm2+nm1,n0+n1+n2)+min(nm2+nm1+n0,n1+n2)+min(nm2+nm1+n0+n1,n2);
}
long long comp2(int nm2, int nm1, int n0, int n1, int n2) {
	if(min({nm2,nm1,n0,n1,n2})<0)
		return -1e18;
	long long ans = 0;
	for(int i=0;n2>=0;n2-=2,i+=4) {
		int lmt = min(max(nm2 - nm1 - n0 - n2, n0 + nm1 + nm2 - n2),n1);
		if((lmt ^ n1) & 1)
			lmt++;
		ans = max(ans, i + comp1(nm2,nm1,n0,lmt,n2) + (n1 - lmt) / 2);
	}
	return ans;
}
long long comp3(int nm2, int nm1, int n0, int n1, int n2) {
	long long ans = -1e18;
	for(int i=0;i<2;i++)
		for(int j=0;j<2;j++)
			ans = max({ans, comp2(nm2-i,nm1-i,n0,n1-j,n2-j), comp2(n2-j,n1-j,n0,nm1-i,nm2-i)});
	return ans;
}
long long comp4(deque<int> &a, int cnt[]) {
	long long ans = comp3(cnt[0],cnt[1],cnt[2],cnt[3],cnt[4]) + max(1LL * a.front() * a.back(), 1LL * abs(a.front() - a.back()));
	for(int i=0;i<5;i++)
		for(int j=0;j<5;j++)
			ans = max(ans, comp3(cnt[0]-(i==0)-(j==0),cnt[1]-(i==1)-(j==1),cnt[2]-(i==2)-(j==2),cnt[3]-(i==3)-(j==3),cnt[4]-(i==4)-(j==4)) + max(a[0] * (i - 2), abs(a[0] - (i - 2))) + max(a.back() * (j - 2), abs(a.back() - (j - 2))));
	return ans;
}
int main() {
	int t;
	cin >> t;
	while(t--) {
		int n;
		cin >> n;
		deque<int> a(n);
		for(int i=0;i<n;i++)
			cin >> a[i];
		sort(a.begin(),a.end());
		long long ans = 0;
		while(a.size() >= 2 && a[1] < -2) {
			ans += 1LL * a[0] * a[1];
			a.pop_front();
			a.pop_front();
		}
		while(a.size() >= 2 && end(a)[-2] > 2) {
			ans += 1LL * end(a)[-1] * end(a)[-2];
			a.pop_back();
			a.pop_back();
		}
		int cnt[5];
		memset(cnt,0,sizeof(cnt));
		if(a.size() <= 1) {
			cout << ans << "\n";
			continue;
		}
		for(int i=1;i<int(a.size())-1;i++)
			cnt[a[i] + 2]++;
		if(n & 1) {
			long long ext = -1e18;
			int x = a.front();
			a.pop_front();
			ext = max(ext, comp4(a, cnt));
			a.push_front(x);
			x = a.back();
			a.pop_back();
			ext = max(ext, comp4(a, cnt));
			a.push_back(x);
			for(int i=0;i<5;i++) {
				cnt[i]--;
				ext = max(ext, comp4(a, cnt));
				cnt[i]++;
			}
			cout << ans + ext << "\n";
		} else
			cout << ans + comp4(a, cnt) << "\n";
	}
}