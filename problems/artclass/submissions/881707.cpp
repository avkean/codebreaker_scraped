#include "artclass.h"
#include <bits/stdc++.h>
using namespace std;
int style(int H, int W, int R[500][500], int G[500][500], int B[500][500]) { long long s = 0; for (int i = 0; i < H; i++) { for(int j = 0; j < W - 1; j++) { s += abs(R[i][j + 1] - R[i][j]) + abs(G[i][j + 1] - G[i][j]) + abs(B[i][j + 1] - B[i][j]);}}for (int i = 0; i < H - 1; i++) {for (int j = 0; j < W; j++) {s += abs(R[i + 1][j] - R[i][j]) + abs(G[i + 1][j] - G[i][j]) + abs(B[i + 1][j] - B[i][j]);}}if(s <= 20 * H * W) {return 4;}if(s <= 45 * H * W) {return 1;}if(s <= 150 * H * W) {return 2;}return 3;}
