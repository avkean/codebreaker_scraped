#include "rarkids.h"
#include <bits/stdc++.h>
using namespace std;

//Subtask 1: Sorting (in descending order)
int subtask1(vector<vector<int> > grid) { //grid is 3x3
	if(grid[1][2]==1&&grid[1][1]==0)return 1;
	if(grid[1][0]==0&&grid[1][1]==1)return 0;
	return grid[1][1];
}

//Subtask 2: Unary addition of multiple numbers
int subtask2(vector<vector<int> > grid) { //grid is 3x3
	if(grid[1][2]==1&&grid[1][1]==0)return 1;
	else if(grid[1][1]==1&&grid[1][0]==0)return 0;
	else if(grid[1][2]==0&&grid[2][1]==1&&grid[1][1]==0&&grid[2][0]==1)return 1;
	else if(grid[0][2]==0&&grid[1][1]==1&&grid[0][1]==0&&grid[1][0]==1)return 0;
	return grid[1][1];
}

//Subtask 3: Binary subtraction of two numbers
int subtask3(vector<vector<int> > grid) { //grid is 3x3
	if(grid[1][1]==1&&grid[1][0]==2&&grid[1][2]==1)return 0;
	if(grid[1][1]==1&&grid[1][0]==1&&grid[1][2]==2)return 0;
	if(grid[1][2]==2&&grid[2][1]==1&&grid[2][0]==0&&grid[1][1]==0)return 1;
	if(grid[1][2]==2&&grid[1][1]==1&&grid[1][0]==0&&grid[0][1]==0)return 0;
	if(grid[1][0]==2&&grid[1][2]==1&&grid[1][1]==0&&grid[0][2]==0)return 1;

	return grid[1][1];
}

//Subtask 4: Binary addition of multiple numbers
int subtask4(vector<vector<int> > grid) { //grid is 3x5
	if(grid[1][3]==1&&grid[1][2]==0)return 1;
	if(grid[1][1]==0&&grid[1][2]==1)return 0;
	/*
	0 0
	1 1 

	1 0
	0 0
	*/
	if(grid[1][3]==0&&grid[1][2]==0&&grid[1][1]==2&&grid[2][3]==1&&grid[2][2]==1)return 1;
	if(grid[0][3]==0&&grid[0][2]==0&&grid[0][1]==2&&grid[1][3]==1&&grid[1][2]==1)return 0;
	if(grid[0][2]==0&&grid[0][1]==0&&grid[0][0]==2&&grid[1][2]==1&&grid[1][1]==1)return 0;
	/*
	1 0 0
	1 1 

	1 1
	0 0
	*/
	if(grid[1][3]==0&&grid[1][2]==0&&grid[1][1]==1&&grid[1][0]==2&&grid[2][1]==1&&grid[2][2]==1)return 1;
	if(grid[0][3]==0&&grid[0][2]==0&&grid[0][1]==1&&grid[0][0]==2&&grid[1][2]==1&&grid[1][1]==1)return 0;
	if(grid[0][4]==0&&grid[0][3]==0&&grid[0][1]==2&&grid[1][2]==1&&grid[1][3]==1)return 0;
	return grid[1][2];
}
int dx[4] = {0, 0, 1, -1}, dy[4] = {1, -1, 0, 0};

//Subtask 5: Maze
int subtask5(vector<vector<int> > grid) { //grid is 3x3
	if(grid[1][1]==0){
		int sum=0;
		for(int i=0; i<4; i++)
			if(grid[1+dx[i]][1+dy[i]]==2||grid[1+dx[i]][1+dy[i]]==1)sum++;
		if(sum>=3)return 1;
	}
	return grid[1][1];
}
