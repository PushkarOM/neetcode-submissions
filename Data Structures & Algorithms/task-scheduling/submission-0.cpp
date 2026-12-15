
class Solution {
public:
    int leastInterval(vector<char>& tasks, int n) {

        vector<int> freq(26, 0);

        for(char c : tasks) {
            freq[c - 'A']++;
        }

        // {frequency, character}
        priority_queue<pair<int, char>> pq;

        for(int i = 0; i < 26; i++) {
            if(freq[i] > 0) {
                pq.push({freq[i], static_cast<char>('A' + i)});
            }
        }

        // {remaining_frequency, task, available_time}
        queue<tuple<int, char, int>> cooldown;

        int time = 0;

        while(!pq.empty() || !cooldown.empty()) {

            // Release tasks whose cooldown has expired
            if(!cooldown.empty() &&
               get<2>(cooldown.front()) == time) {

                auto [remaining, task, available] = cooldown.front();
                cooldown.pop();

                pq.push({remaining, task});
            }

            if(!pq.empty()) {

                auto [remaining, task] = pq.top();
                pq.pop();

                remaining--;

                if(remaining > 0) {
                    cooldown.push({
                        remaining,
                        task,
                        time + n + 1
                    });
                }
            }

            time++;
        }

        return time;
    }
};
