#include <bits/stdc++.h>
using namespace std;

static int R, C, pR, pC, X, bit, dir;
static bool game_start, next_game_start;

void InitB(int T) {
	
}

int GameB(int I, int J) {
	if (!game_start && R && make_pair(I, J) != make_pair(pR, pC)) {
		//~ cout << "B DETECT" << endl;
		if (next_game_start) {
			game_start = 1;
			//~ //~ cout << "B GAME START " << I << ' ' << J << endl;
			R = I;
			C = J;
			int move;
			// receive first bit
			//~ cout << "RECEIVING FIRST BIT" << endl;
			int tmp = (pC == J);
			if (tmp == 0) {
				
			} else {
				X |= (1 << bit);
			}
			dir = !tmp;
			bit++;
			// move according to dir
			R = I;
			C = J;
			if (dir == 0) {
				// move away from (R, C)
				if (C <= 2) move = -4;
				else move = -3;
			} else {
				if (R <= 2) move = -2;
				else move = -1;
			}
			//~ cout << "B MOVE " << move << endl;
			if (move == -1) {
				pR = I - 1;
				pC = J;
			} else if (move == -2) {
				pR = I + 1;
				pC = J;
			} else if (move == -3) {
				pR = I;
				pC = J - 1;
			} else {
				pR = I;
				pC = J + 1;
			}
			return move;
		} else {
			R = I;
			C = J;
			if (pR == I) {
				next_game_start = 1;
				dir = 1;
			} else {
				dir = 0;
			}
		}
	}
	
	int move;
	if (!game_start) {
		if (R == 0) {
			R = I;
			C = J;
			// move horizontally
			if (J <= 2) move = -4;
			else move = -3;
		} else {
			if (dir == 0) {
				if (make_pair(I, J) == make_pair(R, C)) {
					if (J <= 2) move = -4;
					else move = -3;
				} else {
					// move horizontally away from (R, C)
					if ((J > 1 && J < C) || J == 4) move = -3;
					else move = -4;
				}
			} else {
				if (make_pair(I, J) == make_pair(R, C)) {
					if (I <= 2) move = -2;
					else move = -1;
				} else {
					// move vertically away from (R, C)
					if ((I > 1 && I < R) || I == 4) move = -1;
					else move = -2;
				}
			}
		}
	} else {
		if (make_pair(I, J) == make_pair(pR, pC)) {
			if (dir == 0) {
				//~ //~ cout << "? " << R << ' ' << C << ' ' << I << ' ' << J << endl;
				// move horizontally away from (R, C)
				if ((J > 1 && J < C) || J == 4) move = -3;
				else move = -4;
			} else {
				// move vertically away from (R, C)
				if ((I > 1 && I < R) || I == 4) move = -1;
				else move = -2;
			}
		} else { // A received
			//~ cout << "RECEIVING NEXT BIT" << endl;
			int tmp = (pC == J);
			if (tmp == 0) {
				
			} else {
				X |= (1 << bit);
			}
			dir = !tmp;
			bit++;
			if (bit == 30) return X;
			// move according to dir
			R = I;
			C = J;
			if (dir == 0) {
				// move away from (R, C)
				if (C <= 2) move = -4;
				else move = -3;
			} else {
				if (R <= 2) move = -2;
				else move = -1;
			}
		}
	}
	
	if (move == -1) {
		pR = I - 1;
		pC = J;
	} else if (move == -2) {
		pR = I + 1;
		pC = J;
	} else if (move == -3) {
		pR = I;
		pC = J - 1;
	} else {
		pR = I;
		pC = J + 1;
	}
	//~ cout << "B MOVE " << move << endl;
	return move;
}
