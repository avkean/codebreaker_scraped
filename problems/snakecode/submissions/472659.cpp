#include "snakecode.h"
#include <bits/stdc++.h>
using namespace std;

#define dd double

vector<dd> a, m;

void code(int n, string s[], int v[]) {
	a.resize(n+1, 0);
	m.resize(n+1, 1);
	for (int i=0; i<n; ++i){
		if (s[i]=="ADD")a[i+1]=a[i]+v[i], m[i+1]=m[i];
		else if (s[i]=="SUBTRACT")a[i+1]=a[i]-v[i], m[i+1]=m[i];
		else if (s[i]=="MULTIPLY")a[i+1]=(dd)a[i]*v[i], m[i+1]=(dd)m[i]*v[i];
		else a[i+1]=(dd)a[i]/v[i], m[i+1]=(dd)m[i]/v[i];
	}
}

double query(int A, int l, int r) {
	double n=A;
	n-=a[l-1];
	n/=(dd)m[l-1];
	n*=m[r];
	n+=a[r];
	return n;
}