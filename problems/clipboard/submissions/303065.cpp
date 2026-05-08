#include <bits/stdc++.h>
using namespace std;
int32_t main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n,m;
    cin >> n >> m;
    int arr[n],pos[n];
    set<int> uwu;
    for(int i=0; i<n; i++){
		cin >> arr[i];
		arr[i]--;
		pos[arr[i]]=i;
	}
	for(int i=1; i<n; i++) if(pos[i]<pos[i-1]) uwu.insert(i);
	cout << (uwu.empty()?0:*(--uwu.end())) << '\n';
	for(int i=0; i<m; i++){
		int a,b;
		cin >> a >> b;
		if(a!=b){
			a--; b--;
			int x=arr[a],y=arr[b];
			if(x&&pos[x]<pos[x-1]) uwu.erase(x);
			if(x<n-1&&pos[x+1]<pos[x]) uwu.erase(x+1);
			if(y&&pos[y]<pos[y-1]&&y-1!=x) uwu.erase(y);
			if(y<n-1&&pos[y+1]<pos[y]&&y+1!=x) uwu.erase(y+1);
			swap(arr[a],arr[b]);
			swap(pos[x],pos[y]);
			if(x&&pos[x]<pos[x-1]) uwu.insert(x);
			if(x<n-1&&pos[x+1]<pos[x]) uwu.insert(x+1);
			if(y&&pos[y]<pos[y-1]&&y-1!=x) uwu.insert(y);
			if(y<n-1&&pos[y+1]<pos[y]&&y+1!=x) uwu.insert(y+1);
		}
		cout << (uwu.empty()?0:*(--uwu.end())) << '\n';
	}
}
