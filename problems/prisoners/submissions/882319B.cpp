#include <bits/stdc++.h>
using namespace std;
#define endl '\n'
#define fi first
#define se second
#include "prisoner.h"
void prisoner(int N, int id){
	int k = openBox(id);
	while (k != id){
		k = openBox(k);
	}
}
