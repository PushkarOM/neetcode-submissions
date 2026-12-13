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

/*
Problem: Reconstruct Flight Path (LeetCode 332)
Algorithm: Hierholzer's Algorithm (Eulerian Path)

INTUITION:
- Airports are vertices and flight tickets are directed edges.
- We start at JFK and must use every ticket exactly once.
- This is a Directed Eulerian Path problem.

WHY NOT ORDINARY DFS?
- Simply visiting the lexicographically smallest neighbour can be
  problematic because a DFS branch may finish while unused tickets
  still exist elsewhere in the current route.
- Therefore, we cannot immediately add an airport to our answer
  when we first visit it.

KEY OBSERVATION:
- Add an airport to the itinerary only after all its outgoing
  unused tickets have been consumed.
- In other words, use POSTORDER DFS.
- This allows us to incorporate remaining edges into the route
  before finalising the position of an airport.

ALGORITHM:
1. Build a directed adjacency list from the tickets.
2. Sort every adjacency list in DESCENDING lexicographical order.
3. Use back() to obtain the smallest available destination.
4. Remove the selected edge using pop_back() so that every
   ticket is used exactly once.
5. Recursively explore the destination.
6. Once an airport has no outgoing edges left, append it
   to the itinerary.
7. Reverse the itinerary to obtain the correct flight order.

WHY DESCENDING SORT + BACK()?
- We need the lexicographically smallest valid itinerary.
- Sorting in descending order puts the smallest destination
  at the back.
- pop_back() takes O(1), unlike erasing from the front of a vector.

IMPORTANT:
- The DFS traversal order is NOT necessarily the final itinerary.
- The answer is constructed in reverse using postorder DFS.
- Reversing at the end gives the Eulerian path.
- This is Hierholzer's algorithm, not ordinary DFS.

COMPLEXITY:
Let E = number of tickets and V = number of airports.

Time:  O(E log E)
       Sorting adjacency lists costs O(E log E) overall.
       Each edge is traversed and removed exactly once.

Space: O(E + V)
       Adjacency list, recursion stack and itinerary.
*/

