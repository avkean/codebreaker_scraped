#include <bits/stdc++.h>
using namespace std;

#define int long long

main(){
	//time to clown
	//V - E + f = k + 1
	//V - E = fk this qn
	
	//V - E + f = k + 1
	//f = 1 due to tree/subtree requirement
	//k is answer if connect adj blue with edges
	//V - E = k
	
	//V is easy to calculate, 2d pref sum ez
	
	//E is sus
	//how about we break it down into two-len segments [11] 
	//and
	//1
	//1
	
	//then we can 2d pref sum on that
	
	int n, m, q; cin >> n >> m >> q;
	
	char fk[n+50][m+50];
	
	bool arr[n+50][m+50];
	
	for (int y = 0; y < n; y++){
		for (int x = 0; x < m; x++) cin >> fk[y][x];
	}
	
	for (int y = 0; y < n; y++){
		for (int x = 0; x < m; x++) arr[y][x] = (fk[y][x] == '1');
	}
	
	int vpsum[n+50][m+50];
	
	vpsum[0][0] = arr[0][0];
	for (int x = 1; x < m; x++) vpsum[0][x] = vpsum[0][x-1] + arr[0][x];
	for (int x = 1; x < n; x++) vpsum[x][0] = vpsum[x-1][0] + arr[x][0];
	
	for (int y = 1; y < n; y++){
		for (int x = 1; x < m; x++){
			vpsum[y][x] = vpsum[y-1][x] + vpsum[y][x-1] - vpsum[y-1][x-1] + arr[y][x];
		}
	}
	
	//https://youtu.be/4ZK8Z8hulFg
	bool hori[n][m-1], vert[n-1][m];
	
	for (int y = 0; y < n; y++){
		for (int x = 0; x < m-1; x++){
			hori[y][x] = (arr[y][x] && arr[y][x+1]);
		}
	}
	
	for (int y = 0; y < n-1; y++){
		for (int x = 0; x < m; x++){
			vert[y][x] = (arr[y][x] && arr[y+1][x]);
		}
	}
	
	int horipsum[n+50][m+50], vertpsum[n+50][m+50];
	
	horipsum[0][0] = hori[0][0], vertpsum[0][0] = vert[0][0];
	
	for (int x = 1; x < m-1; x++) horipsum[0][x] = horipsum[0][x-1] + hori[0][x];
	for (int x = 1; x < n; x++) horipsum[x][0] = horipsum[x-1][0] + hori[x][0];
	
	for (int y = 1; y < n; y++){
		for (int x = 1; x < m-1; x++){
			horipsum[y][x] = horipsum[y-1][x] + horipsum[y][x-1] - horipsum[y-1][x-1] + hori[y][x];
		}
	}
	
	for (int x = 1; x < m; x++) vertpsum[0][x] = vertpsum[0][x-1] + vert[0][x];
	for (int x = 1; x < n-1; x++) vertpsum[x][0] = vertpsum[x-1][0] + vert[x][0];
	
	for (int y = 1; y < n-1; y++){
		for (int x = 1; x < m; x++){
			vertpsum[y][x] = vertpsum[y-1][x] + vertpsum[y][x-1] - vertpsum[y-1][x-1] + vert[y][x];
		}
	}
	
	for (int qx = 0; qx < q; qx++){
		int minx, miny, maxx, maxy; cin >> miny >> minx >> maxy >> maxx; minx--, miny--, maxx--, maxy--;
		
		#define pq(arrval, yv, xv) ((((xv) < 0) || ((yv) < 0)) ? 0 : arrval[yv][xv])
		int v = vpsum[maxy][maxx] - pq(vpsum, miny-1, maxx) - pq(vpsum, maxy, minx-1) + pq(vpsum, miny-1, minx-1);
		//cout << v << ' ';
		int horiz = 0;
		if (maxx != minx) horiz = pq(horipsum, maxy, maxx-1) - pq(horipsum, miny-1, maxx-1) - pq(horipsum, maxy, minx-1) + pq(horipsum, miny-1, minx-1);
		//cout << horiz << ' ';
		int verti = 0;
		if (maxy != miny) verti = pq(vertpsum, maxy-1, maxx) - pq(vertpsum, miny-1, maxx) - pq(vertpsum, maxy-1, minx-1) + pq(vertpsum, miny-1, minx-1);
		//cout << vert << ' ';
		cout << v - horiz - verti << '\n';
		
	}
	
}
