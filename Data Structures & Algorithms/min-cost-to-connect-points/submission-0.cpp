class Solution {
public:
    int minCostConnectPoints(vector<vector<int>>& points) {
        int n = points.size();

        // Min-heap: {cost, node}
        // maintains the distance from curr picked node to all the ones conntected to it
        // also keep the shorted one, to be picked up top
        priority_queue<
            pair<int, int>,
            vector<pair<int, int>>,
            greater<pair<int, int>>
        > pq;

        vector<bool> visited(n, false);

        pq.push({0, 0});

        int totalCost = 0;
        int count = 0;

        while (!pq.empty() && count < n) {
            // picking out the shortest distance
            auto [cost, node] = pq.top();
            pq.pop();

            // Already included in MST
            if (visited[node]) continue;

            visited[node] = true;
            totalCost += cost;
            count++;

            // Explore all unvisited points, connected to this node, add their distances
            for (int i = 0; i < n; i++) {
                if (!visited[i]) {
                    int dist = abs(points[node][0] - points[i][0])
                             + abs(points[node][1] - points[i][1]);

                    pq.push({dist, i});
                }
            }
        }

        return totalCost;
    }
};

/*
Prim's Algorithm - Minimum Spanning Tree (MST)

We need to connect all points such that there is exactly one path
between every pair of points, while minimizing the total connection cost.

This is a Minimum Spanning Tree problem.

Observation:
- Treat every point as a vertex in a complete weighted graph.
- The edge weight between two points is their Manhattan distance.
- Instead of constructing an adjacency list, calculate distances on the fly.

Approach:
1. Start from node 0 with cost 0 and push it into a min-heap.
2. Extract the minimum-cost edge from the priority queue.
3. If the node is already visited, skip it to avoid cycles.
4. Otherwise, include the node in the MST and add its edge cost
   to the total answer.
5. Explore all unvisited nodes, calculate their Manhattan distances
   from the current node, and push these possible connections into
   the priority queue.
6. Repeat until all nodes are included in the MST.

The priority queue always gives us the cheapest available edge
connecting the existing MST to an unvisited node.

Complexity:
Time: O(N^2 * log(N)) due to at most O(N^2) heap insertions.
Space: O(N^2) for the priority queue in the worst case.

Note:
An optimized O(N^2) Prim's implementation using an array instead
of a priority queue is also possible.
*/