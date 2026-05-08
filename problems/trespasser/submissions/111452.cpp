#include <bits/stdc++.h>
#include "trespasser.h"

using namespace std;

int single_pos = 0; // tracks the position of the laser in ring 0
vector<int> new_rings[25]; // are exactly what they are
int cur_num; // current number
int store; // for temporary storeage
int arr[205]; // for tracking numbers
int arr2[205][2]; // for tracking numbers
int freeloc = 0, free_receiver = 0;

int ending_point = 0;

int check_case = 0;

bitset<(1 << 20)-1> dp;
int backref[20][(1 << 20) - 1];

void trespasser(int S, int R, int N, int L, int M){
	if (S == 2){
		for (int r = 0; r < R; ++r){
			for (int i = 1; i <= 2*N; ++i){
				cur_num = arr[i%(2*N)] = ring_move(r,1);
			}
			for (int i = 0; i < 2*N; ++i){
				if (arr[i%(2*N)] - arr[(i+N)%(2*N)] == 1){
					if (arr[i%(2*N)] > arr[(i+2*N-1)%(2*N)]){
						freeloc = i;
						free_receiver = (i+N)%(2*N);
					}
				}
			}
			if (freeloc > N){
				for (int i = freeloc; i != 0;){
					++i;
					i %= 2*N;
					ring_move(r,-1);
				}
			}
			else{
				for (int i = 0; i != freeloc;){
					++i;
					i %= 2*N;
					ring_move(r,1);
				}
			}
		}
		return;
	}
	for (int i = 1; i <= 2*N; ++i){
		cur_num = arr[i%(2*N)] = ring_move(0,1);
	}
	for (int i = 0; i < 2*N; ++i){
		if (arr[i%(2*N)] - arr[(i+N)%(2*N)] == 1){
			if (arr[i%(2*N)] > arr[(i+2*N-1)%(2*N)]){
				freeloc = i;
				free_receiver = (i+N)%(2*N);
			}
		}
	}
	if ((L-1) - free_receiver < free_receiver){
		ending_point = L-1;

		for (int i = 1; i < R; ++i){
			for (int j = free_receiver; j < L-1; ++j){
				cur_num = ring_move(i,1);
			}
		}
		for (int j = N-L+1; j > 0; --j){
			cur_num = ring_move(0,-1);
		}
	}
	else{
		ending_point = 0;
		for (int i = 1; i < R; ++i){
			for (int j = free_receiver; j > 0; --j){
				cur_num = ring_move(i,-1);
			}
		}
		for (int j = 0; j < N; ++j){
			cur_num = ring_move(0,1);
		}
	}
	for (int r = 1; r < R; ++r){
		if (ending_point == L-1){
			int pt1 = L-1, pt2 = 0;
			arr2[L-1][0] = cur_num;
			for (; pt1 < 2*N + L - 1;){
				pt2 = 1 - pt2;
				if (pt2 == 1) cur_num = arr2[pt1%(2*N)][pt2] = ring_move(0,1);
				else cur_num = arr2[pt1%(2*N)][pt2] = ring_move(0,-1);
				pt1++;
				cur_num = arr2[pt1%(2*N)][pt2] = ring_move(r,-1);
			}
			for (int i = 0; i < 2*N; ++i){
				if (arr2[i][0] == arr2[i][1]){
					if (arr2[i][1] < arr2[(i+N)%(2*N)][1]){
						new_rings[r].push_back((i)%(2*N));
					}
				}
			}
		}
		else{
			int pt1 = 0, pt2 = 0;
			arr2[0][0] = cur_num;
			for (; pt1 < 2*N;){
				pt2 = 1 - pt2;
				if (pt2 == 1) cur_num = arr2[pt1%(2*N)][pt2] = ring_move(0,-1);
				else cur_num = arr2[pt1%(2*N)][pt2] = ring_move(0,1);
				pt1++;
				cur_num = arr2[pt1%(2*N)][pt2] = ring_move(r,-1);
			}
			for (int i = 0; i < 2*N; ++i){
				if (arr2[i][0] == arr2[i][1]){
					if (arr2[i][1] < arr2[(i+N)%(2*N)][1]){ 
						new_rings[r].push_back((i)%(2*N));
					}
				}
			}
		}
	}
	new_rings[0].push_back((ending_point+N)%(2*N));
	dp[0] = 1;
	vector<int> checkers;
	vector<int> offset;
	for (int r = 0; r < R; ++r){
		vector<int> normalize;
		int check = 0;
		int mini = 2*N, maxi = 0;
		for (int j = 0; j < new_rings[r].size(); ++j){
			normalize.push_back(new_rings[r][j]);
		}
		for (int j = 0; j < 2*N; ++j){
			for (int k = 0; k < normalize.size(); ++k){
				normalize[k]++;
				normalize[k] %= (2*N);
			}
			int ck = 0;
			for (int k = 0; k < normalize.size(); ++k){
				if (normalize[k] > L){
					ck = 1;
					break;
				}
			}
			if (!ck) break;
		}
		for (int j = 0; j < normalize.size(); ++j){
			mini = min(mini,normalize[j]);
		}
		for (int j = 0; j < normalize.size(); ++j){
			normalize[j] -= mini;
			maxi = max(maxi,normalize[j]);
		}
		if (!normalize.empty()) offset.push_back((new_rings[r][0]-normalize[0])%(2*N));
		else offset.push_back(-1);
		for (int x = 0; x < normalize.size(); ++x){
			check |= ((1 << normalize[x]));
		}
		checkers.push_back(check);
		for (int j = (1 << L)-1; j >= 0; --j){
			for (int k = 0; k < L-maxi; ++k){	
				int dupe = (check << k);		
				if ((dupe & j) == dupe){
					if (dp[j^dupe]){
						backref[r][j] = k;
						dp[j] = 1;
						break;
					}
					
				}
			}
		}
	}
	int cur_config = (1 << L)-1;
	for (int r = R-1; r >= 0; --r){
		if (new_rings[r].size() == 0) continue;
		int x = checkers[r];
		int position = new_rings[r][0] - offset[r] + backref[r][cur_config] + N;
		position += 2*N;
		position %= (2*N);
		if (position < new_rings[r][0]){
			if (new_rings[r][0] - position > N){
				for (;new_rings[r][0] != position;){
					
					new_rings[r][0]++;
					new_rings[r][0] %= 2*N;
					ring_move(r,1);
				}
			}
			else{
				for (;new_rings[r][0] != position;){
					new_rings[r][0]--;
					new_rings[r][0] += 2*N;
					new_rings[r][0] %= 2*N;
					ring_move(r,-1);
				}
			}
		}
		else{
			if (position - new_rings[r][0] > N){
				for (;new_rings[r][0] != position;){
					new_rings[r][0]--;
					new_rings[r][0] += 2*N;
					new_rings[r][0] %= 2*N;
					ring_move(r,-1);
				}
			}
			else{
				for (;new_rings[r][0] != position;){
					new_rings[r][0]++;
					new_rings[r][0] %= 2*N;
					ring_move(r,1);
				}
			}
		}
		cur_config ^= (x << backref[r][cur_config]);
	}
	return;
}