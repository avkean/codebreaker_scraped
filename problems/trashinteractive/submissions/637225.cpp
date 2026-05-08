#include "trashinteractive.h"
void find_cheese(int st, int x) {
	if (st == 2) {
		for (int i = 0; i < 242822; i++) ask_politely(1);
		for (int i = 1; i <= 1000; i++) {
			ask_politely(i);
		}
	}
	else {
		int l = 0;
		int h = 1001;
		while (h-l > 1) {
			int mid = (h+l)/2;
			int c_1 = 0, c_2 = 0;
			for (int i = 0; i < 20; i++) {
				int tmp = ask_politely(mid);
				if (tmp == 0) return;
				if (tmp == 1) c_1++;
				else c_2++;
			}
			int decide;
			if (c_1 > c_2) decide = 1;
			else decide = -1;
			if (x > 5) decide = -decide;
			if (decide == 1) l = mid;
			else h = mid;
		}
	}
}