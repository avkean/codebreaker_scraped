#include "Anna.h"
#include <bits/stdc++.h>
using namespace std;

#define mp make_pair
#define pii pair<int, int>
#define fi first
#define se second
#define pb push_back

int dy[7]={0, 0, 0, 1, 1, 1, 2}, dx[7]={0, 1, 2, 0, 1, 2, 0};

void Anna(int n, int k, vector<int> r, vector<int> c){
	for (int b=0; b<9; ++b){
		vector<vector<int> > res(n, vector<int>(n, 0));
		for (int i=(2+b/3)%3; i<n; i+=3)for (int j=(2+b%3)%3; j<n; j+=3)res[i][j]=14;
		set<int> s;
		for (int i=1; i<=9; ++i)s.insert(i);
		for (int p=0; p<k; ++p)for (int i=0; i<3; ++i)for (int j=0; j<3; ++j)if ((r[p]-1+i)%3==(dy[p]+b/3)%3&&(c[p]-1+j)%3==(dx[p]+b%3)%3)res[r[p]-1+i][c[p]-1+j]=i*3+j+1, s.erase(i*3+j+1);
		for (int p=0; p<k; ++p)for (int i=(dy[p]+b/3)%3; i<n; i+=3)for (int j=(dx[p]+b%3)%3; j<n; j+=3)if (!res[i][j]){
			if (j+1<c[p])res[i][j]=10;
			else if (j>c[p]+1)res[i][j]=11;
			else if (i+1<r[p])res[i][j]=12;
			else res[i][j]=13;
		}
		if (*(--s.end())!=9)continue;
		for (int i=0; i<n; ++i)for (int j=0; j<n; ++j)if (res[i][j]>=10)--res[i][j];
		for (int i=0; i<n; ++i)for (int j=0; j<n; ++j)if (res[i][j]>=*s.begin()+1)--res[i][j];
		for (int i=0; i<n; ++i)for (int j=0; j<n; ++j)SetFlag(i, j, (res[i][j]?res[i][j]:*s.begin()));
		return;
	}
}