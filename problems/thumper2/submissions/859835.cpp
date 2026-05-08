#include <bits/stdc++.h>
using namespace std;
typedef pair<int,int> pii;

bool vertical_cmp(pii c1, pii c2) {
	if(c1.second==c2.second) return c1.first < c2.first;
	return c1.second < c2.second;
}
int main() {
	ios_base::sync_with_stdio(0);
	cin.tie(nullptr);
	
	int n,m; cin>>n>>m;
	vector<pii> a(n);
	for(int i=0;i<n;i++) {
		int r,c;cin>>r>>c;
		a[i]={r-c,r+c};
	}

	vector<pii> thumps_v, thumps_h;
	for(int i=0;i<m;i++) {
		int x; cin>>x; x--;
		thumps_h.push_back(a[x]);
		thumps_v.push_back(a[x]);
	}
	
	sort(thumps_v.begin(),thumps_v.end());
	sort(thumps_h.begin(),thumps_h.end(), vertical_cmp);
	for(int i=0;i<n;i++) {
		int r = a[i].first, c = a[i].second;
		int lh = lower_bound(thumps_h.begin(), thumps_h.end(), make_pair(INT_MIN, c), vertical_cmp)-thumps_h.begin();
		int rh = thumps_h.end() - upper_bound(thumps_h.begin(), thumps_h.end(), make_pair(INT_MAX, c), vertical_cmp);
		//cout<<thumps_h.end()-thumps_h.begin()<<"\n";
		int uh = lower_bound(thumps_v.begin(), thumps_v.end(), make_pair(r, INT_MIN))-thumps_v.begin();
		int dh = thumps_v.end() - upper_bound(thumps_v.begin(), thumps_v.end(), make_pair(r, INT_MAX));
		int nr=r, nc=c;
		nr += uh * 2 - dh * 2;
		nc += -rh * 2 + lh * 2;
		
		//cout<<lh<<" "<<rh<<" "<<uh<<" "<<dh<<" "<<lr<<" "<<rr<<" "<<uc<<" "<<dc<<"\n";
		cout<<(nr+nc)/2<<" "<<(nc-nr)/2<<"\n";
	}
	return 0;
}
	
