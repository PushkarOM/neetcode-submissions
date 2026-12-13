
class Solution {
public:
    unordered_map<string, vector<string>> adj;
    vector<string> itinerary;

    void dfs(string airport) {

        while (!adj[airport].empty()) {
            string next = adj[airport].back();
            adj[airport].pop_back();

            dfs(next);
        }

        // Add airport only after exhausting outgoing edges
        itinerary.push_back(airport);
    }

    vector<string> findItinerary(vector<vector<string>>& tickets) {
        // Build graph
        for (auto& ticket : tickets) {
            adj[ticket[0]].push_back(ticket[1]);
        }

        // Reverse sorting lets us use the smallest neighbour first
        for (auto& [airport, destinations] : adj) {
            sort(destinations.rbegin(), destinations.rend());
        }

        dfs("JFK");

        reverse(itinerary.begin(), itinerary.end());

        return itinerary;
    }
};

