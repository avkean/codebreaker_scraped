#include <cstdio>
#include <cstring>

constexpr int MAXN = 5000;
constexpr int dx[8] = {0, 0, 1, -1, 1, -1, 1, -1};
constexpr int dy[8] = {1, -1, 0, 0, 1, -1, -1, 1};

bool grid[MAXN][MAXN], visited[MAXN][MAXN], visited_hole[MAXN][MAXN];
int no_holes = 0, one_hole = 0, two_holes = 0;
int rows, cols;

void flood_fill_hole(int i, int j) {
    if (i < 0 || j < 0 || i > rows + 1 || j > cols + 1 || visited_hole[i][j] || grid[i][j]) 
        return;
    visited_hole[i][j] = true;
    for (int k = 0; k < 8; ++k) 
        flood_fill_hole(i + dx[k], j + dy[k]);
}

void flood_fill_shape(int i, int j, int& num_holes) {
    if (i < 0 || j < 0 || i > rows + 1 || j > cols + 1 || visited[i][j]) 
        return;
    
    if (!grid[i][j]) {
        if (!visited_hole[i][j]) {
            flood_fill_hole(i, j);
            ++num_holes;
        }
        return;
    }
    
    visited[i][j] = true;
    for (int k = 0; k < 4; ++k) 
        flood_fill_shape(i + dx[k], j + dy[k], num_holes);
}

void count_shapes(int i, int j) {
    int num_holes = 0;
    flood_fill_shape(i, j, num_holes);

    if (num_holes == 0) 
        ++no_holes;
    else if (num_holes == 1) 
        ++one_hole;
    else if (num_holes == 2) 
        ++two_holes;
}

int main() {
    scanf("%d %d", &rows, &cols);
    
    for (int i = 1; i <= rows; ++i) {
        char row[MAXN];
        scanf("%s", row);
        for (int j = 1; j <= cols; ++j) 
            grid[i][j] = row[j - 1] - '0';
    }
    
    flood_fill_hole(0, 0);
    
    for (int i = 1; i <= rows; ++i) {
        for (int j = 1; j <= cols; ++j) {
            if (grid[i][j] && !visited[i][j]) {
                count_shapes(i, j);
            }
        }
    }

    printf("%d %d %d\n", two_holes, no_holes - one_hole, one_hole);
    return 0;
}
