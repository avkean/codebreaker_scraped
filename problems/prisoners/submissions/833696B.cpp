#include "prisoner.h"

void prisoner(int N, int id) {
	int cur = openBox(id);
	while (cur != id){
		cur = openBox(cur);
	}
}
