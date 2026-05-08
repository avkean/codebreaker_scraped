#include <cstdio>
#include <stdio.h>
#include <stdbool.h>
#include <iostream>
#include <map>
#include <vector>
#include <climits>
#include <stack>
#include <string>
#include <queue>
#include <algorithm>
#include <set>
#include <unordered_set>
#include <unordered_map>
#include <cmath>
#include <cctype>
#include <bitset>
#include <iomanip>
#include <cstring>
#include <numeric>
#include <cassert>
using namespace std;

#define int long long
#define pii pair<int, int>
#define mp make_pair
#define pb push_back
#define fi first
#define se second

int vect[9][9], temp[9][9];

bool can(int x, int y, int v){
	for (int i=0; i<9; ++i)if (vect[x][i]==v||vect[i][y]==v)return 0;
	for (int i=x/3*3; i<x/3*3+3; ++i)for (int j=y/3*3; j<y/3*3+3; ++j)if (vect[i][j]==v)return 0;
	return 1;
}

int del(int x, int y){
	if (!vect[x][y])return 0;
	for (int i=1; i<=9; ++i)if (i!=vect[x][y]&&can(x, y, i))return 0;
	vect[x][y]=0;
	return 1;
}

bool dfs(int x, int y){
	if (x==9){
		int c=0;
		for (int i=0; i<9; ++i)for (int j=0; j<9; ++j)temp[i][j]=vect[i][j];
		for (int i=0; i<81; ++i)for (int j=0; j<9; ++j)for (int l=0; l<9; ++l)c+=del(j, l);
		if (c>=51){
			for (int i=0; i<9; ++i, cout<<"\n")for (int j=0; j<9; ++j)cout<<vect[i][j]<<" ";
			return 1;
		}
		for (int i=0; i<9; ++i)for (int j=0; j<9; ++j)vect[i][j]=temp[i][j];
		return 0;
	}
	if (vect[x][y])return dfs(x+y/8, (y+1)%9);
	for (int i=1; i<=9; ++i)if (can(x, y, i)){
		vect[x][y]=i;
		if (dfs(x+y/8, (y+1)%9))return 1;
		vect[x][y]=0;
	}
	return 0;
}

int32_t main(){
	ios_base::sync_with_stdio(0);
	cin.tie(0);
	cout.tie(0);
	for (int i=0; i<9; ++i)for (int j=0; j<9; ++j)cin>>vect[i][j];
	dfs(0, 0);
}