#include<bits/stdc++.h>
using namespace std;

/// Merge K Sorted Arrays

/// Time Complexity - O(N * logk) where N = total number of elements and k = number of arrays (every element is pushed and popped once from a heap of size k)
/// Space Complexity - O(k) for the heap (plus O(N) for the output array)
class GNode {
public:
    int ele;
    int idx;
    int num;

    GNode(int ele, int idx, int num) {
        this->ele = ele;
        this->idx = idx;
        this->num = num;
    }
};

struct Compare_Values_K_Sorted {
    bool operator()(GNode obj1, GNode obj2) {
        return (obj1.ele > obj2.ele);
    }
};

vector<int> Merge_K_Sorted_Arrays(vector<vector<int>> arr, int n) {
    priority_queue<GNode, vector<GNode>, Compare_Values_K_Sorted> pq;
    vector<int> output;
    for (int i = 0; i < n; i++) {
        pq.push(GNode(arr[i][0], 0, i));
    }
    while (pq.size() != 0) {
        int ele = pq.top().ele;
        int idx = pq.top().idx;
        int num = pq.top().num;
        pq.pop();
        output.push_back(ele);
        int size = arr[num].size();
        if (idx != size - 1) {
            pq.push(GNode(arr[num][idx + 1], idx + 1, num));
        }
    }
}

/// Job Sequencing Problem 

/// Time Complexity - O(n * logn + n * d) where d = maximum deadline (sorting + for every job we scan back for a free slot, O(n * logn) if a DSU is used for the free slots)
/// Space Complexity - O(n + d) for the sorted jobs and the visited array
struct Job {
    int id;
    int dead;
    int profit;
};

vector<int> JobScheduling(Job arr[], int n) {
    vector<int> ans;
    int sum = 0;
    int count = 0;
    vector<pair<int, int>> pq;
    int limit = INT_MIN;
    for (int i = 0; i < n; i++) {
        int dead = arr[i].dead;
        int profit = arr[i].profit;
        pq.push_back(make_pair(profit, dead));
        limit = max(limit, dead);
    }
    sort(pq.begin(), pq.end(), greater<pair<int, int>>());
    vector<bool> visited(limit + 1, false);
    for (int i = 0; i < n; i++) {
        for (int j = pq[i].second; j>=1; j--) {
            if (visited[j] == false) {
                visited[j] = true;
                count++;
                sum = sum + pq[i].first;
                break;
            }
        }
    }
    ans.push_back(count);
    ans.push_back(sum);
    return ans;
}

/// Maximum Subsequence Score

/// Time Complexity - O(n * logn) (every element is pushed into and popped from a heap once)
/// Space Complexity - O(n) for the two heaps
long long maxScore(vector<int>& nums1, vector<int>& nums2, int k) {
    priority_queue<pair<int, int>> maxHeap;
    priority_queue<pair<int, int>, vector<pair<int, int>>, greater<pair<int, int>>> minHeap;

    for (int i = 0; i < nums1.size(); i++) {
        maxHeap.push({nums1[i], i});
    }

    long long sum = 0;
    while (!maxHeap.empty() && k > 0) {
        pair<int, int> top = maxHeap.top();
        sum += top.first;
        minHeap.push({nums2[top.second], top.second});
        maxHeap.pop();
        k--;
    }

    int minmul = minHeap.top().first;

    long long score = sum * minmul;
    long long ans = score;

    while (!maxHeap.empty()) {

        pair<int, int> mintop = minHeap.top();

        sum -= nums1[mintop.second];
        minHeap.pop();

        pair<int, int> maxtop = maxHeap.top();
        sum += maxtop.first;
        minHeap.push({nums2[maxtop.second], maxtop.second});
        maxHeap.pop();

        minmul = minHeap.top().first;

        score = sum * minmul;
        ans = max(ans, score);
    }
    return ans;
}

/// IPO (Maximum Capital After At Most K Projects)

/// Time Complexity - O(n * logn + k * logn) (sort projects + at most k heap pop operations, every project is pushed once)
/// Space Complexity - O(n) for the projects array and the heap
int findMaximizedCapital(int k, int initialCapital, vector<int>& profits, vector<int>& capital) {

    vector<pair<int, int>> projects;

    for (int i = 0; i < profits.size(); i++) {
        projects.push_back(make_pair(capital[i], profits[i]));
    }

    sort(projects.begin(), projects.end());

    priority_queue<int> maxHeap;
    int i = 0;

    for (int j = 0; j < k; j++) {

        while (i < profits.size() && projects[i].first <= initialCapital) {
            maxHeap.push(projects[i].second);
            i++;
        }

        if (maxHeap.empty()) {
            break;
        }

        initialCapital += maxHeap.top();
        maxHeap.pop();
    }

    return initialCapital;
}

/// Minimum Cost To Hire K Workers

/// Time Complexity - O(n * logn) (sort by wage/quality ratio + every worker is pushed into a heap of size k once)
/// Space Complexity - O(n) for the workers array (plus O(k) for the heap)
double mincostToHireWorkers(vector<int>& quality, vector<int>& wage, int k) {

    vector<pair<double, int>> workers;

    for (int i = 0; i < quality.size(); i++) {
        double ratio = (double)wage[i] / quality[i];
        workers.push_back(make_pair(ratio, quality[i]));
    }

    sort(workers.begin(), workers.end());

    priority_queue<int> maxHeap;
    int qualitySum = 0;
    double minCost = DBL_MAX;

    for (const auto& [ratio, q] : workers) {
        maxHeap.push(q);
        qualitySum += q;

        if (maxHeap.size() > k) {
            qualitySum -= maxHeap.top();
            maxHeap.pop();
        }

        if (maxHeap.size() == k) {
            minCost = min(minCost, qualitySum * ratio);
        }
    }

    return minCost;
}

/// Sliding Window Maximum (Using Priority Queue)

/// Time Complexity - O(n * logn) (lazy deletion keeps stale elements in the heap, so it can hold up to n elements)
/// Space Complexity - O(n) for the heap and the output array
vector<int> maxSlidingWindow(vector<int>& arr, int k) {
    vector<int> res;
    //if (k == 0) return result;
    priority_queue<pair<int, int>> pq;

    for (int i = 0; i < arr.size(); i++) {
        while (pq.size() != 0 && pq.top().second <= i - k) {
            pq.pop();
        }
        pq.push(make_pair(arr[i], i));
        if (i + 1 >= k) {
            res.push_back(pq.top().first);
        }
    }
    return res;
}

/// Single-Threaded CPU

/// Time Complexity - O(n * logn) (sort by enqueue time + every task is pushed into and popped from the heap once)
/// Space Complexity - O(n) for the sorted tasks and the heap
vector<int> getOrder(vector<vector<int>>& tasks) {
    vector<vector<int>> arr;
    for (int i = 0; i < tasks.size(); i++) {
        arr.push_back({tasks[i][0], tasks[i][1], i});
    }
    sort(arr.begin(), arr.end());

    priority_queue<pair<int, int>, vector<pair<int, int>>, greater<pair<int, int>>> pq;
    vector<int> ans;

    int idx = 0;
    long long time = arr[0][0];

    while (idx < tasks.size() && arr[idx][0] == time) {
        pq.push({arr[idx][1], arr[idx][2]});
        idx++;
    }

    while (pq.size() != 0) {
        time += pq.top().first;
        ans.push_back(pq.top().second);
        pq.pop();

        if (pq.size() == 0 && idx < tasks.size() && time < arr[idx][0]) {
            time = arr[idx][0];
        }
        while (idx < tasks.size() && time >= arr[idx][0]) {
            pq.push({arr[idx][1], arr[idx][2]});
            idx++;
        }
    }
    return ans;
}

/// Maximum Average Pass Ratio

/// Time Complexity - O((n + k) * logn) where n = number of classes and k = extra students (build the heap, then one pop and push per extra student)
/// Space Complexity - O(n) for the heap
double maxAverageRatio(vector<vector<int>>& classes, int extraStudents) {
    priority_queue<pair<double, int>> pq;
    for (int i = 0; i < classes.size(); i++) {
        double rate = (classes[i][0] * 1.0 + 1) / (classes[i][1] * 1.0 + 1) - (classes[i][0] * 1.0 / classes[i][1] * 1.0);
        pq.push(make_pair(rate, i));
    }

    for (int i = 0; i < extraStudents; i++) {
        int c = pq.top().second;
        pq.pop();
        classes[c][0]++, classes[c][1]++;
        double rate = (classes[c][0] * 1.0 + 1) / (classes[c][1] * 1.0 + 1) - (classes[c][0] * 1.0 / classes[c][1] * 1.0);
        pq.push(make_pair(rate, c));
    }

    double rate = 0;
    for (auto x : classes) {
        rate += x[0] * 1.0 / x[1] * 1.0;
    }
    rate /= classes.size();
    return rate;
}

/// The Number Of The Smallest Unoccupied Chair

/// Time Complexity - O(n * logn) (sort by arrival time + heap operations for every friend)
/// Space Complexity - O(n) for the two heaps
int smallestChair(vector<vector<int>>& arr, int target_idx) {
    priority_queue<pair<int, int>, vector<pair<int, int>>, greater<pair<int, int>>> busy;
    priority_queue<int, vector<int>, greater<int>> free;

    for (int i = 0; i < arr.size(); i++) {
        arr[i].push_back(i);
    }
    sort(arr.begin(), arr.end());
    int free_chair = 0;

    for (auto time : arr) {
        int in_time = time[0];
        int out_time = time[1];
        int idx = time[2];

        while (busy.size() != 0 && busy.top().first <= in_time) {
            free.push(busy.top().second);
            busy.pop();
        }

        if (free.size() == 0) {
            if (idx == target_idx) {
                return free_chair;
            }
            busy.push({out_time, free_chair});
            free_chair++;
        } else {
            int min_chair_num = free.top();
            free.pop();
            if (idx == target_idx) {
                return min_chair_num;
            }
            busy.push({out_time, min_chair_num});
        }
    }
    return -1;
}

/// Find K Pairs With Smallest Sums

/// Time Complexity - O(n * m * logk) where n and m = sizes of the two arrays (worst case when every pair is pushed into a heap of size k)
/// Space Complexity - O(k) for the heap (plus O(k) for the output)
vector<vector<int>> kSmallestPairs(vector<int>& arr1, vector<int>& arr2, int k) {
    priority_queue<pair<int, pair<int, int>>> q;

    for (int i = 0; i < arr1.size(); i++) {
        for (int j = 0; j < arr2.size(); j++) {
            int sum = arr1[i] + arr2[j];
            if (q.size() < k) {
                q.push(make_pair(sum, make_pair(arr1[i], arr2[j]) ) );
            } else if (q.top().first > sum) {
                q.pop();
                q.push(make_pair(sum, make_pair(arr1[i], arr2[j]) ) );
            } else {
                break;
            }
        }
    }

    vector<vector<int>> ans;
    while (q.size() != 0) {
        ans.push_back({q.top().second.first, q.top().second.second});
        q.pop();
    }
    return ans;
}

/// Minimum Rooms To Accommodate N Meetings

/// Time Complexity - O(n * logn) (sort by start time + every meeting is pushed into a heap once)
/// Space Complexity - O(n) for the heap
struct Compare_Ending_Time {
    bool operator()(pair<int, int> obj1, pair<int, int> obj2) {
        return (obj1.second > obj2.second);
    }
};

int Minimum_Rooms(vector<pair<int, int>> arr, int n) {
    sort(arr.begin(), arr.end());
    priority_queue<pair<int, int>, vector<pair<int, int>>, Compare_Ending_Time> pq;

    for (int i = 0; i < n; i++) {
        if (pq.size() == 0) {
            pq.push(arr[i]);
        } else if (pq.top().second <= arr[i].first) {
            pq.pop();
            pq.push(arr[i]);
        } else {
            pq.push(arr[i]);
        }
    }
    return pq.size();
}

/// Super Ugly Number

/// Time Complexity - O(n * logk) where k = number of primes (every ugly number needs a pop and a push on a heap of size k)
/// Space Complexity - O(n + k) for the dp array and the heap
class UNode {
public:
    int num;
    int pointer;
    int value;

    UNode(int num, int pointer, int value) {
        this->num = num;
        this->pointer = pointer;
        this->value = value;
    }
};

struct Compare_Values {
    bool operator()(UNode obj1, UNode obj2) {
        return (obj1.value > obj2.value);
    }
};

int Get_Super_Ugly_Number(int n, vector<int>& arr) {
    priority_queue<UNode, vector<UNode>, Compare_Values> pq;
    for (int p : arr) {
        pq.push(UNode(p, 1, p));            // p * dp[1]
    }

    vector<long long> dp(n + 1);
    dp[1] = 1;
    int i = 2;

    while (i <= n) {
        UNode top = pq.top();
        pq.pop();

        if (top.value != dp[i - 1]) {       // skip duplicates, e.g. 6 = 2*3 = 3*2
            dp[i] = top.value;
            i++;
        }

        int pointer = top.pointer + 1;      // this prime moves to the next ugly number
        pq.push(UNode(top.num, pointer, (long long)top.num * dp[pointer]));
    }
    return (int)dp[n];
}

/// Max Value Of Equation

/// Time Complexity - O(n * logn) (every point is pushed once, and popped at most once)
/// Space Complexity - O(n) for the heap
int findMaxValueOfEquation(vector<vector<int>>& points, int k) {
    // Stores {y_i - x_i, x_i}; largest (y_i - x_i) stays on top
    priority_queue<pair<int, int>> pq;
    int ans = INT_MIN;

    for (const auto& p : points) {
        int x = p[0], y = p[1];

        // 1. Discard points too far away to pair with current or future x
        while (!pq.empty() && x - pq.top().second > k) {
            pq.pop();
        }

        // 2. Pair with the best remaining previous point
        if (!pq.empty()) {
            ans = max(ans, pq.top().first + y + x);
        }

        // 3. Save current point for later points
        pq.push({y - x, x});
    }

    return ans;
}

/// Smallest Range Covering Elements From K Lists (Lists Of Different Sizes)

/// Time Complexity - O(N * logk) where N = total number of elements and k = number of lists (we stop as soon as any list is exhausted)
/// Space Complexity - O(k) for the heap
struct Node {
    int value;
    int row;
    int col;
};
struct compare {
    bool operator()(Node a, Node b) {
        return a.value > b.value;  // min-heap
    }
};

pair<int, int> smallestRange(vector<vector<int>> &nums) {
    int k = nums.size();
    priority_queue<Node, vector<Node>, Compare_Values> pq;
    int currentMax = INT_MIN;

    // Step 1: Push the first element of each list
    for (int i = 0; i < k; i++) {
        pq.push({nums[i][0], i, 0});
        currentMax = max(currentMax, nums[i][0]);
    }

    // Initial best range
    int rangeStart = 0, rangeEnd = INT_MAX;

    // Step 2: Process until any list runs out
    while (!pq.empty()) {
        Node curr = pq.top();
        pq.pop();

        int currentMin = curr.value;
        // Update best range if smaller
        if (currentMax - currentMin < rangeEnd - rangeStart) {
            rangeStart = currentMin;
            rangeEnd = currentMax;
        }

        // Move to next element in the same list
        if (curr.col + 1 < (int)nums[curr.row].size()) {
            int nextVal = nums[curr.row][curr.col + 1];
            pq.push({nextVal, curr.row, curr.col + 1});
            currentMax = max(currentMax, nextVal);
        } else {
            // One list exhausted — stop
            break;
        }
    }

    return {rangeStart, rangeEnd};
}

/// Course Schedule III

/// Time Complexity - O(n * logn) (sort by deadline + every course is pushed into and popped from the heap at most once)
/// Space Complexity - O(n) for the heap
static bool Compare_Deadlines(vector<int>& obj1, vector<int>& obj2) {
    return (obj1[1] < obj2[1]);
}

int scheduleCourse(vector<vector<int>>& courses) {
    sort(courses.begin(), courses.end(), Compare_Deadlines);
    priority_queue<int> pq;
    int spend_days = 0;

    for (auto course : courses) {
        int duration = course[0];
        int lastday = course[1];
        spend_days += duration;
        pq.push(duration);

        if (spend_days > lastday) {
            spend_days -= pq.top();
            pq.pop();
        }
    }
    return pq.size();
}

/// K Maximum Sum Combinations From Two Arrays

/// Time Complexity - O(n * logn + k * logk) (sort both arrays + k iterations on a heap holding at most 2k elements)
/// Space Complexity - O(k) for the heap and the visited set
vector<int> K_Maximum_Combinations(vector<int>& A, vector<int>& B, int n, int k) {
    sort(A.begin(), A.end());
    sort(B.begin(), B.end());

    vector<int> output;

    priority_queue<pair<int, pair<int, int>>> pq;
    set<pair<int, int>> st;

    pq.push(make_pair(A[n - 1] + B[n - 1], make_pair(n - 1, n - 1)));
    st.insert(make_pair(n - 1, n - 1));

    for (int count= 0; count < k; count++) {
        pair<int, pair<int, int>> temp = pq.top();
        pq.pop();

        output.push_back(temp.first);

        int i = temp.second.first;
        int j = temp.second.second;

        int sum = A[i - 1] + B[j];
        pair<int, int> temp1 = make_pair(i - 1, j);

        if (st.find(temp1) == st.end()) {
            pq.push(make_pair(sum, temp1));
            st.insert(temp1);
        }

        sum = A[i] + B[j - 1];
        temp1 = make_pair(i, j - 1);

        if (st.find(temp1) == st.end()) {
            pq.push(make_pair(sum, temp1));
            st.insert(temp1);
        }
    }
    return output;
}

/// Furthest Building You Can Reach

/// Time Complexity - O(n * logl) where l = number of ladders (the heap never holds more than l + 1 elements)
/// Space Complexity - O(l) for the heap
int furthestBuilding(vector<int>& heights, int bricks, int ladders) {
    priority_queue<int, vector<int>, greater<int>> pq;
    for (int i = 0; i < heights.size()-1; i++) {
        if (heights[i] < heights[i + 1]) {
            int diff = heights[i + 1] - heights[i];
            pq.push(diff);
            if (pq.size() > ladders) {
                bricks -= pq.top();
                pq.pop();
            }
            if (bricks < 0) {
                return i;
            }
        }
    }
    return heights.size() - 1;
}

/// Max Priority Queue (Implementation Using Max Heap)

/// Time Complexity - O(logn) for insert() and removeMax() (the element moves along one root-to-leaf path), O(n * logn) for n operations
/// Space Complexity - O(n) for the array that stores the heap
class PriorityQueue {
    vector<int> pq;

public:
    void insert(int data) {
        pq.push_back(data);
        int child = pq.size() - 1;

        while (child > 0) {
            int par = (child - 1) / 2;
            if (pq[par] < pq[child]) {
                swap(pq[par], pq[child]);
                child = par;
            } else {
                break;
            }
        }
    }

    int removeMax() {
        if (pq.empty()) {
            throw out_of_range("PriorityQueue is empty"); // requires <stdexcept>
        }

        int max_num = pq[0];
        pq[0] = pq.back();
        pq.pop_back();

        int par = 0;
        int size = pq.size();

        while (true) {
            int L_child = (2 * par) + 1;
            int R_child = (2 * par) + 2;
            int largest = par;

            if (L_child < size && pq[L_child] > pq[largest]) {
                largest = L_child;
            }
            if (R_child < size && pq[R_child] > pq[largest]) {
                largest = R_child;
            }

            if (largest == par) {
                break;
            }

            swap(pq[par], pq[largest]);
            par = largest;
        }

        return max_num;
    }
};

/// Minimum Operations To Form Subsequence With Target Sum

/// Time Complexity - O((n + s) * log(n + s)) where s = number of splits (each element can be split at most log(maxValue) times)
/// Space Complexity - O(n + s) for the heap
int minOperations(vector<int>& nums, int target) {
    priority_queue<int> pq;
    long long sum = 0;

    for (int num : nums) {
        pq.push(num);
        sum += num;
    }

    int operations = 0;

    while (target > 0) {
        if (pq.empty()) return -1;

        int top = pq.top();
        pq.pop();
        sum -= top;

        if (top <= target) {
            target -= top;
        } else if (sum < target) {
            pq.push(top / 2);
            pq.push(top / 2);
            sum += top;
            operations++;
        }
    }

    return operations;
}

/// Longest Happy String

/// Time Complexity - O(X) where X = length of the answer (the heap never holds more than 3 elements, so every heap operation is O(1))
/// Space Complexity - O(X) for the answer string
string longestDiverseString(int a, int b, int c) {
    priority_queue<pair<int, char>> pq;
    string ans = "";

    if (a > 0) {
        pq.push({a, 'a'});
    }
    if (b > 0) {
        pq.push({b, 'b'});
    }
    if (c > 0) {
        pq.push({c, 'c'});
    }

    while (pq.size() != 0) {
        auto top = pq.top();
        pq.pop();

        if (ans.size() > 1 && ans[ans.size() - 1] == top.second && ans[ans.size() - 2] == top.second) {
            if (pq.size() == 0) {
                break;
            }
            auto temp = pq.top();
            pq.pop();

            ans += temp.second;
            temp.first--;
            if (temp.first != 0) {
                pq.push({temp.first, temp.second});
            }
        } else {
            ans += top.second;
            top.first--;
        }
        if (top.first != 0) {
            pq.push({top.first, top.second});
        }
    }
    return ans;
}

/// Find Servers That Handled Most Number Of Requests

/// Time Complexity - O(n * logk + k) where n = number of requests and k = number of servers (set and heap hold at most k servers)
/// Space Complexity - O(k) for the set, the heap and the request counts
vector<int> busiestServers(int k, vector<int>& arrival, vector<int>& load) {
    vector<int> requestCount(k, 0);

    // Available servers (ordered)
    set<int> availableServers;
    for (int i = 0; i < k; i++) {
        availableServers.insert(i);
    }

    // Min-heap of {endTime, serverId}
    priority_queue<pair<int, int>, vector<pair<int, int>>, greater<pair<int, int>>> busyServers;

    for (int i = 0; i < arrival.size(); i++) {
        int currentTime = arrival[i];
        int loadTime = load[i];

        // Free servers whose work is done
        while (!busyServers.empty() && busyServers.top().first <= currentTime) {
            auto [endTime, serverId] = busyServers.top();
            busyServers.pop();
            availableServers.insert(serverId);
        }

        // Find server >= i % k
        int index = i % k;
        auto it = availableServers.lower_bound(index);

        // Assign if server exists
        if (it != availableServers.end()) {
            int serverId = *it;
            requestCount[serverId]++;
            availableServers.erase(it);
            busyServers.push({currentTime + loadTime, serverId});
        }
    }

    // Find max requests handled
    int maxRequests = 0;
    for (int cnt : requestCount) {
        maxRequests = max(maxRequests, cnt);
    }

    // Collect busiest servers
    vector<int> result;
    for (int i = 0; i < k; i++) {
        if (requestCount[i] == maxRequests) {
            result.push_back(i);
        }
    }

    return result;
}

/// Maximum Performance Of A Team

/// Time Complexity - O(n * logn) (sort by efficiency + every engineer is pushed into a heap of size k once)
/// Space Complexity - O(n) for the engineers array (plus O(k) for the heap)
int maxPerformance(int n, vector<int>& speed, vector<int>& efficiency, int k) {
    vector<pair<int, int>> engineers;
    for (int i = 0; i < n; i++) {
        engineers.push_back({efficiency[i], speed[i]});
    }

    // Sort engineers by efficiency descending
    sort(engineers.begin(), engineers.end(),
        [](const pair<int, int>& a, const pair<int, int>& b) {
            return a.first > b.first;
        });

    priority_queue<int, vector<int>, greater<int>> speedHeap;  // min-heap
    long long speedSum = 0;
    long long maxPerformance = 0;

    for (auto& eng : engineers) {
        int currEfficiency = eng.first;
        int currSpeed = eng.second;

        speedSum += currSpeed;
        speedHeap.push(currSpeed);

        if ((int)speedHeap.size() > k) {
            speedSum -= speedHeap.top();
            speedHeap.pop();
        }

        maxPerformance = max(maxPerformance, speedSum * currEfficiency);
    }

    return (int)(maxPerformance);
}

/// Maximum Number Of Points From Grid Queries

/// Time Complexity - O(n * m * log(n * m) + q * logq) where q = number of queries (every cell is pushed into the heap once + sorting the queries)
/// Space Complexity - O(n * m + q) for the heap, the visited grid and the result array
vector<int> maxPoints(vector<vector<int>>& grid, vector<int>& queries) {
    int n = grid.size();
    int m = grid[0].size();
    int dir[4][2] = {{1, 0}, {-1, 0}, {0, 1}, {0, -1}};

    vector<pair<int, int>> indexedQueries;

    for (int i = 0; i < queries.size(); i++) {
        indexedQueries.push_back({queries[i], i});
    }
    sort(indexedQueries.begin(), indexedQueries.end());

    priority_queue<pair<int, pair<int, int>>, vector<pair<int, pair<int, int>>>, greater<pair<int, pair<int, int>>>> pq;
    vector<vector<bool>> visited(n, vector<bool>(m, false));

    pq.push({grid[0][0], {0, 0}});
    visited[0][0] = true;

    int count = 0;
    vector<int> res(queries.size());

    for (auto [query, originalIndex] : indexedQueries) {
        while (!pq.empty() && pq.top().first < query) {
            auto curr = pq.top();
            pq.pop();

            int x = curr.second.first;
            int y = curr.second.second;

            count++;

            for (int i = 0; i < 4; i++) {
                int newX = x + dir[i][0];
                int newY = y + dir[i][1];

                if (newX >= 0 && newX < n && newY >= 0 && newY < m && !visited[newX][newY]) {
                    visited[newX][newY] = true;
                    pq.push({grid[newX][newY], {newX, newY}});
                }
            }
        }
        res[originalIndex] = count;
    }

    return res;
}

/// Two City Scheduling

/// Time Complexity - O(n * logn) (sorting by cost difference)
/// Space Complexity - O(1) extra space (the array is sorted in place)
int twoCitySchedCost(vector<vector<int>>& costs) {
    int n = costs.size() / 2;
    int total = 0;
    priority_queue<int, vector<int>, greater<int>> pq;   // min-heap of (a - b)

    for (auto& c : costs) {
        total += c[1];                // everyone goes to B first
        pq.push(c[0] - c[1]);         // extra cost (or saving) of moving to A
    }
    for (int i = 0; i < n; i++) {     // move the n cheapest people to A
        total += pq.top();
        pq.pop();
    }
    return total;
}

/// Minimum Difference In Sums After Removal Of Elements

/// Time Complexity - O(n * logn) where n = size of nums (two sweeps, every element is pushed into a heap of size n / 3 once)
/// Space Complexity - O(n) for the prefix and suffix sum arrays
long long minimumDifference(vector<int>& nums) {
    int n = nums.size() / 3;

    // Arrays to store the optimal sums at every possible split point
    vector<long long> left_min_sum(nums.size(), 0);
    vector<long long> right_max_sum(nums.size(), 0);

    // --- Step 1: Prefix Sweep (Left to Right) ---
    // Max-Heap to keep track of the 'n' smallest elements seen so far
    priority_queue<int> max_heap;
    long long current_left_sum = 0;

    for (int i = 0; i < 2 * n; i++) {
        max_heap.push(nums[i]);
        current_left_sum += nums[i];

        // If we have more than n elements, throw away the largest one
        if (max_heap.size() > n) {
            current_left_sum -= max_heap.top();
            max_heap.pop();
        }

        // Once we have at least n elements, record the optimal sum
        if (max_heap.size() == n) {
            left_min_sum[i] = current_left_sum;
        }
    }

    // --- Step 2: Suffix Sweep (Right to Left) ---
    // Min-Heap to keep track of the 'n' largest elements seen so far
    priority_queue<int, vector<int>, greater<int>> min_heap;
    long long current_right_sum = 0;

    for (int i = nums.size() - 1; i >= n; i--) {
        min_heap.push(nums[i]);
        current_right_sum += nums[i];

        // If we have more than n elements, throw away the smallest one
        if (min_heap.size() > n) {
            current_right_sum -= min_heap.top();
            min_heap.pop();
        }

        // Record the optimal sum
        if (min_heap.size() == n) {
            right_max_sum[i] = current_right_sum;
        }
    }

    // --- Step 3: Find the Optimal Boundary ---
    // We initialize with a massively large number to represent infinity
    long long min_diff = 1e18;

    // The boundary 'i' dictates the end of the left part.
    // It can range from n - 1 (the first possible valid left part)
    // to 2n - 1 (the last possible valid left part).
    for (int i = n - 1; i < 2 * n; i++) {
        long long current_diff = left_min_sum[i] - right_max_sum[i + 1];
        min_diff = min(min_diff, current_diff);
    }

    return min_diff;
}
