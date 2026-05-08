#include<bits/stdc++.h>
using namespace std;
const int MAXK = 2e5 + 10;
long long h, w, hi, lo;
int k, curr, len;
int c[MAXK];
vector<pair<int, int>> chunks; // colnum, how many
bool check (long long x){
	long long blocked = 0;
	long long prevcurr = -1e15;
	for (auto l : chunks){
		curr = l.first;
		len = l.second;
		blocked += max(0LL, x + prevcurr - curr); 
		for (int j = 1; j < len; j++){
			blocked += max(x, 1LL);
		}
		if (blocked >= h){
			return false;
		}
		prevcurr = curr;
	}
	return true;
}
int main(){
	cin >> h >> w >> k;
	hi = 2e9;
	lo = 1;
	for (int i = 0; i < k; i++){
		cin >> c[i];
	}
	sort(c, c+k);
	for (int i = 0; i < k; i++){
		if (i == 0){
			curr = c[i];
			len = 1;
		}
		else if (c[i] == c[i-1]){
			len++;
		}
		else {
			chunks.push_back({curr, len});
			curr = c[i];
			len = 1;
		}
		if (i == k-1){
		    chunks.push_back({curr, len});
		}
	}
	if (len > h){
		cout << -1;
		return 0;
	}
	if (k - (int)chunks.size() + 1 > h){
		cout << -1;
		return 0;
	}
	while (true){
		long long mid = (hi + lo)/2;
		if (check(mid)){
			lo = mid;
		}
		else {
			hi = mid;
		}
		if (lo + 1 == hi){
			break;
		}
	}
	cout << lo;
}