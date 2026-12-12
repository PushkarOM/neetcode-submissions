class Solution {
public:
    int findCheapestPrice(int n, vector<vector<int>>& flights,
                          int src, int dst, int k) {

        vector<vector<pair<int, int>>> adj(n);

        for (auto& flight : flights) {
            int u = flight[0], v = flight[1], price = flight[2];
            adj[u].push_back({v, price});
        }

        // {cost, node, flights_taken}
        priority_queue<
            tuple<int, int, int>,
            vector<tuple<int, int, int>>,
            greater<tuple<int, int, int>>
        > pq;

        pq.push({0, src, 0});

        // Minimum cost to reach a node using a given number of flights
        vector<vector<int>> dist(n, vector<int>(k + 2, INT_MAX));
        dist[src][0] = 0;

        while (!pq.empty()) {
            auto [cost, node, stops] = pq.top();
            pq.pop();

            if (node == dst) return cost;

            if (stops == k + 1) continue;

            if (cost > dist[node][stops]) continue;

            for (auto [next, price] : adj[node]) {
                int newCost = cost + price;
                int newStops = stops + 1;

                if (newCost < dist[next][newStops]) {
                    dist[next][newStops] = newCost;
                    pq.push({newCost, next, newStops});
                }
            }
        }

        return -1;
    }
};