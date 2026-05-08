# Read 9x9 grid from input
grid = [list(map(int, input().split())) for _ in range(9)]

def is_valid_group(group):
    return sorted(group) == list(range(1, 10))

def is_valid_sudoku(grid):
    # Check rows
    for row in grid:
        if not is_valid_group(row):
            return False

    # Check columns
    for col in range(9):
        if not is_valid_group([grid[row][col] for row in range(9)]):
            return False

    # Check 3x3 boxes
    for box_row in range(0, 9, 3):
        for box_col in range(0, 9, 3):
            box = [grid[r][c]
                   for r in range(box_row, box_row + 3)
                   for c in range(box_col, box_col + 3)]
            if not is_valid_group(box):
                return False

    return True

# Final output
print("Yes" if is_valid_sudoku(grid) else "No")