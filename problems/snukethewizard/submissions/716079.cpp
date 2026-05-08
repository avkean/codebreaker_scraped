#include <iostream>
#include <vector>
#include <string>
using namespace std;
#define pcc pair<char,char>
#define f first
#define s second
int n,q, l, r, mid;    
string s;
vector<pcc> query;
bool test(int mid, int b) {
	int cur = mid;
	for(pcc que : query) {
		if(que.f == s[cur]) cur += (que.s == 'R' ? 1 : -1);
		if(cur == b) return true;
		if(cur == -1 || cur == n) return false;
	}
	return false;
}
int main() 
{
    ios_base::sync_with_stdio(false);
    cin.tie(0); cout.tie(0);
    cin >> n >> q >> s;
    query.resize(q);
    for(int i = 0; i<q; i++) cin >> query[i].f >> query[i].s;
    l = 0, r = n-1; int dleft = -1;
    while(l<=r) {
		mid = (l+r)/2;
		if(test(mid, -1)) {
			dleft = mid;
			l = mid+1;
		} else r = mid - 1;
	}
	
	l = 0, r = n-1; int dright = n;
	while(l<=r) {
		mid = (l+r)/2;
		if(test(mid, n)) {
			dright = mid;
			r = mid-1;
		} else l = mid+1;
	}
	cout <<  dright - dleft -1;
	return 0;
}