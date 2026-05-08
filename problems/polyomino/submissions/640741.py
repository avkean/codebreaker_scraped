def solve():
    import sys
    data = sys.stdin.read().splitlines()
    # Remove any empty lines.
    lines = [line.rstrip("\n") for line in data if line.strip() != ""]
    if not lines:
        return
    # There are 3 polyominoes, each with 4 lines.
    n = len(lines) // 4
    pieces = []
    for i in range(n):
        grid = lines[i*4:(i+1)*4]
        coords = []
        for r in range(4):
            for c in range(4):
                if grid[r][c] == "#":
                    coords.append((r, c))
        # Normalize: shift the piece so that its smallest row and column become 0.
        if coords:
            min_r = min(x for x, y in coords)
            min_c = min(y for x, y in coords)
            norm = [(x - min_r, y - min_c) for x, y in coords]
        else:
            norm = []
        pieces.append(norm)
    
    # The total area must be 16 cells (since board is 4x4).
    total_area = sum(len(p) for p in pieces)
    if total_area != 16:
        sys.stdout.write("No")
        return
    
    board_size = 4

    # Normalize a shape: shift so that its minimum row and col are 0, and sort the coordinates.
    def normalize(coords):
        min_r = min(x for x, y in coords)
        min_c = min(y for x, y in coords)
        normed = sorted(((x - min_r, y - min_c) for x, y in coords))
        return tuple(normed)
    
    # Compute all unique rotations (0, 90, 180, 270) for a given piece.
    def rotations(coords):
        rots = set()
        current = tuple(coords)
        for _ in range(4):
            normed = normalize(current)
            rots.add(normed)
            # Rotate 90° clockwise: for a shape of height H,
            # each (r, c) becomes (c, H-1-r).
            H = max(x for x, y in current) + 1
            rotated = tuple((c, H - 1 - r) for (r, c) in current)
            current = rotated
        return list(rots)
    
    # For each piece, generate all placements (by translation) for every rotation.
    all_placements = []
    for piece in pieces:
        placements = set()
        if not piece:
            all_placements.append([])
            continue
        for shape in rotations(piece):
            # Compute the dimensions of the shape.
            shape_rows = [r for r, c in shape]
            shape_cols = [c for r, c in shape]
            h = max(shape_rows) + 1
            w = max(shape_cols) + 1
            # Translate the shape over the board.
            for r_off in range(board_size - h + 1):
                for c_off in range(board_size - w + 1):
                    placed = tuple(sorted(((r + r_off, c + c_off) for (r, c) in shape)))
                    placements.add(placed)
        all_placements.append(list(placements))
    
    # All board cells: 16 cells in a 4x4 grid.
    board_cells = {(r, c) for r in range(board_size) for c in range(board_size)}
    
    # Backtracking search: try to place each piece without overlapping.
    def backtrack(i, used):
        if i == len(all_placements):
            return used == board_cells
        for placement in all_placements[i]:
            placement_set = set(placement)
            if used & placement_set:
                continue
            new_used = used | placement_set
            if backtrack(i + 1, new_used):
                return True
        return False
    
    if backtrack(0, set()):
        sys.stdout.write("Yes")
    else:
        sys.stdout.write("No")


if __name__ == '__main__':
    solve()
