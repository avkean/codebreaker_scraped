#include<bits/stdc++.h>
using namespace std;

const int maxn = 200005;

int n;
int a[maxn];
int b[maxn];

int main(){
	cin >> n;
	for(int i = 0;i<n;i++){
		cin >> a[i];
	}
	for(int i = 0;i<n;i++){
		cin >> b[i];
	}
	bool used[maxn];
	sort(a,a+n);
	sort(b,b+n,greater<int>());
	int ans = 0;
	int lo = n-1;
	for(int i = 0;i<n;i++){
		/*
		int j = i;
		while(used[j] == false && 2*(b[i]-a[j])+a[j] >= 100000){
			j++;
		}
		if(j != 0){
			j--;
			used[j] = true;
			ans++;
		}
		cout << b[j]-a[i] << " ";
		*/
		while(2*(b[i]-a[lo])+a[lo] < 100000){
			lo--;
			if(lo == -1)break; 
		}
		if(lo == -1)break; 
		ans++;
		if(lo == 0){
			break; 
		}
		lo--;
	}
	cout << ans;
	//lbb
}
