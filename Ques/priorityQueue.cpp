#include<bits/stdc++.h>
using namespace std;

/// Merge K Sorted Array

/// Space Complexity - O(k)
/// Time complexity - O(N * log(k)) where N is total number of elements
class GNode
{
    public:
    int ele;
    int idx;
    int num;

    GNode(int ele, int idx, int num)
    {
        this->ele = ele;
        this->idx = idx;
        this->num = num;
    }
};

struct Compare_Values_K_Sorted
{
    bool operator()(GNode obj1, GNode obj2)
    {
        return (obj1.ele > obj2.ele);
    }
};

vector<int> Merge_K_Sorted_Arrays(vector<vector<int>> arr, int n)
{
    priority_queue<GNode, vector<GNode>, Compare_Values_K_Sorted> pq;
    vector<int> output;
    for(int i=0; i<n; i++)
    {
        pq.push(GNode(arr[i][0], 0, i));
    }
    while(pq.size() != 0)
    {
        int ele = pq.top().ele;
        int idx = pq.top().idx;
        int num = pq.top().num;
        pq.pop();
        output.push_back(ele);
        int size = arr[num].size();
        if(idx != size - 1)
        {
            pq.push(GNode(arr[num][idx + 1], idx + 1, num));
        }
    }
}

/// Job Scheduling Problem

/// Space Complexity - O(n)
/// Time complexity - O(nlogn)
struct Job
{
    int id;  
    int dead;  
    int profit; 
};

vector<int> JobScheduling(Job arr[], int n)
{
    vector<int> ans;
    int sum = 0;
    int count = 0;
    vector<pair<int,int>> pq;
    int limit = INT_MIN;
    for(int i=0; i<n; i++)
    {
        int dead = arr[i].dead;
        int profit = arr[i].profit;
        pq.push_back(make_pair(profit, dead));
        limit = max(limit, dead);
    }
    sort(pq.begin(), pq.end(), greater<pair<int,int>>());
    vector<bool> visited(limit + 1, false);
    for(int i=0; i<n; i++)
    {
        for(int j=pq[i].second; j>=1; j--)
        {
            if(visited[j] == false)
            {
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

/// Space Complexity - O(n)
/// Time complexity - O(nlogn)
long long maxScore(vector<int>& nums1, vector<int>& nums2, int k) 
{
    priority_queue<pair<int,int>> maxHeap;
    priority_queue<pair<int,int>, vector<pair<int,int>>, greater<pair<int,int>>> minHeap;
        
    for(int i=0; i<nums1.size(); i++) 
    {
        maxHeap.push({nums1[i], i});
    }
        
    long long sum = 0;
    while(!maxHeap.empty() && k > 0) 
    {
        pair<int,int> top = maxHeap.top();
        sum += top.first;
        minHeap.push({nums2[top.second], top.second});
        maxHeap.pop();
        k--;
    }

    int minmul = minHeap.top().first;

    long long score = sum * minmul;
    long long ans = score;
         
    while(!maxHeap.empty()) {
           
        pair<int,int> mintop = minHeap.top();

        sum -= nums1[mintop.second];
        minHeap.pop();

        pair<int,int> maxtop=maxHeap.top();
        sum+=maxtop.first;
        minHeap.push({nums2[maxtop.second],maxtop.second});
        maxHeap.pop();

        minmul=minHeap.top().first;
          
        score = sum * minmul;
        ans=max(ans, score);
    }
    return ans;
}


/// IPO

/// Space Complexity - O(n)
/// Time complexity - O(nlogn + klogk + klogn)
int findMaximizedCapital(int k, int initialCapital, vector<int>& profits, vector<int>& capital) {
       
    vector<pair<int, int>> projects;

    for (int i=0; i<profits.size(); i++) {
        projects.push_back(make_pair(capital[i], profits[i]));
    }

    sort(projects.begin(), projects.end());

    priority_queue<int> maxHeap;
    int i = 0;

    for (int j=0; j<k; j++) {
            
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

/// Minimum Cost to Hire K Workers

/// Space Complexity - O(n)
/// Time complexity - O(nlogn)
double mincostToHireWorkers(vector<int>& quality, vector<int>& wage, int k) {
    
    vector<pair<double, int>> workers;

    for (int i=0; i<quality.size(); i++) {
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

/// Sliding Window Maximum

/// Space Complexity - O(n)
/// Time complexity - O(nlogn)
vector<int> maxSlidingWindow(vector<int>& arr, int k) 
{
    vector<int> res;
    //if (k == 0) return result;
    priority_queue<pair<int, int>> pq;

    for(int i = 0; i < arr.size(); i++) 
    {
        while(pq.size() != 0 && pq.top().second <= i - k)
        {
            pq.pop();
        }
        pq.push(make_pair(arr[i], i));
        if(i + 1 >= k)
        {
            res.push_back(pq.top().first);
        }
    }
    return res; 
}

/// Single-Threaded CPU

/// Space Complexity - O(n)
/// Time Complexity - O(nlogn) 
vector<int> getOrder(vector<vector<int>>& tasks)
{
    vector<vector<int>> arr;
    for(int i=0; i<tasks.size(); i++)
    {
        arr.push_back({tasks[i][0], tasks[i][1], i});
    }
    sort(arr.begin(), arr.end());

    priority_queue<pair<int,int>, vector<pair<int,int>>, greater<pair<int,int>>> pq;
    vector<int> ans;

    int idx = 0;
    long long time = arr[0][0];

    while(idx < tasks.size() && arr[idx][0] == time)
    {
        pq.push({arr[idx][1], arr[idx][2]});
        idx++;
    }

    while(pq.size() != 0)
    {
        time += pq.top().first;
        ans.push_back(pq.top().second);
        pq.pop();

        if(pq.size() == 0 && idx < tasks.size() && time < arr[idx][0])
        {
            time = arr[idx][0];
        }
        while(idx < tasks.size() && time >= arr[idx][0])
        {
            pq.push({arr[idx][1], arr[idx][2]});
            idx++;
        }
    }
    return ans;
}

/// Maximum Average Pass Ratio

/// Space Complexity - O(n)
/// Time Complexity - O(klogn + nlogn) k = extra students
double maxAverageRatio(vector<vector<int>>& classes, int extraStudents)
{
	priority_queue<pair<double, int>> pq;
	for(int i=0; i<classes.size(); i++)
    {
		double rate = (classes[i][0] * 1.0 + 1) / (classes[i][1] * 1.0 + 1) - (classes[i][0] * 1.0 / classes[i][1] * 1.0);
		pq.push(make_pair(rate, i));
	}

	for(int i = 0; i < extraStudents; i++)
    {
		int c = pq.top().second;
        pq.pop();
		classes[c][0]++, classes[c][1]++;
        double rate = (classes[c][0] * 1.0 + 1) / (classes[c][1] * 1.0 + 1) - (classes[c][0] * 1.0 / classes[c][1] * 1.0);
		pq.push(make_pair(rate, c));
	}

	double rate = 0;
	for(auto x : classes)
    {
		rate += x[0] * 1.0 / x[1] * 1.0;
	}
	rate /= classes.size();
	return rate;
}

/// The number of smallest unoccupied chair

/// Space Complexity - O(n)
/// Time Complexity - O(nlogn)
int smallestChair(vector<vector<int>>& arr, int target_idx)
{
    priority_queue<pair<int, int>, vector<pair<int, int>>, greater<pair<int, int>>> busy;
    priority_queue<int, vector<int>, greater<int>> free; 

    for(int i=0; i<arr.size(); i++)
    {
        arr[i].push_back(i);
    }                 
    sort(arr.begin(), arr.end());
    int free_chair = 0;

    for(auto time : arr)
    {
        int in_time = time[0];                      
        int out_time = time[1]; 
        int idx = time[2];                           
            
        while(busy.size() != 0 && busy.top().first <= in_time)
        {       
            free.push(busy.top().second);
            busy.pop();
        }
			
        if(free.size() == 0)
        {    
            if(idx == target_idx)
            {
                return free_chair;
            }   
            busy.push({out_time, free_chair});
            free_chair++;
        }
        else
        {
            int min_chair_num = free.top();
            free.pop();
            if(idx == target_idx)
            {
                return min_chair_num;
            } 
            busy.push({out_time, min_chair_num});
        }     
    }
    return -1;
}

/// Find K Pairs with Smallest Sums

/// Space Complexity - O(1)
/// Time Complexity - O(n^2 + klogk)
vector<vector<int>> kSmallestPairs(vector<int>& arr1, vector<int>& arr2, int k)
{
    priority_queue<pair<int,pair<int,int>>> q;

    for(int i=0; i<arr1.size(); i++)
    {
        for(int j=0; j<arr2.size(); j++)
        {
            int sum = arr1[i] + arr2[j];
            if(q.size() < k)
            {
                q.push(make_pair(sum, make_pair(arr1[i], arr2[j]) ) );
            }
            else if(q.top().first > sum)
            {
                q.pop();
                q.push(make_pair(sum, make_pair(arr1[i], arr2[j]) ) );
            }
            else
            {
                break;
            }
        }
    }

    vector<vector<int>> ans;
    while(q.size() != 0)
    {
        ans.push_back({q.top().second.first, q.top().second.second});
        q.pop();
    }
    return ans;
}

/// Minimum Rooms To Accommodate N Meetings

/// Space Complexity - O(n)
/// Time Complexity - O(nlogn)
struct Compare_Ending_Time
{
    bool operator()(pair<int,int> obj1, pair<int,int> obj2)
    {
        return (obj1.second > obj2.second);
    }
};

int Minimum_Rooms(vector<pair<int,int>> arr, int n)
{
    sort(arr.begin(), arr.end());
    priority_queue<pair<int,int>, vector<pair<int,int>>, Compare_Ending_Time> pq;

    for(int i=0; i<n; i++)
    {
        if(pq.size() == 0)
        {
            pq.push(arr[i]);
        }
        else if(pq.top().second <= arr[i].first)
        {
            pq.pop();
            pq.push(arr[i]);
        }
        else
        {
            pq.push(arr[i]);
        }
    }
    return pq.size();
}


/// Super Ugly Numbers

/// Space Complexity - O(n)
/// Time Complexity - O(nlogn + nlogn)
class UNode
{
    public:
    int num;
    int pointer;
    int value;

    UNode(int num, int pointer, int value)
    {
        this->num = num;
        this->pointer = pointer;
        this->value = value;
    }
};

struct Compare_Values
{
    bool operator()(UNode obj1, UNode obj2)
    {
        return (obj1.value > obj2.value);
    }
};

int Get_Super_Ugly_Number(int n, vector<int>& arr)
{
    priority_queue<UNode, vector<UNode>, Compare_Values> pq;
    int size = arr.size();
    for(int i=0; i<size; i++)
    {
        pq.push(UNode(arr[i], 1, arr[i]));
    }
    int dp[n + 1];
    dp[1] = 1;
    int i = 2;
    while(i <= n)
    {
        int num = pq.top().num;
        int pointer = pq.top().pointer;
        int value = pq.top().value;
        if(num != dp[i - 1])
        {
            dp[i] = value;
            i++;
        }
        pointer++;
        value = num * dp[pointer];
        pq.pop();
        pq.push(UNode(num, pointer, value));
    }
    return arr[n];
}

/// Max Value of Equation

/// Space Complexity - O(1)
/// Time Complexity - O(nlogn) 
int findMaxValueOfEquation(vector<vector<int>>& points, int k)
{
    int ans = INT_MIN;
    int n = points.size();
    priority_queue<pair<int, int>> pq;

    for(int i=0; i<n; i++)
    {
        while(pq.size() != 0 && (points[i][0] - pq.top().second) > k)
        {
            pq.pop();
        }
        if(pq.size() != 0)
        {
            ans = max(ans, points[i][0] + points[i][1] + pq.top().first);
        }
        pq.push({points[i][1] - points[i][0], points[i][0]});
    }
    return ans;
}

/// Smallest range in K lists (Size is different)

/// Space Complexity - O(k) k = number of arrays
/// Time Complexity - O(nlogk) n = size of smallest array
struct Node {
    int value;
    int row;
    int col;
};

struct compare {
    bool operator()(Node a, Node b) {
        return a.value > b.value; // min-heap
    }
};

pair<int, int> smallestRange(vector<vector<int>> &nums) 
{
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

/// Course Schedule 3

/// Space Complexity - O(n)
/// Time Complexity - O(nlogn)
static bool Compare_Deadlines(vector<int>& obj1, vector<int>& obj2)
{
    return (obj1[1] < obj2[1]);
}

int scheduleCourse(vector<vector<int>>& courses)
{
    sort(courses.begin(), courses.end(), Compare_Deadlines);
    priority_queue<int> pq;
    int spend_days = 0;

    for(auto course : courses)
    {
        int duration = course[0];
        int lastday = course[1];
        spend_days += duration;
        pq.push(duration);

        if(spend_days > lastday)
        {
            spend_days -= pq.top();
            pq.pop();
        }
    }
    return pq.size();
}

/// K maximum sum combinations from two arrays

/// Space Complexity - O(k)
/// Time Complexity - O(nlogn) 
vector<int> K_Maximum_Combinations(vector<int>& A, vector<int>& B, int n, int k)
{
    sort(A.begin(), A.end());
    sort(B.begin(), B.end());

    vector<int> output;

    priority_queue<pair<int,pair<int,int>>> pq;
    set<pair<int,int>> st;

    pq.push(make_pair(A[n - 1] + B[n - 1], make_pair(n - 1, n - 1)));
    st.insert(make_pair(n - 1, n - 1));

    for(int count= 0; count<k; count++)
    {
        pair<int, pair<int,int>> temp = pq.top();
        pq.pop();

        output.push_back(temp.first);

        int i = temp.second.first;
        int j = temp.second.second;

        int sum = A[i - 1] + B[j];
        pair<int, int> temp1 = make_pair(i - 1, j);

        if(st.find(temp1) == st.end())
        {
            pq.push(make_pair(sum, temp1));
            st.insert(temp1);
        }

        sum = A[i] + B[j - 1];
        temp1 = make_pair(i, j - 1);

        if(st.find(temp1) == st.end())
        {
            pq.push(make_pair(sum, temp1));
            st.insert(temp1);
        }
    }
    return output;
}

/// Advantage Shuffle

/// Space Complexity - O(n)
/// Time Complexity - O(nlogn) 
vector<int> advantageCount(vector<int>& arr1, vector<int>& arr2)
{
    sort(arr1.begin(), arr1.end());
    priority_queue<pair<int,int>, vector<pair<int,int>>, greater<pair<int,int>>> pq;

    for(int i=0; i<arr2.size(); i++)
    {
        pq.push(make_pair(arr2[i], i));
    }

    queue<int> q;
    vector<int> res(arr1.size(), -1);

    for(int i=0; i<arr1.size(); i++)
    {
        int ele = pq.top().first;
        int j = pq.top().second;
        if(arr1[i] > ele)
        {
            res[j] = arr1[i];
        }
        else
        {
            q.push(arr1[i]);
        }
    }
    for(int i=0; i<arr1.size(); i++)
    {
        if(res[i] == -1)
        {
            res[i] = q.front();
            q.pop();
        }
    }

    return res;
}

/// Furthest Building You Can Reach

/// Space Complexity - O(n)
/// Time Complexity - O(nlogn) 
int furthestBuilding(vector<int>& heights, int bricks, int ladders)
{
    priority_queue<int, vector<int>, greater<int>> pq;
    for(int i=0; i<heights.size()-1; i++)
    {
        if(heights[i] < heights[i + 1])
        {
            int diff = heights[i + 1] - heights[i];
            pq.push(diff);
            if(pq.size() > ladders)
            {
                bricks -= pq.top();
                pq.pop();
            }
            if(bricks < 0)
            {
                return i;
            }
        }
    }
    return heights.size() - 1;
}

/// Max Priority Queue

/// Space Complexity - O(n) 
/// Time Complexity - O(nlogn)
class PriorityQueue
{
	vector<int> pq;
    public:

    void insert(int data)
    {
        pq.push_back(data);
        int child = pq.size() - 1;
        int par = (child - 1) / 2;
        int temp = 0;
        while(par >= 0)
        {
            if(pq[par] < pq[child])
            {
                swap(pq[par], pq[child]);
            }
            else
            {
                break;
            }
            child = par;
            par = (child - 1) / 2;
        }
    }

    int removeMax()
    {
        int max_num = pq[0];
        swap(pq[0], pq[pq.size() - 1]);
        pq.pop_back();

        int par = 0;
        int L_child = (2 * par) + 1;
        int R_child= (2 * par) + 2;

        int size = pq.size();

        while(L_child < size && R_child < size)
        {
            if(pq[par] > pq[L_child] && pq[par] > pq[R_child])
            {
                break;
            }
            else if(pq[L_child] > pq[R_child])
            {
                swap(pq[L_child], pq[par]);
                par = L_child;
            }
            else
            {
                swap(pq[R_child], pq[par]);
                par = R_child;
            }
            R_child = (2 * par) + 1;
            L_child = (2 * par) + 2;
        }
        return max_num;
    }
};

/// Minimum Operations to Form Subsequence With Target Sum

/// Space Complexity - O(n) 
/// Time Complexity - O(nlogn) 
public int minOperations(List<Integer> nums, int target) 
{
    PriorityQueue<Integer> pq = new PriorityQueue<>(Collections.reverseOrder());
    long sum = 0;

    for (int num : nums)
    {
        pq.offer(num);
        sum += num;
    }

    int operations = 0;

    while (target > 0) 
    {
        if (pq.isEmpty()) return -1;

        int top = pq.poll();
        sum -= top;

        if (top <= target) 
        {
            target -= top;
        } 
        else if (top > target && sum < target) 
        {
            pq.offer(top / 2);
            pq.offer(top / 2);
            sum += top; 
            operations++;
        }
    }

    return operations;
}

/// Longest Happy String

/// Space Complexity - O(X) 
/// Time Complexity - O(XlogX) X = len of ans
string longestDiverseString(int a, int b, int c)
{
    priority_queue<pair<int, char>> pq;
    string ans = "";

    if(a > 0)
    {
        pq.push({a, 'a'});
    }
    if(b > 0)
    {
        pq.push({b, 'b'});
    }
    if(c > 0)
    {
        pq.push({c, 'c'});
    }

    while(pq.size() != 0)
    {
        auto top = pq.top();
        pq.pop();

		if(ans.size() > 1 && ans[ans.size() - 1] == top.second && ans[ans.size() - 2] == top.second)
        {
			if(pq.size() == 0)
            {
                break;
            }
			auto temp = pq.top();
            pq.pop();

            ans += temp.second;
            temp.first--;
            if(temp.first != 0)
            {
                pq.push({temp.first, temp.second});
            }
        }
		else
        {
			ans += top.second;
            top.first--;
		}
        if(top.first != 0)
        {
            pq.push({top.first, top.second});
        }
    }
    return ans;
}

/// Find Servers That Handled Most Number of Requests

/// Space Complexity - O(k + n) k = number of servers 
/// Time Complexity - O(n * (logk + logn))
vector<int> busiestServers(int k, vector<int>& arrival, vector<int>& load) 
{
    vector<int> requestCount(k, 0);

    // Available servers (ordered)
    set<int> availableServers;
    for (int i = 0; i < k; i++) 
    {
        availableServers.insert(i);
    }

    // Min-heap of {endTime, serverId}
    priority_queue<pair<int,int>, vector<pair<int,int>>, greater<>> busyServers;

    for (int i = 0; i < arrival.size(); i++) 
    {
        int currentTime = arrival[i];
        int loadTime = load[i];

        // Free servers whose work is done
        while (!busyServers.empty() && busyServers.top().first <= currentTime) 
        {
            auto [endTime, serverId] = busyServers.top();
            busyServers.pop();
            availableServers.insert(serverId);
        }

        // Find server >= i % k
        int index = i % k;
        auto it = availableServers.lower_bound(index);

        // Assign if server exists
        if (it != availableServers.end()) 
        {
            int serverId = *it;
            requestCount[serverId]++;
            availableServers.erase(it);
            busyServers.push({currentTime + loadTime, serverId});
        }
    }

    // Find max requests handled
    int maxRequests = 0;
    for (int cnt : requestCount) 
    {
        maxRequests = max(maxRequests, cnt);
    }

    // Collect busiest servers
    vector<int> result;
    for (int i = 0; i < k; i++) 
    {
        if (requestCount[i] == maxRequests) 
        {
            result.push_back(i);
        }
    }

    return result;
}

/// Maximum Performance of a Team 

/// Space Complexity - O(n * 2) 
/// Time Complexity - O(nlogn)  
int maxPerformance(int n, vector<int>& speed, vector<int>& efficiency, int k) 
{
    vector<pair<int, int>> engineers;
    for (int i = 0; i < n; i++) 
    {
        engineers.push_back({efficiency[i], speed[i]});
    }

    // Sort engineers by efficiency descending
    sort(engineers.begin(), engineers.end(),
            [](const pair<int,int>& a, const pair<int,int>& b) {
                return a.first > b.first;
            });

    priority_queue<int, vector<int>, greater<int>> speedHeap; // min-heap
    long long speedSum = 0;
    long long maxPerformance = 0;

    for (auto& eng : engineers) 
    {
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

/// Maximum Number of Points From Grid Queries

/// Space Complexity - O(n * m) 
/// Time Complexity - O((n * m)log(n * m))
vector<int> maxPoints(vector<vector<int>>& grid, vector<int>& queries) 
{
    int n = grid.size();
    int m = grid[0].size();
    
    vector<pair<int, int>> indexedQueries;  

    for (int i = 0; i < queries.size(); i++) 
    {
        indexedQueries.push_back({queries[i], i});
    }
    sort(indexedQueries.begin(), indexedQueries.end()); 

    priority_queue<pair<int, pair<int, int>>, vector<pair<int, pair<int, int>>>, greater<pair<int, pair<int, int>>>> pq; 
    vector<vector<bool>> visited(n, vector<bool>(m, false));  

    pq.push({grid[0][0], {0, 0}});
    visited[0][0] = true;

    int count = 0; 
    unordered_map<int, int> queryResults; 

    for (auto [query, originalIndex] : indexedQueries) 
    {
        while (!pq.empty() && pq.top().first < query)
        {
            auto curr = pq.top();
            pq.pop();

            int val = curr.first;
            int x = curr.second.first;
            int y = curr.second.second;

            count++;

            for (int i = 0; i < 4; i++)
            {
                int newX = x + dir[i][0];
                int newY = y + dir[i][1];

                if (newX >= 0 && newX < n && newY >= 0 && newY < m && !visited[newX][newY]) 
                {
                    visited[newX][newY] = true;
                    pq.push({grid[newX][newY], {newX, newY}});
                }
            }
        }
        queryResults[originalIndex] = count;
    }

    vector<int> res(queries.size());
    for (int i = 0; i < queries.size(); i++) 
    {
        res[i] = queryResults[i];
    }
    return res;
}

/// Two City Scheduling 

/// Space Complexity - O(n) 
/// Time Complexity - O(nlogn) 
int Two_City_Switched_Cost(vector<vector<int>>& costs)
{
    int n = costs.size();
    priority_queue<pair<int,int>> pq;
    for(int i=0; i<n; i++)
    {
        int profit = costs[i][1] - costs[i][0];
        pq.push(make_pair(profit, i));
    }
    int B = n / 2;
    int A = n / 2;
    int res = 0;
    while(A != 0)
    {
        int idx = pq.top().second;
        pq.pop();
        res += costs[idx][0];
        A--;
    }
    while(B != 0)
    {
        int idx = pq.top().second;
        pq.pop();
        res += costs[idx][1];
        B--;
    }
    return res;
}

/// Minimum Difference in Sums After Removal of Elements

/// Space Complexity - O(n) 
/// Time Complexity - O(nlogn)
long long minimumDifference(vector<int>& nums) 
{
    int n = nums.size();
    int k = n / 3;

    vector<long long> leftMins(n, 0);
    vector<long long> rightMaxs(n, 0);

    long long leftSum = 0;
    long long rightSum = 0;
    long long minDiff = LLONG_MAX;

    // Max heap for left side (to keep k smallest elements)
    priority_queue<int> maxLeftHeap;

    // Min heap for right side (to keep k largest elements)
    priority_queue<int, vector<int>, greater<int>> minRightHeap;

    // First k elements for left
    for (int i = 0; i < k; i++) 
    {
        maxLeftHeap.push(nums[i]);
        leftSum += nums[i];
    }
    leftMins[k - 1] = leftSum;

    // Process middle part for left
    for (int i = k; i < n - k; i++) 
    {
        int x = nums[i];
        if (x < maxLeftHeap.top()) 
        {
            leftSum += x - maxLeftHeap.top();
            maxLeftHeap.pop();
            maxLeftHeap.push(x);
        }
        leftMins[i] = leftSum;
    }

    // Last k elements for right
    for (int i = n - 1; i >= n - k; i--) 
    {
        minRightHeap.push(nums[i]);
        rightSum += nums[i];
    }
    rightMaxs[n - k] = rightSum;

    // Process middle part for right
    for (int i = n - k - 1; i >= k - 1; i--) 
    {
        int x = nums[i];
        if (x > minRightHeap.top()) 
        {
            rightSum += x - minRightHeap.top();
            minRightHeap.pop();
            minRightHeap.push(x);
        }
        rightMaxs[i] = rightSum;
    }

    // Compute minimum difference
    for (int i = k - 1; i < n - k; i++) 
    {
        minDiff = min(minDiff, leftMins[i] - rightMaxs[i + 1]);
    }

    return minDiff;
}
