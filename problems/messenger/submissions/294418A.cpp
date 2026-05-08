#include <bits/stdc++.h>
using namespace std;

static int X, R, C, pR, pC, bit, dir;
static bool game_start;

void InitA(int T, int X) {
	::X = X;
}

int GameA(int I, int J) {
	if (!game_start && R && make_pair(I, J) != make_pair(pR, pC)) {
		//~ cout << "A DETECT" << endl;
		// A detects B moving
		// in which direction?
		if (pR == I) {
			R = I;
			C = J;
			// A move horizontally
			dir = 0;
		} else {
			game_start = 1;
			// start game
			R = I;
			C = J;
			int move;
			// send first bit
			//~ cout << "SENDING FIRST BIT" << endl;
			if ((X & (1 << bit)) == 0) {
				// move horizontally
				if (J <= 2) move = -4;
				else move = -3;
			} else {
				// move vertically
				if (I <= 2) move = -2;
				else move = -1;
			}
			//~ cout << "A MOVE " << move << endl;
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
		}
	}
	int move;
	if (!game_start) {
		if (R == 0) {
			dir = 1;
			R = I;
			C = J;
			// move vertically
			if (I <= 2) move = -2;
			else move = -1;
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
			//~ //~ cout << "NEVER RECEIVE " << endl;
			if ((X & (1 << bit)) == 0) { // B hasn't received
				// move horizontally away from (R, C)
				if ((J > 1 && J < C) || J == 4) move = -3;
				else move = -4;
			} else {
				// move vertically away from (R, C)
				if ((I > 1 && I < R) || I == 4) move = -1;
				else move = -2;
			}
		} else {
			// B received, send next bit
			//~ cout << "SENDING NEXT BIT" << endl;
			R = I;
			C = J;
			bit++;
			if ((X & (1 << bit)) == 0) {
				// move horizontally
				if (J <= 2) move = -4;
				else move = -3;
			} else {
				// move vertically
				if (I <= 2) move = -2;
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
	//~ cout << "A MOVE " << move << endl;
	return move;
}
