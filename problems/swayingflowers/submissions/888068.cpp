#include <iostream>
using namespace std;
int main() {
    long long n, t;
    cin >> n >> t;
    long long total_sways = 0;
	for (int i = 1; i <= n; i++) 
	{
        total_sways += (t / i);
    }
    cout << total_sways << endl;
}