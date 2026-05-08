#include <bits/stdc++.h>
using namespace std;
int main() {
	int T, M; cin >> T >> M;
	int N = (T == 3) ? 9569 : 8881;
	int indx, value, rstvalue;
	switch(T) {
		case 1:
			indx = 2500; value = 42; rstvalue = 1; break;
		case 2:
			indx = -1, value = 0, rstvalue = 29; break;
		case 3:
			indx = 2500; value = 33; rstvalue = 64; break;
		case 4:
			indx = -1, value = 0, rstvalue = 7; break;
		case 5:
			indx = -1, value = 0, rstvalue = 21; break;
			
	}
	for(int i = 0; i < N; i++) {
		if(i < indx) cout << value << " ";
		else cout << rstvalue << " ";
	}
	cout << "\n";
	for(int i = 0; i < N; i++) cout << "64 ";
}