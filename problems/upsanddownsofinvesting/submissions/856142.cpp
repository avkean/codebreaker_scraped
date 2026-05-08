#include <bits/stdc++.h>
using namespace std;

int count_peak(int n, int a[], int x) {
	int curinc = 1;
	int inc[n]; inc[0]=1;
	for (int i = 1; i < n; i++) {
		if (a[i] > a[i-1]) curinc++;
		else curinc = 1;
		inc[i]=curinc;
	}
	int dec[n]; dec[n-1]=1;
	int curdec = 1;
	for (int i = n-2; i >= 0; i--) {
		if (a[i] > a[i+1]) curdec++;
		else curdec = 1;
		dec[i]=curdec;
	}
	int peak=0;
	for (int i = 0; i < n; i++) {
		if (inc[i] >= x and dec[i] >= x) peak++;
	}
	return peak;
}
int main() {
	int n,x,y; cin >> n >> x >> y;
	int a[n]; for (int i = 0; i < n; i++) cin >> a[i];
	cout << count_peak(n,a,x) << endl;
	for (int i = 0; i < n; i++) a[i]=-a[i];
	cout << count_peak(n,a,y);

}