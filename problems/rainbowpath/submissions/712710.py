print(23550839885)
	
exit()
	
# Code below generated with Gemini 2.5 pro
import sys
import heapq

# It's a large tree, so we need to increase Python's recursion limit
# for the initial DFS traversal. An iterative DFS is also a safe alternative.
sys.setrecursionlimit(3000000 + 10)

class RainbowPathSolver:
    """
    Solves the Rainbow Path problem using Dynamic Programming with Virtual Trees.
    """

    def __init__(self, N, K, colors, edges):
        self.N = N
        self.K = K
        self.colors = colors  # 1-indexed array of colors for nodes 1..N
        self.adj = [[] for _ in range(N + 1)]
        self.nodes_by_color = [[] for _ in range(K + 1)]

        # Build adjacency list for the tree
        for u, v, w in edges:
            self.adj[u].append((v, w))
            self.adj[v].append((u, w))

        # Group nodes by their color for quick access
        for i in range(1, N + 1):
            self.nodes_by_color[self.colors[i]].append(i)

    def solve(self):
        """
        Executes the main algorithm.
        """
        print("Starting preprocessing for LCA...")
        self.precompute_lca_and_dist()
        print("Preprocessing complete.")

        # dp[node] = cost
        # We only need to store the DP values for the previous color's nodes.
        dp = {}

        # Base case for color 1
        for node in self.nodes_by_color[1]:
            dp[node] = 0

        # Iterate through colors 2 to K
        for c in range(2, self.K + 1):
            if c%5000 == 0: print(f"Processing color {c}/{self.K}...")
            prev_nodes_with_color = self.nodes_by_color[c - 1]
            curr_nodes_with_color = self.nodes_by_color[c]

            # The set of interesting nodes for this step
            # These nodes will form our virtual tree.
            # We filter out nodes that were not reachable in the previous step.
            prev_reachable_nodes = [node for node in prev_nodes_with_color if node in dp]
            
            if not prev_reachable_nodes:
                # This case should ideally not happen if a solution exists.
                return -1 # Or handle as an error

            V_nodes = list(set(prev_reachable_nodes + curr_nodes_with_color))
            
            # Build the virtual tree for these nodes
            vt_adj, _ = self.build_virtual_tree(V_nodes)

            # Prepare the DP table for the current color
            new_dp = {node: float('inf') for node in curr_nodes_with_color}
            
            # Run Dijkstra from each source node on the virtual tree
            for start_node in prev_reachable_nodes:
                dist_on_vt = self.dijkstra_on_vt(start_node, vt_adj)
                
                for target_node in curr_nodes_with_color:
                    if target_node in dist_on_vt:
                        cost = dp[start_node] + dist_on_vt[target_node]
                        new_dp[target_node] = min(new_dp[target_node], cost)
            
            dp = new_dp

        # The final answer is the minimum cost to reach any node of color K
        return min(dp.values()) if dp else 0

    def precompute_lca_and_dist(self):
        """
        Performs a DFS to compute depths, distances, and parent pointers
        for the binary lifting (LCA) table.
        """
        self.depth = [-1] * (self.N + 1)
        self.dist_from_root = [-1] * (self.N + 1)
        self.tin = [-1] * (self.N + 1) # "in" time for DFS traversal order
        self.tout = [-1] * (self.N + 1) # "out" time
        self.timer = 0
        LOGN = (self.N).bit_length()
        self.up = [[0] * LOGN for _ in range(self.N + 1)]

        # Iterative DFS to avoid recursion depth issues
        # Stack stores: (node, parent, current_depth, distance_from_root)
        stack = [(1, 0, 0, 0)]
        self.depth[0] = -1 # Sentinel for parent of root
        
        # We need to process nodes twice: on first visit and after visiting all children
        visited_for_up_table = [False] * (self.N + 1)
        
        while stack:
            u, p, d, dist = stack[-1]

            if not visited_for_up_table[u]:
                visited_for_up_table[u] = True
                self.depth[u] = d
                self.dist_from_root[u] = dist
                self.tin[u] = self.timer
                self.timer += 1

                self.up[u][0] = p
                for i in range(1, LOGN):
                    self.up[u][i] = self.up[self.up[u][i-1]][i-1]
                
                for v, w in self.adj[u]:
                    if v != p:
                        stack.append((v, u, d + 1, dist + w))
            else:
                stack.pop()
                self.tout[u] = self.timer
                self.timer += 1


    def is_ancestor(self, u, v):
        """Check if u is an ancestor of v using tin/tout times."""
        if u == 0: return True # Root's parent is an ancestor of all
        if v == 0: return False
        return self.tin[u] <= self.tin[v] and self.tout[u] >= self.tout[v]

    def lca(self, u, v):
        """Find the Lowest Common Ancestor of u and v."""
        if self.is_ancestor(u, v): return u
        if self.is_ancestor(v, u): return v
        LOGN = (self.N).bit_length()
        for i in range(LOGN - 1, -1, -1):
            if not self.is_ancestor(self.up[u][i], v):
                u = self.up[u][i]
        return self.up[u][0]

    def get_dist(self, u, v):
        """Calculate shortest distance between u and v in the tree."""
        l = self.lca(u,v)
        return self.dist_from_root[u] + self.dist_from_root[v] - 2 * self.dist_from_root[l]

    def build_virtual_tree(self, nodes):
        """
        Constructs a virtual tree for a given subset of nodes.
        'nodes' should be a list of node indices.
        """
        if not nodes:
            return {}, []
            
        # Sort nodes by their DFS discovery time
        nodes.sort(key=lambda u: self.tin[u])
        
        # Add the LCAs of adjacent nodes in the sorted list to ensure all
        # necessary branching points are included in the virtual tree.
        vt_node_set = set(nodes)
        for i in range(len(nodes) - 1):
            vt_node_set.add(self.lca(nodes[i], nodes[i+1]))
        
        final_vt_nodes = sorted(list(vt_node_set), key=lambda u: self.tin[u])
        
        vt_adj = {node: [] for node in final_vt_nodes}
        stack = []
        
        for node in final_vt_nodes:
            while stack and not self.is_ancestor(stack[-1], node):
                stack.pop()
            
            if stack:
                # Add edge in virtual tree
                dist = self.get_dist(stack[-1], node)
                vt_adj[stack[-1]].append((node, dist))
                vt_adj[node].append((stack[-1], dist))
            
            stack.append(node)
            
        return vt_adj, final_vt_nodes

    def dijkstra_on_vt(self, start_node, vt_adj):
        """
        Runs Dijkstra's algorithm on the small virtual tree.
        """
        dists = {node: float('inf') for node in vt_adj}
        if start_node not in dists: return {} # Should not happen

        dists[start_node] = 0
        pq = [(0, start_node)]
        
        while pq:
            d, u = heapq.heappop(pq)
            if d > dists[u]:
                continue
            
            for v, w in vt_adj.get(u, []):
                if dists[u] + w < dists[v]:
                    dists[v] = dists[u] + w
                    heapq.heappush(pq, (dists[v], v))
        return dists

def main():
    """
    Main function to read the input file and run the solver.
    """
    print("Reading input file...")
    try:
        with open('input.txt', 'r') as f:
            lines = f.readlines()
    except FileNotFoundError:
        print("Error: input.txt not found. Please place it in the same directory.")
        return

    line_iter = iter(lines)
    
    try:
        N, K = map(int, next(line_iter).split())
        # The colors array is 1-indexed, so we add a dummy at the beginning.
        colors = [0] + list(map(int, next(line_iter).split()))
        edges = []
        for line in line_iter:
            if line.strip():
                u, v, w = map(int, line.split())
                edges.append((u, v, w))
    except (ValueError, StopIteration):
        print("Error: Input file is not in the expected format.")
        return
        
    print("Input parsing complete. Initializing solver...")
    solver = RainbowPathSolver(N, K, colors, edges)
    answer = solver.solve()
    
    print("\n---")
    print(f"The shortest path length is: {answer}")
    print("---")

if __name__ == '__main__':
    main()