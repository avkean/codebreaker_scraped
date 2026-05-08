#include <bits/stdc++.h>
using namespace std;
const int MAXN = 2005;
int freq[MAXN][MAXN];
int main(){
	ios_base::sync_with_stdio(0);
	cin.tie(0);
	int nums; cin >> nums;
	for (int i = 1; i <= nums; i++)
		for (int j = i; j <= nums; j++)
			cin >> freq[i][j];
	int l = 1, r = nums;
	while (freq[l][nums] == freq[l + 1][nums]) l++;
	while (freq[1][r] == freq[1][r - 1]) r--;
	cout << l << ' ';
	for (int i = l + 1; i < r; i++){
		if (freq[l][i - 1] == freq[l + 1][i - 1] + 1){
			if (freq[l][i] == freq[l][i - 1] + 1) cout << i << ' ';
		}
		else if (freq[i + 1][r] == freq[i + 1][r - 1] + 1){
			if (freq[i][r] == freq[i + 1][r] + 1) cout << i << ' ';
		}
		else{
			if (freq[l + 1][i - 1] == freq[l + 1][i] && freq[i + 1][r - 1] == freq[i][r - 1]) cout << i << ' ';
		}
	}
	if (l != r) cout << r;
}