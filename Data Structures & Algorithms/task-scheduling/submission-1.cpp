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


/*
PROBLEM: Task Scheduler

APPROACH: Greedy + Max Heap + Cooldown Queue

INTUITION:
We want to execute the task with the highest remaining frequency
whenever possible.

Why?
A task with a high frequency needs to be distributed across the
timeline. Executing the most frequent tasks first helps prevent
unnecessary idle cycles later.

DATA STRUCTURES:

1. Max Heap (priority_queue<pair<int, char>>):
   Stores {remaining_frequency, task_character}.

   - Always gives us the task with the highest remaining frequency.
   - We execute one occurrence and decrease its frequency.
   - If occurrences remain, the task enters cooldown.

2. Cooldown Queue (queue<tuple<int, char, int>>):
   Stores {remaining_frequency, task_character, available_time}.

   - A task cannot be executed again until its cooldown expires.
   - Instead of immediately returning it to the max heap,
     we temporarily store it in this queue.
   - available_time = current_time + n + 1.

   Why n + 1?
   If a task executes at time t, the next execution must be
   separated by at least n CPU cycles.

   Therefore, it becomes available at t + n + 1.

ALGORITHM:

1. Count the frequency of every task.

2. Insert every task into the max heap as:
   {frequency, character}.

3. Initialize time = 0.

4. Continue while either the max heap or cooldown queue
   contains tasks:

   A. CHECK COOLDOWN:
      If the front task in the cooldown queue has
      available_time == current_time:
          - Remove it from the cooldown queue.
          - Push it back into the max heap.

   B. EXECUTE TASK:
      If the max heap is not empty:
          - Extract the task with the highest frequency.
          - Execute one occurrence.
          - Decrease its remaining frequency.

          If its frequency is still greater than zero:
              - Push it into the cooldown queue.
              - Set its available time to time + n + 1.

      Otherwise:
          - CPU remains idle during this cycle.

   C. INCREMENT TIME:
      time++.

5. Return time.

WHY IS A FIFO QUEUE SUFFICIENT?

Tasks enter the cooldown queue in increasing order of their
available times.

Since every executed task receives the same cooldown n,
a task executed earlier will always become available
earlier than or at the same time as a task executed later.

Therefore, the cooldown queue is already sorted by
available_time.

We only need to check its front element.

WHY WHILE (!pq.empty() || !cooldown.empty())?

Even if the max heap becomes empty, tasks might still be
waiting for their cooldown to expire.

We must continue processing until BOTH data structures
are empty.

TIME COMPLEXITY:
O(N log 26) = O(N)

- Counting frequencies: O(N)
- Heap operations: O(log 26) per task execution.
- Cooldown queue operations: O(1) per task execution.

SPACE COMPLEXITY:
O(26) = O(1)

- At most 26 distinct uppercase English characters
  can exist in the heap and cooldown queue.
*/
