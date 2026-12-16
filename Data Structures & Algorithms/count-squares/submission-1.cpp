class CountSquares {
private:
    unordered_map<int, int> freq;

    int key(int x, int y) {
        return x * 1001 + y;
    }

    int getFreq(int x, int y) {
        auto it = freq.find(key(x, y));
        return it == freq.end() ? 0 : it->second;
    }

public:
    CountSquares() {}

    void add(vector<int> point) {
        freq[key(point[0], point[1])]++;
    }

    int count(vector<int> point) {
        int x = point[0];
        int y = point[1];

        int ans = 0;

        for (auto& [k, f] : freq) {
            int x2 = k / 1001;
            int y2 = k % 1001;

            if (y2 != y || x2 == x) continue;

            int d = abs(x2 - x);

            // Above
            ans += f * getFreq(x, y + d) * getFreq(x2, y + d);

            // Below
            ans += f * getFreq(x, y - d) * getFreq(x2, y - d);
        }

        return ans;
    }
};