
class Solution {
public:
    int networkDelayTime(vector<vector<int>>& times, int n, int k) {
        // Build adjacency list: {neighbor, edge weight}
        vector<vector<pair<int, int>>> adj(n + 1);

        for (auto &t : times) {
            int u = t[0];
            int v = t[1];
            int w = t[2];

            adj[u].push_back({v, w});
        }

        // Minimum distance from source k to every node
        vector<int> dist(n + 1, INT_MAX);
        dist[k] = 0;

        // Min heap storing {distance, node}
        priority_queue<
            pair<int, int>,
            vector<pair<int, int>>,
            greater<pair<int, int>>
        > pq;

        pq.push({0, k});

        // Dijkstra's Algorithm
        while (!pq.empty()) {
            auto [d, u] = pq.top();
            pq.pop();

            if (d > dist[u]) continue;

            for (auto &[v, w] : adj[u]) {
                if (d + w < dist[v]) {
                    dist[v] = d + w;
                    pq.push({dist[v], v});
                }
            }
        }

        int ans = 0;

        for (int i = 1; i <= n; i++) {
            if (dist[i] == INT_MAX) return -1;

            ans = max(ans, dist[i]);
        }

        return ans;
    }
};

/*
Intuition:
We need to find the minimum time required for a signal sent from
source node k to reach every other node.

Since the graph is directed and has non-negative edge weights,
we can use Dijkstra's Shortest Path Algorithm.

Approach:
1. Build an adjacency list where each node stores its outgoing
   neighbors along with the corresponding edge weights.

2. Maintain a dist array where dist[i] represents the minimum
   time required to reach node i from source k.
   Initially, all distances are INF except dist[k] = 0.

3. Use a min-heap (priority queue) to always process the node
   with the smallest known distance.

4. For every outgoing edge (u -> v) with weight w, perform
   relaxation:

   If dist[u] + w < dist[v], we have found a shorter path.
   Update dist[v] and push the updated distance into the heap.

5. Skip outdated heap entries because a node may have been
   inserted multiple times with different distances.

6. After Dijkstra finishes, traverse the dist array:
   - If any node is still unreachable (INF), return -1.
   - Otherwise, return the maximum distance.

Why maximum?
The problem asks when ALL nodes receive the signal.
Therefore, the answer is the arrival time of the last node,
which is the maximum among all shortest distances.

Time Complexity: O((V + E) * log V)
Space Complexity: O(V + E)
*/
