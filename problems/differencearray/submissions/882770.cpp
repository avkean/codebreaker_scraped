#include <iostream> 
#include <vector>
#include <algorithm>

using namespace std;

int main (){
	ios_base::sync_with_stdio(false);
	cin.tie(NULL);
long long N, U;
	cin >> N >> U;
	vector  <long long> A(N+1);
	for (int i = 1; i <= N; i++) cin >> A[i];
	vector <long long> diff (N+2, 0);
	for (int i = 0; i < U; i++){
	int l, r, v;
	cin >> l >> r >> v;
diff[l] += v;
	diff[r+1] -= v;
	}
	for (int i = 1; i<= N; i++){
diff [i] += diff [i-1];
	A[i] += diff [i];
	}
for (int i = 1; i <= N; i++) cout << A[i] << " ";
	
	
}