#include<bits/stdc++.h>
using namespace std;

/// 0 1 Knapsack Problem

/// Space Complexity - O(n * maxWeight) 
/// Time Complexity - O(n * maxWeight) 
int knapsack(vector<int>& weight, vector<int>& value, int n, int maxWeight)
{
    // dp[i][w] = max value using first i items with capacity w
    vector<vector<int>> dp(n + 1, vector<int>(maxWeight + 1, 0));

    for (int i = 1; i <= n; i++)
    {
        for (int w = 0; w <= maxWeight; w++)
        {
            // Option 1: Do not take current item
            dp[i][w] = dp[i - 1][w];

            // Option 2: Take current item if it fits
            if (w >= weight[i - 1])
            {
                dp[i][w] = max(dp[i][w], value[i - 1] + dp[i - 1][w - weight[i - 1]]);
            }
        }
    }

    return dp[n][maxWeight];
}

/// Pass the semester (Modified - Knap Snap Problem)

/// Space Complexity - O(n * W) 
/// Time Complexity - O(n * W) 
bool passTheSemester(int n, int T, int P, vector<int>& time, vector<int>& marks)
{
    vector<vector<int>> dp(n + 1, vector<int>(T + 1, 0));

    for (int i = 1; i <= n; i++) 
    {
        for (int t = 0; t <= T; t++) {


            // Option 1: skip the subject
            dp[i][t] = dp[i - 1][t];

            // Option 2: take the subject (if possible)
            if (t >= time[i - 1]) 
            {
                dp[i][t] = max(
                    dp[i][t],
                    marks[i - 1] + dp[i - 1][t - time[i - 1]]
                );
            }
        }
    }

    // Check if passing marks achieved
    for (int t = 0; t <= T; t++) {
        if (dp[n][t] >= P)
            return true;
    }

    return false;
}

/// Knapsack with Duplicate Items

/// Space Complexity - O(W) 
/// Time Complexity - O(n * W) 
int knapSack(int n, int W, int value[], int weight[])
{
    vector<int> dp(W + 1, 0);

    for (int i = 0; i <= W; i++)
    {
        for (int j = 0; j < n; j++)
        {
            if (weight[j] <= i)
            {
                dp[i] = max(dp[i], value[j] + dp[i - weight[j]]);
            }
        }
    }
    return dp[W];
}

/// Fractional Knapsack

/// Space Complexity - O(n) 
/// Time Complexity - O(nlogn) 
struct Item
{
    int value;
    int weight;
};

// Comparator: sort by value-to-weight ratio (descending)
bool compareByRatio(const Item& a, const Item& b)
{
    return (double)a.value / a.weight > (double)b.value / b.weight;
}

double fractionalKnapsack(int capacity, vector<Item>& items)
{
    // Sort items by decreasing value/weight ratio
    sort(items.begin(), items.end(), compareByRatio);

    double totalValue = 0.0;

    for (const Item& item : items)
    {
        if (capacity == 0)
            break;

        // If entire item can be taken
        if (item.weight <= capacity)
        {
            totalValue += item.value;
            capacity -= item.weight;
        }
        // Take fractional part
        else
        {
            totalValue += (double)item.value * capacity / item.weight;
            break;
        }
    }

    return totalValue;
}

/// Matrix Chain Multiplication 

/// Space Complexity - O(n^2) 
/// Time Complexity - O(n^2) 
int matrixChainMultiplication(vector<int>& arr)
{
    int n = arr.size();

    // dp[i][j] = minimum cost to multiply matrices from i to j
    vector<vector<int>> dp(n, vector<int>(n, 0));

    // gap = j - i
    for (int gap = 1; gap < n; gap++)
    {
        for (int i = 0, j = gap; j < n; i++, j++)
        {
            if (gap == 1)
            {
                dp[i][j] = 0;
                continue;
            }

            dp[i][j] = INT_MAX;

            // Try all possible splits
            for (int k = i + 1; k < j; k++)
            {
                int cost = dp[i][k] + dp[k][j] + arr[i] * arr[k] * arr[j];
                dp[i][j] = min(dp[i][j], cost);
            }
        }
    }

    return dp[0][n - 1];
}

/// Minimum Score of Polygon Triangulation

/// Space Complexity - O(n^2) 
/// Time Complexity - O(n^2) 
int minScoreTriangulation(vector<int>& arr)
{
    int n = arr.size();
    vector<vector<int>> dp(n, vector<int>(n, 0));

    // gap = j - i
    for (int gap = 1; gap < n; gap++)
    {
        for (int i = 0, j = gap; j < n; i++, j++)
        {
            // Need at least 3 vertices to form a triangle
            if (gap < 2)
            {
                dp[i][j] = 0;
                continue;
            }

            dp[i][j] = INT_MAX;

            // Try all possible k between i and j
            for (int k = i + 1; k < j; k++)
            {
                int cost = dp[i][k] + dp[k][j] + arr[i] * arr[k] * arr[j];
                dp[i][j] = min(dp[i][j], cost);
            }
        }
    }

    return dp[0][n - 1];
}

/// Count all number of binary string with NO consecutive 0's allowed

/// Space Complexity - O(n) 
/// Time Complexity - O(n) 
int countBinaryStrings(int n) 
{
    int dp0 = 1; // ending with 0
    int dp1 = 1; // ending with 1

    for(int i = 2; i <= n; i++) {
        int new0 = dp1;
        int new1 = dp0 + dp1;

        dp0 = new0;
        dp1 = new1;
    }

    return dp0 + dp1;
}

/// Count Number Of Ways To Make Sum S from N digits

/// Space Complexity - O(n * m) 
/// Time Complexity - O(n * m * m) 
int count_Ways(int N, int sum)
{
    int dp[N + 1][sum + 1];
    memset(dp, 0, sizeof(dp));
    dp[0][0] = 1;
    for(int i=1; i<=N ; i++)
    {
        for(int j=1; j<=sum; j++)
        {
            for(int k=0; k<=j; k++)
            {
                if(k >= 10)
                {
                    break;
                }
                dp[i][j] += dp[i - 1][j - k];
            }
        }
    }
    return dp[N][sum] == 0 ? -1 : dp[N][sum];
}

/// Count all subsequences having product less than K

/// Space Complexity - O(n * k) 
/// Time Complexity - O(n * k) 
int productSubSeqCount(vector<int> &arr, int k)
{
    int n = arr.size();
    int dp[n + 1][k + 1];
    memset(dp, 0, sizeof(dp));

    for(int i=0; i<=n; i++)
    {
        for(int j=0; j<=k; j++)
        {
            if(i == 0 && j == 0)
            {
                dp[i][j] = 1;
            }
            else if(i == 0)
            {
                dp[i][j] = 0;
            }
            else if(j == 0)
            {
                dp[i][j] = 1;
            }
            else
            {
                dp[i][j] = dp[i - 1][j];
                if(arr[i - 1] <= j)
                {
                    dp[i][j] += dp[i - 1][j / arr[i - 1]] + 1;
                }
            }
        }
    }
    return dp[n][k];
}

/// Maximum Sum Increasing Subsequence of size K

/// Space Complexity - O(n * k) 
/// Time Complexity - O(n * k * n) 
int maxSumISofSizeK(vector<int>& arr, int K)
{
    int n = arr.size();
    
    // dp[i][len] = max sum of increasing subsequence
    // of length len ending at index i
    vector<vector<int>> dp(n, vector<int>(K + 1, 0));

    // Base case: length = 1
    for (int i = 0; i < n; i++)
    {
        dp[i][1] = arr[i];
    }

    // Fill DP table
    for (int i = 0; i < n; i++)
    {
        for (int j = 0; j < i; j++)
        {
            if (arr[j] < arr[i])
            {
                for (int len = 2; len <= K; len++)
                {
                    if (dp[j][len - 1] > 0)
                    {
                        dp[i][len] = max(dp[i][len], dp[j][len - 1] + arr[i]);
                    }
                }
            }
        }
    }

    // Get maximum sum of subsequence of size K
    int ans = 0;
    for (int i = 0; i < n; i++)
    {
        ans = max(ans, dp[i][K]);
    }

    return ans;
}

/// Longest Ideal Subsequence

/// Space Complexity - O(26) 
/// Time Complexity - O(n * 26) 
int longestIdealString(string str, int k)
{
    vector<int> dp(26, 0);
    int maxLen = 0;

    for(int i=0; i<str.size(); i++)
    {
        int ptr = str[i] - 'a';
        int l = max(0, ptr - k);
        int r = min(25, ptr + k);
        int temp_len = 0;
        for (int j=l; j<=r; j++)
        {
            temp_len = max(temp_len, dp[j]);
        }
        dp[ptr] = temp_len + 1;
        maxLen = max(maxLen, dp[ptr]);
    }
    return maxLen;
}


/// Scramble String

/// Space Complexity - O(n^2) (number of substrings) 
/// Time Complexity - O(n^2 * n * n) 
unordered_map<string, bool> mp;
bool Is_Scramble_Helper(string s1, string s2)
{
    if(s1.size() != s2.size())
    {
        return false;
    }
    if(s1 == s2)
    {
        return true;
    }

    string key = s1 + "#" + s2;
    if(mp.find(key) != mp.end())
    {
        return mp[key];
    }

    bool ans = false;
    int len = s1.size();
    for(int k=1; k<s1.size(); k++)
    {
        bool choice1 = (Is_Scramble_Helper(s1.substr(0, k), s2.substr(0, k)) && Is_Scramble_Helper(s1.substr(k), s2.substr(k)));
        if(choice1 == true)
        {
            ans = true;
            break;
        }
        bool choice2 = (Is_Scramble_Helper(s1.substr(0, k), s2.substr(len - k)) && Is_Scramble_Helper(s1.substr(k), s2.substr(0, len - k)));
        if(choice2 == true)
        {
            ans = true;
            break;
        }
    }
    mp[key] = ans;
    return ans;
}

/// Number of People Aware of a Secret

/// Space Complexity - O(n)
/// Time Complexity - O(n) 
int peopleAwareOfSecret(int n, int d, int f)
{
    vector<int> dp(n + 1, 0);
    dp[1] = 1;
    int curr_people = 0;

    for(int i=2; i<=n; i++)
    {
        int new_people = dp[max(i - d, 0)];
        int forget_people = dp[max(i - f, 0)];
        dp[i] = curr_people + new_people - forget_people;
        curr_people = dp[i];
    }

    int num_people = 0;
    for(int i=n-f+1; i<=n; i++)
    {
        num_people = num_people + dp[i];
    }
    return num_people;
}

/// Longest Divisible Subset

/// Subsequence -->> same order
/// Subset -->> order can be changed

/// Space Complexity - O(n)
/// Time Complexity - O(nlogn)
vector<int> largestDivisibleSubset(vector<int>& arr)
{
    int n = arr.size();
    sort(arr.begin(), arr.end());
    vector<int> dp(n, 1);
    vector<int> cnt (n, -1);
    int index = 0;

    for(int i=0; i<n; i ++)
    {
        for(int j=0; j<i; j++)
        {
            if((arr[i] % arr[j] == 0) && 1 + dp[j] > dp[i])
            {
                dp[i] = dp[j] + 1;
                cnt[i] = j;
            }
        }
    }

    int len = 0;
    for(int i=0; i<n; i++)
    {
        if(dp[i] > len)
        {
            len = dp[i];
            index = i;
        }
    }

    vector<int> ans;
    while (cnt[index] != -1)
    {
        ans.push_back(arr[index]);
        index = cnt[index];
    }
    ans.push_back(arr[index]);
    return ans;
}

/// Maximum sum of increasing order elements from n arrays

/// Space Complexity - O(1)
/// Time Complexity - O(n^2)
int maximumSum(int m, int n, vector<vector<int>> &arr)
{
    for(int i=0; i<m; i++)
    {
        sort(arr[i].begin(), arr[i].end());
    }
    int sum = arr[m - 1][n - 1];
    int data = sum;
    int j = 0;
    for(int i=m-2; i>=0; i--)
    {
        for(j=n-1; j>=0; j--)
        {
            if(arr[i][j] < data)
            {
                sum = sum + arr[i][j];
                data = arr[i][j];
                break;
            }
        }
        if(j == -1)
        {
            return 0;
        }
    }
    return sum;
}

/// Maximum Number of Events That Can Be Attended II

/// Space Complexity - O(n * k)
/// Time Complexity - O(nlogn + n * k * logn)
int Maximum_Event_Helper(vector<vector<int>>& events, int k, int idx, vector<vector<int>>& dp, vector<int>& start)
{
    if(idx >= events.size() || k <= 0)
    {
        return 0;
    }
    if(dp[idx][k] != -1)
    {
        return dp[idx][k];
    }

    int next_idx = upper_bound(start.begin(), start.end(), events[idx][1]) - start.begin();

    int pick = events[idx][2] + Maximum_Event_Helper(events, k - 1, next_idx, dp, start);
    int skip = Maximum_Event_Helper(events, k, idx + 1, dp, start);

    return dp[idx][k] = max(pick, skip);
}

static bool Compare_Start_Time(vector<int>& obj1, vector<int>& obj2)
{
    return (obj1[0] < obj2[0]);
}

int maxValue(vector<vector<int>>& events, int k)
{
    sort(events.begin(), events.end(), Compare_Start_Time);

    vector<int> start;
    for(auto x : events)
    {
        start.push_back(x[0]);
    }

    vector<vector<int>> dp(events.size(), vector<int>(k + 1, -1));
    return  Maximum_Event_Helper(events, k, 0, dp, start);
}

/// Minimum Difficulty of a Job Schedule

/// Space Complexity - O(d * n)
/// Time Complexity - O(d * n * n)
int minDifficulty(vector<int>& jobDifficulty, int d) 
{
    int n = jobDifficulty.size();
    if (n < d) return -1;   // Not enough jobs

    // memo[daysLeft][idx]
    vector<vector<int>> memo(d + 1, vector<int>(n, -1));

    return helper(jobDifficulty, d, 0, memo);
}

int helper(vector<int>& jobDifficulty, int daysLeft, int idx, vector<vector<int>>& memo) 
{
    int n = jobDifficulty.size();

    if (memo[daysLeft][idx] != -1)
        return memo[daysLeft][idx];

    // Base case: last day → take max of remaining jobs
    if (daysLeft == 1) 
    {
        int mx = 0;
        for (int i = idx; i < n; i++)
        {
            mx = max(mx, jobDifficulty[i]);
            return memo[daysLeft][idx] = mx;

        }
    }

    int maxToday = 0;
    int res = INT_MAX;

    // Try ending today's work at i
    for (int i = idx; i <= n - daysLeft; i++) 
    {
        maxToday = max(maxToday, jobDifficulty[i]);
        int next = helper(jobDifficulty, daysLeft - 1, i + 1, memo);
        res = min(res, maxToday + next);
    }

    return memo[daysLeft][idx] = res;
}

/// Maximum Profit in Job Scheduling

/// Space Complexity - O(n)
/// Time Complexity - O(nlogn)
int Job_Scheduling_Helper(vector<vector<int>>& arr, int i, vector<int>& dp, vector<int>& startTime)
{
    if(i >= arr.size())
    {
        return 0;
    }
    if(dp[i] != -1)
    {
        return dp[i];
    }
         
    int next_idx = lower_bound(startTime.begin(), startTime.end(), arr[i][1]) - startTime.begin();
        
    int taken = arr[i][2] + Job_Scheduling_Helper(arr, next_idx, dp, startTime);
    int notTaken = Job_Scheduling_Helper(arr, i + 1, dp, startTime);
        
    return dp[i] = max(taken, notTaken);
}

int jobScheduling(vector<int>& startTime, vector<int>& endTime, vector<int>& profit)
{
    vector<int> dp(startTime.size(), -1);
    vector<vector<int>> arr; 

    for(int i = 0; i<startTime.size(); i++)
    {
        arr.push_back({startTime[i], endTime[i], profit[i]});
    } 

    sort(arr.begin(), arr.end()); 
    sort(startTime.begin(), startTime.end());  

    return Job_Scheduling_Helper(arr, 0, dp, startTime);
}

/// Find Minimum Time to Finish All Jobs

/// Space Complexity - O(n)
/// Time Complexity - O(nlogn + k^n)
int minimumTimeRequired(vector<int>& jobs, int k) 
{
    sort(jobs.begin(), jobs.end());   // ascending

    int left = jobs.back();           // max single job
    int right = accumulate(jobs.begin(), jobs.end(), 0);
    int answer = right;

    while (left <= right) 
    {
        int mid = left + (right - left) / 2;

        vector<int> workers(k, 0);
        if (canAssign(jobs, workers, jobs.size() - 1, mid)) 
        {
            answer = mid;
            right = mid - 1;
        } 
        else 
        {
            left = mid + 1;
        }
    }
    return answer;
}

bool canAssign(vector<int>& jobs, vector<int>& workers, int idx, int maxTime) 
{
    if (idx < 0) return true;

    int currJob = jobs[idx];
    for (int i = 0; i < workers.size(); i++) 
    {
        if (workers[i] + currJob <= maxTime) 
        {
            workers[i] += currJob;
            if (canAssign(jobs, workers, idx - 1, maxTime)) 
                return true;
            workers[i] -= currJob;
        }
    }
    return false;
}

/// Count the number of ways to tile the floor of size n x m using 1 x m size tiles

/// Space Complexity - O(n) 
/// Time Complexity - O(n) 
long long countWays(int n, int m) 
{
    vector<long long> dp(n + 1, 0);

    for (int i = 0; i <= n; i++) {
        if (i < m)
            dp[i] = 1;
        else if (i == m)
            dp[i] = 2;
        else
            dp[i] = dp[i - 1] + dp[i - m];
    }

    return dp[n];
}

/// Domino and Tromino Tiling

/// Space Complexity - O(n) 
/// Time Complexity - O(n) 
int numTilings(int n) 
{

    if (n <= 2) return n;

    vector<long long> dp(n + 1);
    dp[0] = 1;
    dp[1] = 1;
    dp[2] = 2;

    for (int i = 3; i <= n; i++) 
    {
        dp[i] = (2 * dp[i - 1] + dp[i - 3]);
    }

    return dp[n];
}

/// Egg Dropping Problem

/// Space Complexity - O(n * k) 
/// Time Complexity - O(n * k * k) 
int dp[201][201];
int eggDrop(int eggs, int floors)
{
    // Base cases
    if (floors == 0 || floors == 1)
        return floors;

    if (eggs == 1)
        return floors;

    // Memoization check
    if (dp[eggs][floors] != -1)
        return dp[eggs][floors];

    int minAttempts = INT_MAX;

    // Try dropping egg from every floor
    for (int floor = 1; floor <= floors; floor++)
    {
        int eggBreaks = eggDrop(eggs - 1, floor - 1);
        int eggSurvives = eggDrop(eggs, floors - floor);

        int worstCase = 1 + max(eggBreaks, eggSurvives);
        minAttempts = min(minAttempts, worstCase);
    }

    return dp[eggs][floors] = minAttempts;
}

/// Super Egg Drop Problem (Dynamic Programming)

/// Space Complexity - O(e * f) 
/// Time Complexity - O(e * f * logf) 
int superEggDrop(int eggs, int floors)
{
    vector<vector<int>> dp(eggs + 1, vector<int>(floors + 1, 0));
    for(int f=1; f<=floors; f++)
    {
        dp[1][f] = f;
    }
    for(int e=1; e<=eggs; e++)
    {
        dp[e][1] = 1;
    }

    for(int e=2; e<=eggs; e++)
    {
        for(int f=2; f<=floors; f++)
        {
            dp[e][f] = INT_MAX;
            int si = 1;
            int ei = f;
            while(si <= ei)
            {
                int mid = (si + ei) / 2;
                int broke = dp[e - 1][mid - 1];
                int safe = dp[e][f - mid];
                int temp = 1 + max(broke, safe);
                if(broke < safe)
                {
                    si = mid + 1;
                }
                else
                {
                    ei = mid - 1;
                }
                dp[e][f] = min(dp[e][f], temp);
            }
        }
    }
    return dp[eggs][floors];
}

/// Two Best Non-Overlapping Events

/// Space Complexity - O(n * 2)
/// Time Complexity - O(n * 2 * logn) 
int BinarySearch(int val, int ei, int si, vector<vector<int>>& events)
{
    int ans = ei;
    int start = si + 1;
    int end = ei - 1;
    while(start <= end)
    {
        int mid = (start + end) / 2;
        if(events[mid][0] > val)
        {
            ans = mid;
            end = mid - 1;
        }
        else
        {
            start = mid + 1;
        }
    }
    return ans;
}

int Get_Maximum_Event(vector<vector<int>>& events, int i, vector<vector<int>>& dp, int count)
{
    if(i >= events.size() || count == 2)
    {
        return 0;
    }
    if(dp[i][count] != -1)
    {
        return dp[i][count];
    }

    int n = events.size();
    int j = BinarySearch(events[i][1], n, i, events);
    return dp[i][count] = max(Get_Maximum_Event(events, i + 1, dp, count), events[i][2] + Get_Maximum_Event(events, j, dp, count + 1));
}

int maxTwoEvents(vector<vector<int>>& events)
{
    sort(events.begin(), events.end());
    vector<vector<int>> dp(events.size(), vector<int> (2, -1));
    return Get_Maximum_Event(events, 0, dp, 0);
}

/// Count the sub sequence having product less than or equal to k

/// Space Complexity - O(n * k)
/// Time Complexity - O(n * k)
int numOfSubsets(int* arr, int n, int k)
{
    vector<vector<long long>> dp(n + 1, vector<long long>(k + 1, 0));
    
    for(int i=1; i<=n; i++)
    {
        for(int j=1; j<=k; j++)
        {
            dp[i][j] = dp[i - 1][j];
            if(arr[i - 1] <= j)
            {
                dp[i][j] += (dp[i - 1][j / arr[i - 1]] + 1);
            }
        }
    }
    
    return dp[n][k];
}

/// K-th Symbol in Grammar

/// Space Complexity - O(1)
/// Time Complexity - O(logn)
int kthGrammar(int n, int k)
{
    if(n == 1 && k == 1)
    {
        return 0;
    }
    int mid = pow(2, n - 1) / 2;
    if(k <= mid)
    {
        return kthGrammar(n - 1, k);
    }
    else
    {
        return !(kthGrammar(n - 1, k - mid));
    }
    return -1;
}


/// Optimal Account Balancing

/// Space Complexity - O(n) 
/// Time Complexity - O(n^2)
int Get_Minimum_Transaction(vector<int>& debt, int idx)
{
    while(idx < debt.size() && debt[idx] == 0)
    {
        idx++;
    }
    if(idx == debt.size())
    {
        return 0;
    }

    int count = INT_MAX;
    for(int i=idx+1; i<debt.size(); i++)
    {
        if(debt[idx] * debt[i] < 0)
        {
            debt[i] += debt[idx];
            count = min(count, 1 + Get_Minimum_Transaction(debt, idx + 1));
            debt[i] -= debt[idx];
        }
    }
    return count;
}

int minTransfers(vector<vector<int>>& trans)
{
    unordered_map<int, int> mp;

    for(auto x : trans)
    {
        int from = x[0];
        int to = x[1];
        int money = x[2];
        mp[from] -= money;
        mp[to] += money;
    }

    vector<int> debt;
    for(auto x : mp)
    {
        if(x.second != 0)
        {
            debt.push_back(x.second);
        }
    }

    return Get_Minimum_Transaction(debt, 0);
}

/// Number Of Sub - Sequence of length >= 3 to form an Arithmetic Progression

/// Space Complexity - O(n^2)
/// Time Complexity - O(n^2)
int numberOfArithmeticSlices(vector<int>& arr)
{
    int n = arr.size();
    vector<unordered_map<int, int>> dp(n); /// difference vs count of length >= 2
    int ans = 0;

    for(int i=1; i<n; i++)
    {
        for(int j=0; j<i; j++)
        {
            int diff = (arr[i] - arr[j]);
            if(dp[j].find(diff) == dp[j].end())
            {
                ans += 0;
                dp[i][diff] += 1;
            }
            else
            {
                ans += dp[j][diff];
                dp[i][diff] += dp[j][diff] + 1;
            }
        }
    }
    return ans;
}

/// longest Sub - Sequence which is in AP

/// Space Complexity - O(n^2)
/// Time Complexity - O(n^2)
int Longest_subsequence_AP(int n, int* arr)
{
    if(n <= 2)
    {
        return n;
    }
    vector<unordered_map<int,int>> dp(n);
    int ans = 0;
    for(int i=1; i<n; i++)
    {
        for(int j=0; j<i; j++)
        {
               int diff = arr[i] - arr[j];

               if(dp[j].find(diff) == dp[j].end())
               {
                   dp[i][diff] = max(dp[i][diff], 2);
               }
               else
               {
                   dp[i][diff] = max(dp[i][diff], dp[j][diff] + 1);
               }
               ans = max(ans, dp[i][diff]);
        }
    }
    return ans;
}

/// Count Number of Maximum Bitwise-OR Subsets

/// Space Complexity - O(n) for recursive stack only
/// Time Complexity - O(2^n) 
void Maximum_OR_Subset(vector<int>& arr, int val, int& count, int maxi, int i)
{
    if(i == arr.size())
    {
        if(val == maxi)
        {
            count++;
        }
        return;
    }
    Maximum_OR_Subset(arr, val, count, maxi, i + 1);
    Maximum_OR_Subset(arr, (val | arr[i]), count, maxi, i + 1);
}

int countMaxOrSubsets(vector<int>& arr)
{
    int maxi  = 0;
    for(auto x : arr)
    {
        maxi = (maxi | x);
    }
    int count = 0;
    Maximum_OR_Subset(arr, 0, count, maxi, 0);
    return count;
}

/// Minimum Number of Work Sessions to Finish the Tasks

/// Space Complexity - O(sessionTime * 2^n)
/// Time Complexity - O(2^n * sessionTime * n) 
int Get_Minimum_Session(int curr_time, vector<vector<int>>& dp, vector<int>& tasks, int session_time, int bitmask, int n)
{
    if(bitmask == (1 << n) - 1)
    {
        return 0;
    }
    if(dp[curr_time][bitmask] != -1)
    {
        return dp[curr_time][bitmask];
    }

    int val = INT_MAX;
    for(int i=0; i<n; i++)
    {
        if((bitmask & (1 << i)) != 0)
        {
            continue;
        }
        bitmask = (bitmask | (1 << i));
        if(curr_time + tasks[i] <= session_time)
        {
            val = min(val, Get_Minimum_Session(curr_time + tasks[i], dp, tasks, session_time, bitmask, n));
        }
        else
        {
            val = min(val, 1 + Get_Minimum_Session(tasks[i], dp, tasks, session_time, bitmask, n));
        }
        bitmask = (bitmask ^ (1 << i));
    }
    return dp[curr_time][bitmask] = val;
}

int minSessions(vector<int>& tasks, int sessionTime)
{
    int n = tasks.size();
    vector<vector<int>> dp(sessionTime + 1, vector<int>((1 << tasks.size()), -1));
    return (1 + Get_Minimum_Session(0, dp, tasks, sessionTime, 0, n));
}

/// Minimum Cost Of Hiring N People For J Jobs

/// Space Complexity - O(2^n) 
/// Time Complexity - O(n * 2^n)
int Find_Cost_For_Jobs(int** arr, int n, int mask, int x, int* dp)
{
    int final_ans = INT_MAX;
    if(x == n)
    {
        return 0;
    }
    if(dp[mask] != INT_MAX)
    {
        return dp[mask];
    }
    for(int i=0; i<n; i++)
    {
        if((mask & (1<<i)) == 0)
        {
            int temp_ans = Find_Cost_For_Jobs(arr, n, (mask | (1<<i)), x + 1, dp) + arr[x][i];
            final_ans = min(final_ans, temp_ans);
        }
    }
    dp[mask] = final_ans;
    return final_ans;
}

/// Minimum Cost to Cut the Stick 

/// Space Complexity - O(n^2) 
/// Time Complexity - O(n * n^2) 

/// Memoization
int solve(int i, int j, vector<int>& cuts, vector<vector<int>>& dp)
{
    // no cuts left
    if (i > j) return 0;

    // already computed
    if (dp[i][j] != -1) return dp[i][j];

    int ans = INT_MAX;

    // try every cut as first cut
    for (int k = i; k <= j; k++)
    {
        int cost_of_current_cut = cuts[j + 1] - cuts[i - 1];

        int left = solve(i, k - 1, cuts, dp);
        int right = solve(k + 1, j, cuts, dp);

        ans = min(ans, cost_of_current_cut + left + right);
    }

    return dp[i][j] = ans;
}

int minCost(int n, vector<int>& cuts)
{
    cuts.push_back(0);
    cuts.push_back(n);
    sort(cuts.begin(), cuts.end());

    int m = cuts.size();
    vector<vector<int>> dp(m, vector<int>(m, -1));

    return solve(1, m - 2, cuts, dp);
}

/// DP
int minCost(int stick_len, vector<int>& cuts) 
{
    cuts.push_back(0);
    cuts.push_back(stick_len);
    sort(cuts.begin(), cuts.end());
    vector<vector<int>> dp(cuts.size() + 1, vector<int>(cuts.size() + 1, 0));

    for(int i=cuts.size()-2; i>=1; i--)
    {
        for(int j=1; j<=cuts.size()-2; j++)
        {
            if(i > j)
            {
                continue;
            }
            int min_cost = INT_MAX;
            for(int idx=i; idx<=j; idx++)
            {
                int cost = (cuts[j + 1] - cuts[i - 1]) + dp[i][idx - 1] + dp[idx + 1][j];
                min_cost = min(min_cost, cost);
            }
            dp[i][j] = min_cost;
        }
    }
    return dp[1][cuts.size() - 2];
}

/// Ugly Numbers

/// Space Complexity - O(n)
/// Time Complexity - O(n)
int getNthUglyNo(int n)
{
    vector<int> arr(n + 1, 0);
    int two = 1;
    int three = 1;
    int five = 1;
    arr[1] = 1;
    for(int i=2; i<=n; i++)
    {
        int num = min(2*arr[two], min(3*arr[three], 5*arr[five]));
        if(num == 2*arr[two])
        {
            two++;
        }
        else if(num == 3*arr[three])
        {
            three++;
        }
        else if(num == 5*arr[five])
        {
            five++;
        }
        arr[i] = num;
    }
    return arr[n];
}

/// Broken Calculator

/// Space Complexity - O(1)
/// Time Complexity - O(log(target)) 
int brokenCalc(int start, int target)
{
    if(start >= target)
    {
        return (start - target);
    }
    if(target % 2 == 0)
    {
        return 1 + brokenCalc(start, target / 2);
    }
    return 1 + brokenCalc(start, target + 1);
}

/// Minimum Number of Operations to Satisfy Conditions

/// Space Complexity - O(m * 10) 
/// Time Complexity - O(m * 10)       
int minimumOperationsRecursion(int colIdx, int prevValue, vector<vector<int>>& grid, vector<vector<int>>& dp) {
    int n = grid.size();
    int m = grid[0].size();

    // Base case: all columns processed
    if (colIdx == m) 
    {
        return 0;
    }

    // Memoized result
    if (dp[colIdx][prevValue] != -1) 
    {
        return dp[colIdx][prevValue];
    }

    int minOperations = INT_MAX;

    // Try all possible values (0 to 9)
    for (int value = 0; value <= 9; value++) 
    {
        if (value != prevValue) 
        {

            // Count flips needed to make this column = value
            int flips = 0;
            for (int row = 0; row < n; row++) 
            {
                if (grid[row][colIdx] != value) 
                {
                    flips++;
                }
            }

            int nextOps = minimumOperationsRecursion(colIdx + 1, value, grid, dp);

            minOperations = min(minOperations, flips + nextOps);
        }
    }

    return dp[colIdx][prevValue] = minOperations;
}

/// Number of Music Playlists

/// Space Complexity - O(n * goal) 
/// Time Complexity - O(n * goal) 

/// Memoization
long long numberOfMusicPlaylists(int n, int goal, int k, int usedSongs, int currLen, vector<vector<long long>>& dp) 
{
    // Base case: playlist length reached
    if (currLen == goal) 
    {
        return (usedSongs == n) ? 1 : 0;
    }

    // Memoized result
    if (dp[usedSongs][currLen] != -1) 
    {
        return dp[usedSongs][currLen];
    }

    long long totalWays = 0;

    // Case 1: Add a NEW song
    if (usedSongs < n) 
    {
        // current state → next state
        totalWays += (n - usedSongs) * numberOfMusicPlaylists(n, goal, k, usedSongs + 1, currLen + 1, dp);
    }

    // Case 2: Replay an OLD song
    if (usedSongs > k) 
    {
        totalWays += (usedSongs - k) * numberOfMusicPlaylists(n, goal, k, usedSongs, currLen + 1, dp);
    }

    return dp[usedSongs][currLen] = totalWays;
}

/// DP
int numMusicPlaylists(int n, int goal, int k) 
{
    vector<vector<long long>> dp(n + 1, vector<long long>(goal + 1, 0));
    dp[0][0] = 1;   // base case

    for (int currLen = 1; currLen <= goal; currLen++) 
    {
        for (int usedSongs = 1; usedSongs <= n; usedSongs++) 
        {
            // Case 1: Add a NEW song
            // previous state → current state
            dp[usedSongs][currLen] += dp[usedSongs - 1][currLen - 1] * (n - (usedSongs - 1)));

            // Case 2: Replay an OLD song
            if (usedSongs > k) 
            {
                dp[usedSongs][currLen] += dp[usedSongs][currLen - 1] * (usedSongs - k);
            }
        }
    }

    return dp[n][goal];
}

/// Number of Ways to Form a Target String Given a Dictionary

/// Space Complexity - O(wordLen + targetLen * wordLen) 
/// Time Complexity - O(targetLen * wordLen)

/// Memoization
long long solve(int i, int j, string &target, vector<vector<long long>> &dp, vector<vector<int>> &freq, int targetLen, int wordLen) 
{
    // Target fully formed
    if (i == targetLen) return 1;

    // No columns left
    if (j == wordLen) return 0;

    if (dp[i][j] != -1) return dp[i][j];

    long long ways = 0;

    // 1️⃣ Skip current column
    ways = solve(i, j + 1, target, dp, freq, targetLen, wordLen);

    // 2️⃣ Use current column if character matches
    int count = freq[j][target[i] - 'a'];
    if (count > 0) 
    {
        ways = (ways + count * solve(i + 1, j + 1, target, dp, freq, targetLen, wordLen));
    }

    return dp[i][j] = ways;
}

int numWays(vector<string>& words, string target) 
{
    int targetLen = target.size();
    int wordLen = words[0].size();

    // Build frequency table
    vector<vector<int>> freq(wordLen, vector<int>(26, 0));
    for (string &word : words) 
    {
        for (int j = 0; j < wordLen; j++)
        {
            freq[j][word[j] - 'a']++;
        }
    }

    // DP table
    vector<vector<long long>> dp(targetLen, vector<long long>(wordLen, -1));

    return solve(0, 0, target, dp, freq, targetLen, wordLen);
}

/// DP
int numWays(vector<string>& words, string target) 
{
    int targetLen = target.size();
    int wordLen = words[0].size();

    // Frequency table
    vector<vector<int>> freq(wordLen, vector<int>(26, 0));
    for (string &word : words) 
    {
        for (int j = 0; j < wordLen; j++) 
        {
            freq[j][word[j] - 'a']++;
        }
    }

    // dp[i][j] = ways to form first i chars of target using first j columns
    vector<vector<long long>> dp(targetLen + 1, vector<long long>(wordLen + 1, 0));

        // Base case
        for (int j = 0; j <= wordLen; j++) {
            dp[0][j] = 1;
        }

    // Fill DP table
    for (int i = 1; i <= targetLen; i++) 
    {
        for (int j = 1; j <= wordLen; j++) 
        {
            // Skip column j-1
            dp[i][j] = dp[i][j - 1];

            // Use column j-1
            int count = freq[j - 1][target[i - 1] - 'a'];
                
            if (count > 0) 
            {
                dp[i][j] += dp[i - 1][j - 1] * count;
            }
        }
    }

    return dp[targetLen][wordLen];
}

/// Different Ways to Add Parentheses

/// Space Complexity - O(2^n) 
/// Time Complexity - O(2^n)
vector<int> Find_Result_Expression(int si, int ei, string str)
 {
    vector<int> res;
    for(int i=si; i<=ei; i++)
    {
        if(str[i] >= '0' && str[i] <= '9')
        {
            continue;
        }

        vector<int> left = Find_Result_Expression(si, i - 1, str);
        vector<int> right = Find_Result_Expression(i + 1, ei, str);

        for(int lnum : left)
        {
            for(int rnum : right)
            {
                switch(str[i])
                {
                    case '+':
                        res.push_back(lnum + rnum);
                        break;
                    case '-':
                        res.push_back(lnum - rnum);
                        break;
                    case '*':
                        res.push_back(lnum * rnum);
                        break;
                }
            }
        }
    }

    if(res.size() == 0)
    {
        int cus = 0;
        for(int i=si; i<=ei; i++)
        {
            cus = (cus * 10) + (str[i] - '0');
        }
        res.push_back(cus);
    }

    return res;
}

/// Array Nesting

/// Space Complexity - O(n)
/// Time Complexity - O(n) 
int Array_Nesting_Helping(vector<int>& arr,int idx, int par, vector<int>& visit)
{
    if(arr[idx] == par || visit[idx] == 1)
    {
        return 1;
    }
    visit[idx] = 1;
    return (1 + Array_Nesting_Helping(arr, arr[idx], par, visit));
}

int arrayNesting(vector<int>& arr)
{
    int n = arr.size();
    vector<int> visit(n, 0);
    int maxi = 0;

    for(int i=0; i<n; i++)
    {
        if(visit[i] == 0)
        {
            maxi=max(maxi, Array_Nesting_Helping(arr, i, i, visit));
        }
    }
    return maxi;
}

/// Maximum Total Damage With Spell Casting

/// Space Complexity - O(n) 
/// Time Complexity - O(n)
long long maximumTotalDamage(vector<int>& power) 
{
    unordered_map<int, long long> freq;
    for (int p : power) {
        freq[p]++;
    }

    vector<int> keys;
    for (auto it = freq.begin(); it != freq.end(); ++it) {
        keys.push_back(it->first);
    }

    sort(keys.begin(), keys.end());
    int n = keys.size();

    vector<long long> dp(n);

    dp[0] = freq[keys[0]] * keys[0];

    for (int i = 1; i < n; i++) 
    {
        long long take = freq[keys[i]] * keys[i];
        int prev = upper_bound(keys.begin(), keys.begin() + i, keys[i] - 3) - keys.begin() - 1;
        if (prev >= 0) take += dp[prev];
        dp[i] = max(dp[i - 1], take);
    }
    return dp[n - 1];
}

/// Ones and Zeroes

/// Space Complexity - O(n * m) 
/// Time Complexity - O((n * m  + maxLen) * strLength)
int findMaxForm(vector<string>& strs, int m, int n) 
{
    vector<vector<int>> dp(m + 1, vector<int>(n + 1, 0));

    for (auto& s : strs) {
        int zeros = 0, ones = 0;
        for (char c : s) {
            if (c == '0') zeros++;
            else ones++;
        }

        // iterate backwards to avoid reusing same string multiple times
        for (int i = m; i >= zeros; --i) {
            for (int j = n; j >= ones; --j) {
                dp[i][j] = max(dp[i][j], dp[i - zeros][j - ones] + 1);
            }
        }
    }

    return dp[m][n];
}

/// kth smallest in lexicographical order

/// Space Complexity - O(1) 
/// Time Complexity - O(logn)
int Calculate_Numbers_Between(int n, long n1, long n2) 
{
    long steps = 0;
    while (n1 <= n) 
    {
      steps += min(long(n + 1), n2) - n1;
      n1 *= 10;
      n2 *= 10;
    }
    return steps;
}

int findKthNumber(int n, int k) 
{
    int curr = 1; 
    k--;
    while(k > 0) 
    {
        int steps = Calculate_Numbers_Between(n, curr, curr + 1);
        if(steps <= k) 
        {
            curr += 1;   
            k -= steps;
        } 
        else 
        {
            curr *= 10;  
            k -= 1;      
        }
    }
    return curr;
}

/// Greatest Sum Divisible by Three

/// Space Complexity - O(n * 3) 
/// Time Complexity - O(n)

/// Gready Solution
int maxSumDivThree(vector<int>& nums) 
{
    int sum = 0;
    vector<int> remain1, remain2;

    for (int num : nums) 
    {
        sum += num;
        
        if (num % 3 == 1)
            remain1.push_back(num);
        else if (num % 3 == 2) 
            remain2.push_back(num);
    }

    if (sum % 3 == 0) 
        return sum;

    sort(begin(remain1), end(remain1));
    sort(begin(remain2), end(remain2));

    int result = 0;
    //anything % 3 can only be 0 or 1 or 2

    if (sum % 3 == 1) 
    {
        int remove1 = remain1.size() >= 1 ? remain1[0] : INT_MAX;
        int remove2 = remain2.size() >= 2 ? remain2[0] + remain2[1] : INT_MAX;
        result      = sum - min(remove1, remove2);
    } 
    else 
    { // sum % 3 == 2
        int remove1 = remain2.size() >= 1 ? remain2[0] : INT_MAX;
        int remove2 = remain1.size() >= 2 ? remain1[0] + remain1[1] : INT_MAX;
        result      = sum - min(remove1, remove2);
    }

    return result < 0 ? 0 : result;
} 

/// Recursive Solution
int solve(int i, int remainder, vector<int>& nums, vector<vector<int>>& t) 
{
    if (i >= nums.size()) 
    {
        return (remainder == 0) ? 0 : INT_MIN;
    }

    if (t[i][remainder] != -1)
        return t[i][remainder];

    // Pick the current number
    int pick = nums[i] + solve(i + 1, (remainder + nums[i]) % 3, nums, t);

    // Skip the current number
    int notPick = solve(i + 1, remainder, nums, t);

    return t[i][remainder] = max(pick, notPick);
}

int maxSumDivThree(vector<int>& nums) 
{
    int n = nums.size();
    vector<vector<int>> t(n, vector<int>(3, -1));
    return solve(0, 0, nums, t);
}
  
/// DP Solution
int maxSumDivThree(vector<int>& nums) 
{
    int n = nums.size();
    vector<vector<int>> t(n + 1, vector<int>(3, INT_MIN));

    // Base case: i == n
    t[n][0] = 0;       // valid
    t[n][1] = INT_MIN; // invalid
    t[n][2] = INT_MIN; // invalid

    // Fill DP from bottom to top
    for (int i = n - 1; i >= 0; --i) 
    {
        for (int rem =2; rem >= 0; rem--) 
        {

            // Option 1: pick nums[i]
            int newRem = (rem + nums[i]) % 3;
            int pick = (t[i + 1][newRem] == INT_MIN) 
                        ? INT_MIN 
                        : nums[i] + t[i + 1][newRem];

            // Option 2: skip nums[i]
            int notPick = t[i + 1][rem];

            // maximize
            t[i][rem] = max(pick, notPick);
        }
    }

    return t[0][0];
}

/// Minimum Number of Days to Disconnect Island

/// Space Complexity - O(m * n) 
/// Time Complexity - O(m * n * m * n)
void numberOfIslandsDFS(vector<vector<int>>& grid, int i, int j, vector<vector<bool>>& visited, int m, int n) 
{
    if(i < 0 || i >= m || j < 0 || j >= n || visited[i][j] || grid[i][j] == 0) return;
        
    visited[i][j] = 1; 

    for(auto& dir : directions) 
    {
        int new_i = i + dir[0];
        int new_j = j + dir[1];
        numberOfIslandsDFS(grid, new_i, new_j, visited, m, n);
    }
}

int numberOfIslands(vector<vector<int>>& grid, int m, int n) 
{
    vector<vector<bool>> visited(m, vector<bool>(n));
    int islands = 0;

    for(int i = 0; i < m; i++) 
    {
        for(int j = 0; j < n; j++) 
        {
            if(!visited[i][j] && grid[i][j] == 1) 
            {
                numberOfIslandsDFS(grid, i, j, visited, m, n);
                islands += 1;
            }
        }
    }

    return islands;
} 

int minDays(vector<vector<int>>& grid) 
{
    int m = grid.size();
    int n = grid[0].size();
    int islands = numberOfIslands(grid, m, n);

    //Grid already disconnected
    if (islands > 1 or islands == 0) 
    {
        return 0;
    } 
			
    // check for 1 ans
    for (int i = 0 ; i < m; i ++) 
    {
        for (int j = 0; j < n; j++) 
        {
            if (grid[i][j] == 1) 
            {
                grid[i][j] = 0;
                islands = numberOfIslands(grid, m, n);
                grid[i][j] = 1; 
                if (islands > 1 || islands == 0)
                {
                    return 1;
                }
            }

        }
    }

    return 2; //It's always possible to break an island with 2 moves
}

/// Count Partitions With Max-Min Difference at Most K

/// Space Complexity - O(n) 
/// Time Complexity - O(n)
int countPartitions_Recursion(int i, vector<int>& nums, int k, vector<int>& dp) 
{
        if (i >= n)
        {
            return 1;
        }

        if (dp[i] != -1) 
        {
            return dp[i];
        }
            

        int count = 0;
        int minEl = INT_MAX;
        int maxEl = INT_MIN;

        for (int j = i; j < n; ++j) 
        {
            minEl = min(minEl, nums[j]);
            maxEl = max(maxEl, nums[j]);

            if (maxEl - minEl > k)
                break;

            count = (count + countPartitions_Recursion(j + 1, nums, k, dp));
        }

        return t[i] = count;
    }

int countPartitions(vector<int>& nums, int k) 
{
     n = nums.size();
    vector<int> dp(n, -1);
    return countPartitions_Recursion(0, nums, k, dp);
}

int countPartitions(vector<int>& nums, int k)
{
    int n = nums.size();

    vector<int> dp(n + 1, 0);
    vector<int> pref(n + 1, 0);

    dp[0] = 1;
    pref[0] = 1;

    deque<int> minQ, maxQ;
        
    int i = 0, j = 0;

    while (j < n) 
    {
        while (!maxQ.empty() && nums[j] > nums[maxQ.back()])
        {
            maxQ.pop_back();
        } 
        while (!minQ.empty() && nums[j] < nums[minQ.back()])
        {
            minQ.pop_back();
        }

        maxQ.push_back(j);
        minQ.push_back(j);

        while (nums[maxQ.front()] - nums[minQ.front()] > k) 
        {
            i++;
            if (!maxQ.empty() && maxQ.front() < i) maxQ.pop_front();
            if (!minQ.empty() && minQ.front() < i) minQ.pop_front();
        }

        dp[j + 1] = (pref[j] - (i > 0 ? pref[i - 1] : 0) + mod) % mod;
        pref[j + 1] = (pref[j] + dp[j + 1]) % mod;

        j++;
    }

    return dp[n];
}

/// Stock Buy n Sell (1 Transaction)

/// Space Complexity - O(n) 
/// Time Complexity - O(n) 
int Max_Profit_Single_Transaction(int n, int* arr)
{
    int least = INT_MAX;
    int profit = 0;
    int netprofit = 0;
    for(int i=0; i<n; i++)
    {
        least = min(least, arr[i]);
        profit = arr[i] - least;
        netprofit = max(netprofit, profit);
    }
    return netprofit;
}

/// Stock Buy n Sell (2 Transactions)

/// Space Complexity - O(n) 
/// Time Complexity - O(n) 
int Max_Profit_Two_Transaction(int n, int* arr)
{
    int bestbuy = INT_MAX;
    int profit = 0;
    int* sell = new int[n];
    for(int i=0; i<n; i++)
    {
        bestbuy = min(bestbuy, arr[i]);
        profit = max(profit, arr[i] - bestbuy);
        sell[i] = profit;
    }

    int bestsell = INT_MIN;
    profit = 0;
    int* buy = new int[n];
    for(int i=n-1; i>=0; i--)
    {
        bestsell = max(bestsell, arr[i]);
        profit = max(profit, bestsell - arr[i]);
        buy[i] = profit;
    }

    int netprofit = 0;
    for(int i=0; i<n; i++)
    {
        netprofit = max(netprofit, sell[i] + buy[i]);
    }
    return netprofit;
}

/// Stock Buy n Sell (Infinite Transactions)

/// Space Complexity - O(n * 2) 
/// Time Complexity - O(n * 2) 
int Max_Profit_Infinite_Transaction(int n, vector<int>& price)
{
    int dp[n + 1][2];
    memset(dp, 0, sizeof(dp));

    for(int i=n-1; i>=0; i--)
    {
        for(int buy=0; buy<2; buy++)
        {
            int profit = 0;
            if(buy == 0)
            {
                profit = max(price[i] + dp[i + 1][1], 0 + dp[i + 1][0]);
            }
            else if(buy == 1)
            {
                profit = max(-price[i] + dp[i + 1][0], 0 + dp[i + 1][1]);
            }
            dp[i][buy] = profit;
        }
    }
    return dp[0][1];
}

/// Stock Buy n Sell (at most 2 Transactions)

/// Space Complexity - O(n * 2 * 3) 
/// Time Complexity - O(n * 2 * 3) 
int maxProfit(vector<int>& prices)
{
    int n = prices.size();
    vector<vector<vector<int>>> dp(n + 1, vector<vector<int>>(2, vector<int>(3, 0)));

    for(int i=n-1; i>=0; i--)
    {
        for(int buy=0; buy<=1; buy++)
        {
            for(int cap=1; cap<=2; cap++)
            {
                if(buy == 1)
                {
                    dp[i][buy][cap] = max( -prices[i] + dp[i + 1][0][cap], 0 + dp[i + 1][1][cap]);
                }
                else
                {
                    dp[i][buy][cap] = max(prices[i] + dp[i + 1][1][cap - 1], 0 + dp[i + 1][0][cap]);
                }
            }
        }
    }
    return dp[0][1][2];
}

/// Stock Buy n Sell (at most K Transactions)

/// Space Complexity - O(n * 2 * k) 
/// Time Complexity - O(n * 2 * k) 
int maxProfit(vector<int>& prices, int k)
{
    int n = prices.size();
    vector<vector<int>> after(2, vector<int>(k + 1, 0));
    vector<vector<int>> curr(2, vector<int>(k + 1, 0));

    for(int i=n-1; i>=0; i--)
    {
        for(int buy=0; buy<=1; buy++)
        {
            for(int cap=1; cap<=k; cap++)
            {
                if(buy == 1)
                {
                    curr[buy][cap] = max( -prices[i] + after[0][cap], 0 + after[1][cap]);
                }
                else
                {
                    curr[buy][cap] = max(prices[i] + after[1][cap - 1], 0 + after[0][cap]);
                }
            }
        }
        after = curr;
    }
    return after[1][2];
}

/// Best Time to Buy and Sell Stock with Cool-down

/// Space Complexity - O(n * 2) 
/// Time Complexity - O(n * 2) 
int maxProfit(vector<int>& price)
{
    int n = price.size();
    int dp[n + 2][2];
    memset(dp, 0, sizeof(dp));

    for(int i=n-1; i>=0; i--)
    {
        for(int buy=0; buy<2; buy++)
        {
            int profit = 0;
            if(buy == 0)
            {
                profit = max(price[i] + dp[i + 2][1], 0 + dp[i + 1][0]);
            }
            else if(buy == 1)
            {
                profit = max(-price[i] + dp[i + 1][0], 0 + dp[i + 1][1]);
            }
            dp[i][buy] = profit;
        }
    }
    return dp[0][1];
}

/// Best Time to Buy and Sell Stock with Transaction Fee

/// Space Complexity - O(n * 2) 
/// Time Complexity - O(n * 2) 
int maxProfit(vector<int>& price, int fee)
{
    int n = price.size();
    int dp[n + 1][2];
    memset(dp, 0, sizeof(dp));

    for(int i=n-1; i>=0; i--)
    {
        for(int buy=0; buy<2; buy++)
        {
            int profit = 0;
            if(buy == 0)
            {
                profit = max(price[i] -fee + dp[i + 1][1], 0 + dp[i + 1][0]);
            }
            else if(buy == 1)
            {
                profit = max(-price[i] + dp[i + 1][0], 0 + dp[i + 1][1]);
            }
            dp[i][buy] = profit;
        }
    }
    return dp[0][1];
}

/// Stock Buy n Sell V

/// Space Complexity - O(n * K * 3) 
/// Time Complexity - O(n * K * 3) 
long long maximumProfit_Recursion(int i, int t, int state, int n, int K, vector<int>& prices, vector<vector<vector<long long>>>& dp) {
    // Base case
    if (i == n) {
        return (state == 0 ? 0 : LLONG_MIN / 2);
    }

    // Memo check
    if (dp[i][t][state] != -1) {
        return dp[i][t][state];
    }

    // Option 1: skip
    long long ans = dfs(i + 1, t, state, n, K, prices, dp);

    // Transitions
    if (state == 0) {
        // Buy → long
        ans = max(ans, dfs(i + 1, t, 1, n, K, prices, dp) - prices[i]);
        // Sell → short
        ans = max(ans, dfs(i + 1, t, 2, n, K, prices, dp) + prices[i]);
    }
    else if (state == 1 && t < K) {
        // Sell long
        ans = max(ans, dfs(i + 1, t + 1, 0, n, K, prices, dp) + prices[i]);
    }
    else if (state == 2 && t < K) {
        // Buy back short
        ans = max(ans, dfs(i + 1, t + 1, 0, n, K, prices, dp) - prices[i]);
    }

    return dp[i][t][state] = ans;
}

long long maximumProfit_DP(vector<int>& prices, int K) 
{
    int n = prices.size();
    vector<vector<vector<long long>>> dp(n + 1,vector<vector<long long>>(K + 1, vector<long long>(3, LLONG_MIN / 2)));

    // Base case
    for (int t = 0; t <= K; t++) 
    {
        dp[n][t][0] = 0;
        dp[n][t][1] = LLONG_MIN / 2;
        dp[n][t][2] = LLONG_MIN / 2;
    }

    for (int i = n - 1; i >= 0; i--) 
    {
        for (int t = 0; t <= K; t++) 
        {

            // no position
            dp[i][t][0] = max({
                dp[i + 1][t][0],
                dp[i + 1][t][1] - prices[i],
                dp[i + 1][t][2] + prices[i]
            });

            // holding long
            dp[i][t][1] = dp[i + 1][t][1];
            if (t < K) 
            {
                dp[i][t][1] = max(dp[i][t][1], dp[i + 1][t + 1][0] + prices[i]);
            }

            // holding short
            dp[i][t][2] = dp[i + 1][t][2];
            if (t < K) 
            {
                dp[i][t][2] = max(dp[i][t][2], dp[i + 1][t + 1][0] - prices[i]);
            }
        }
    }

    return dp[0][0][0];
}

/// Generate IP Addresses

/// Space Complexity - O(n) 
/// Time Complexity - O(3^4 * n)
bool IsValid(string str)
{
    if(str.size() == 0 || str.size() >= 4 || (str.size() > 1 && str[0] == '0'))
    {
        return false;
    }

    int num = stoi(str);
    if(num > 255)
    {
        return false;
    }
    return true;
}

void Generate_IP_Strings(string str, int i, int par, string temp, vector<string>& res)
{
    if(par == 4 || str.size() == i)
    {
        if(par == 4 && str.size() == i)
        {
            int n = temp.size();
            string value = temp.substr(0, n - 1);
            res.push_back(value);
        }
        return;
    }
    if(i + 1 <= str.size())
    {
        Generate_IP_Strings(str, i + 1, par + 1, temp + str.substr(i, 1) + ".", res);
    }
    if((i + 2 <= str.size()) && IsValid(str.substr(i, 2)) == true)
    {
        Generate_IP_Strings(str, i + 2, par + 1, temp + str.substr(i, 2) + ".", res);
    }
    if((i + 3 <= str.size()) && IsValid(str.substr(i, 3)) == true)
    {
        Generate_IP_Strings(str, i + 3, par + 1, temp + str.substr(i, 3) + ".", res);
    }
}

/// Number of time string - 2 appear as subsequence in string - 1

/// Space Complexity - O(n * m) 
/// Time Complexity - O(n * m)
int countWays(string a, string b, int m, int n, vector<vector<int>>& dp)
{
    if((m == 0 && n == 0) || n == 0)
    {
        return 1;
    }
    if(m == 0)
    {
        return 0;
    }
    if(dp[m][n] != -1) 
    {
        return dp[m][n];
    }
    int count = 0;
    if(a[m - 1] == b[n - 1])
    {
        count += countWays(a, b, m - 1, n - 1, dp);
    }
    count += countWays(a, b, m - 1, n, dp);
    return dp[m][n] = count;
}

/// Number of Ways to Paint N × 3 Grid

/// Space Complexity - O(1) 
/// Time Complexity - O(n)
int numOfWays(int n)
{
    long long x = 6, y = 6;

    for (int i = 2; i <= n; i++) {
        long long new_x = (3 * x + 2 * y);
        long long new_y = (2 * x + 2 * y);
        x = new_x;
        y = new_y;
    }

    return (x + y);
}

/// 2 keys Keyboard

/// Space Complexity - O(n) 
/// Time Complexity - O(n^2)
int minSteps(int n)
{
    vector<int> dp(n + 1, 0);
    
    for(int i=2; i<=n; i++)
    {
        dp[i] = i;
        for(int j=i-1; j>1; j--)
        {
            if(i % j == 0)
            {
                dp[i] = dp[j] + (i / j);
                break;
            }     
        }
    }
    return dp[n];
}

/// Maximum Number of Balanced Binary Tree with Height H

/// Space Complexity - O(n) 
/// Time Complexity - O(n) 
int balancedBTs(int n, int* arr)
{
    arr[0] = 1;
    arr[1] = 1;
    for(int i=2; i<=n; i++)
    {
        int x = arr[i - 1];
        int y = arr[i - 2];
        int temp1 = x * x;
        int temp2 = x * y * 2;
        arr[i] = temp1 + temp2;
    }
    return arr[n];
}

/// Optimal Tragedy To Win The Game

/// Space Complexity - O(n * n) 
/// Time Complexity - O(n * n) 
int maxCoins(vector<int>& arr, int n)
{
    int dp[n][n];
    memset(dp, 0, sizeof(dp));

	for(int g=0; g<n; g++)
    {
        int i = 0;
        for(int j=g; j<n; j++)
        {
            if(i == j)
            {
                dp[i][j] = arr[i];
            }
            else if(j - i == 1)
            {
                dp[i][j] = max(arr[i], arr[j]);
            }
            else
            {
                int temp1 = arr[i] + min(dp[i + 2][j], dp[i + 1][j - 1]);
                int temp2 = arr[j] + min(dp[i + 1][j - 1], dp[i][j - 2]);
                dp[i][j] = max(temp1, temp2);
            }
            i++;
        }
    }
    return dp[0][n - 1];
}

/// Perfect Squares

/// Space Complexity - O(n) 
/// Time Complexity - O(n^2) 
int numSquares(int n)
{
    vector<int> dp(n + 1, INT_MAX);
    dp[0] = 0;

    for(int i=1; i<=n; i++)
    {
        for(int j=1; j*j<=i; j++)
        {
            int temp = j * j;
            dp[i] = min(dp[i], 1 + dp[i - temp]);
        }
    }
    return dp[n];
}

/// Coin Change Problem (Combinations) 

/// Space Complexity - O(size * value) 
/// Time Complexity - O(size * value) 
int coinChangeCombination(vector<int>& coins, int target) 
{
    vector<long long> dp(target + 1, 0);
    dp[0] = 1;  // One way to make sum 0

    for (int coin : coins) 
    {
        for (int sum = coin; sum <= target; sum++) 
        {
            dp[sum] += dp[sum - coin];
        }
    }

    return dp[target];
}

/// Coin Change Problem (Permutations)

/// Space Complexity - O(size * value) 
/// Time Complexity - O(size * value) 
int coinChangePermutation(vector<int>& coins, int target) 
{
    vector<long long> dp(target + 1, 0);
    dp[0] = 1;  // One way to make sum 0

    for (int sum = 1; sum <= target; sum++) 
    {
        for (int coin : coins) 
        {
            if (sum >= coin) 
            {
                dp[sum] += dp[sum - coin];
            }
        }
    }

    return dp[target];
}

/// Last Stone Weight II

/// Space Complexity - O(n * sum) 
/// Time Complexity - O(n * sum) 
int lastStoneWeightII(vector<int>& stones)
{
    int n = stones.size();
    int totalSum = 0;
    for (int x : stones) totalSum += x;

    int cap = totalSum / 2;

    vector<vector<int>> dp(n + 1, vector<int>(cap + 1, 0));

    for (int i = 1; i <= n; i++) 
    {
        for (int j = 0; j <= cap; j++) 
        {

            // skip
            dp[i][j] = dp[i - 1][j];

            // take
            if (j >= stones[i - 1]) 
            {
                dp[i][j] = max(
                    dp[i][j],
                    stones[i - 1] + dp[i - 1][j - stones[i - 1]]
                );
            }
        }
    }

    int best = dp[n][cap];
    return totalSum - 2 * best;
}

/// Is Subset Sum to K Possible or Not
/// Partition In 2 Equal Subsets Possible or Not

/// Space Complexity - O(n * sum) 
/// Time Complexity - O(n * sum) 
bool canPartition(vector<int>& arr)
{
    int sum = accumulate(arr.begin(), arr.end(), 0);
    if(sum % 2 == 1)
    {
        return false;
    }

    int dp[arr.size() + 1][sum / 2 + 1];
    memset(dp, 0, sizeof(dp));

    for(int j=0; j<=sum/2; j++)
    {
        dp[0][j] = false;
    }
    for(int i=0; i<=arr.size(); i++)
    {
        dp[i][0] = true;
    }
    for(int i=1; i<=arr.size(); i++)
    {
        for(int j=1; j<=sum/2; j++)
        {
            if(j >= arr[i - 1])
            {
                dp[i][j] = dp[i - 1][j] || dp[i - 1][j - arr[i - 1]];
            }
            else
            {
                dp[i][j] = dp[i - 1][j];
            }
        }
    }
    return dp[arr.size()][sum / 2];
}

/// Is K Partition of Equal Sum Possible Or Not

/// Space Complexity - O(n) 
/// Time Complexity - O(n * 2^n) 
bool Can_Partition_K_Subset_Helper(vector<int>& arr, int idx, int n, int curr_sum, int target, int k, vector<bool>& visited)
{
    if(k == 1)
    {
        return true;
    }
    if(idx == n)
    {
        return false;
    }
    if(curr_sum == target)
    {
        return Can_Partition_K_Subset_Helper(arr, 0, n, 0, target, k - 1, visited);
    }

    for(int i=idx; i<n; i++)
    {
        if(visited[i] == false && curr_sum + arr[i] <= target)
        {
            visited[i] = true;
            if(Can_Partition_K_Subset_Helper(arr, i + 1, n, curr_sum + arr[i], target, k, visited) == true)
            {
                return true;
            }
            visited[i] = false;
        }
    }
    return false;
}

bool canPartitionKSubsets(vector<int>& arr, int k)
{
    int n = arr.size();
    vector<bool> visited(n, false);
    int sum = 0;
    for(auto x : arr)
    {
        sum += x;
    }
    if(k > n || sum % k != 0)
    {
        return false;
    }
    int target = sum / k;
    return Can_Partition_K_Subset_Helper(arr, 0, n, 0, target, k, visited);
}

/// K Partition Equal Subsets

/// Space Complexity - O(n + k) 
/// Time Complexity - O(k * k^n) 
void Get_Partition_K_Subset(int idx, int n, int filledbox, int* arr, int* sum, vector<vector<int>>& ele, int k)
{
    if(idx == n)
    {
        if(filledbox == k)
        {
            bool flag = true;
            for(int i=2; i<=k; i++)
            {
                if(sum[i - 1] != sum[i])
                {
                    flag = false;
                    break;
                }
            }
            if(flag == true)
            {
                for(int i=0; i<ele.size(); i++)
                {
                    for(int j=0; j<ele[i].size(); j++)
                    {
                        cout<<ele[i][j]<<" ";
                    }
                }
                cout<<endl;
            }
        }
        return;
    }
    for(int i=1; i<ele.size(); i++)
    {
        if(ele[i].size() > 0)
        {
            ele[i].push_back(arr[idx]);
            sum[i] += arr[idx];
            Get_Partition_K_Subset(idx + 1, n, filledbox, arr, sum, ele, k);
            ele[i].pop_back();
            sum[i] -= arr[idx];
        }
        else
        {
            ele[i].push_back(arr[idx]);
            sum[i] += arr[idx];
            Get_Partition_K_Subset(idx + 1, n, filledbox + 1, arr, sum, ele, k);
            ele[i].pop_back();
            sum[i] -= arr[idx];
            break;
        }
    }
}

/// Number of subsets with given difference
/// Target Sum

/// Space Complexity - O(n * sum) 
/// Time Complexity - O(n * sum) 
int Number_Of_Subset_Sum_To_K(vector<int>& arr, int k)
{
    int n = arr.size();
    vector<vector<int>> dp(n + 1, vector<int>(k + 1, 0));

    // Base case: sum = 0 → one subset (empty set)
    for (int i = 0; i <= n; i++)
        dp[i][0] = 1;

    for (int i = 1; i <= n; i++)
    {
        for (int j = 0; j <= k; j++)
        {
            if (arr[i - 1] <= j)
                dp[i][j] = dp[i - 1][j] + dp[i - 1][j - arr[i - 1]];
            else
                dp[i][j] = dp[i - 1][j];
        }
    }

    return dp[n][k];
}

/// Matchsticks to Square

/// Space Complexity - O(k) 
/// Time Complexity - O(4 * 4^n) 
bool Get_Partition_K_Subset(int idx, int n, vector<int>& arr, vector<int>& sides, int targetSum)
{
    if(idx == n)
    {
        for(int i=0; i<4; i++)
        {
            if(sides[i] != targetSum)
            {
                return false;
            }
        }
        return true;
    }
    for(int i=0; i<4; i++)
    {
        if(sides[i] + arr[idx] <= targetSum)
        {
            sides[i] += arr[idx];
            if(Get_Partition_K_Subset(idx + 1, n, arr, sides, targetSum) == true)
            {
                return true;
            }
            sides[i] -= arr[idx];
        }
    }
    return false;
}

bool makesquare(vector<int>& arr)
{
    int n = arr.size();
    int sum = 0;

    for(int i=0; i<n; i++)
    {
        sum += arr[i];
    }

    if(sum % 4 != 0)
    {
        return false;
    }

    sort(arr.begin(), arr.end(), greater<int>());
    int targetSum = sum / 4;
    int idx = 0;
    int filledbox = 0;
    vector<int> sides(4, 0);
    return Get_Partition_K_Subset(idx, n, arr, sides, targetSum);
}

/// Distinct Sum of All Possible Subsets (Subsequence)

/// Space Complexity - O(n * sum) 
/// Time Complexity - O(n * sum) 
vector<int> DistinctSum(vector<int> arr)
{
    int n = arr.size();
    int sum = accumulate(arr.begin(), arr.end(), 0);
    bool dp[n + 1][sum + 1] = {false};
    for(int i=0; i<=n; i++)
    {
        dp[i][0] = true;
    }
    for(int i=1; i<=n; i++)
    {
        for(int j=1; j<=sum; j++)
        {
            if(arr[i - 1] <= j)
            {
	             dp[i][j] = dp[i - 1][j - arr[i - 1]] || dp[i - 1][j];
            }
            else
            {
                dp[i][j] = dp[i - 1][j];
            }
        }
    }
    vector<int> ans;
    for(int i=0; i<=sum; i++)
    {
        if(dp[n][i] == true)
        {
            ans.push_back(i);
        }
    }
    return ans;
}

/// Binomial Coefficient nCr

/// Space Complexity - O(n) 
/// Time Complexity - O(2^n)

int binomialCoeff(int n, int k) 
{
    // Base cases
    if (k == 0 || k == n)
        return 1;

    if (k > n)
        return 0;

    // Recursive relation
    return binomialCoeff(n - 1, k - 1) + binomialCoeff(n - 1, k);  /// C(n,k) = C(n − 1, k − 1) + C(n − 1, k)
}

/// Freedom Trail 

/// Space Complexity - O(n * m)
/// Time Complexity - O(n * m * n)

/// Memoization
int findRotateSteps(string ring, string key) 
{
    int ringLength = ring.size();

    // character → indices map
    unordered_map<char, vector<int>> charToIndices;
    for (int i = 0; i < ringLength; i++) 
    {
        charToIndices[ring[i]].push_back(i);
    }

    // memoization map
    unordered_map<long long, int> memo;

    return dfs(0, 0, ring, key, ringLength, charToIndices, memo);
}

int dfs(int ringPos, int keyPos, string& ring, string& key, int ringLength, unordered_map<char, vector<int>>& charToIndices, unordered_map<long long, int>& memo)
{
    // Base case: all characters typed
    if (keyPos == key.size()) return 0;

    // Create unique state key
    long long state = ((long long)ringPos << 32) | keyPos;
    if (memo.count(state)) return memo[state];

    char targetChar = key[keyPos];
    int minSteps = INT_MAX;

    // Try all positions of targetChar
    for (int targetPos : charToIndices[targetChar]) 
    {
        int distance = abs(targetPos - ringPos);
        int rotateSteps = min(distance, ringLength - distance);

        int total = rotateSteps + 1 + dfs(targetPos, keyPos + 1, ring, key, ringLength, charToIndices, memo);

        minSteps = min(minSteps, total);
    }

    return memo[state] = minSteps;
}

/// DP
int findRotateSteps(string ring, string key) 
{
    int R = ring.size();
    int K = key.size();

    // Map character → indices in ring
    unordered_map<char, vector<int>> charToIndices;
    for (int i = 0; i < R; i++) 
    {
        charToIndices[ring[i]].push_back(i);
    }

    // dp[i][j] = min steps to type key[i..] when ring at j
    vector<vector<int>> dp(K + 1, vector<int>(R, INT_MAX));

    // Base case
    for (int j = 0; j < R; j++) 
    {
        dp[K][j] = 0;
    }

    // Fill DP table from back
    for (int i = K - 1; i >= 0; i--) 
    {
        for (int j = 0; j < R; j++) 
        {
            for (int p : charToIndices[key[i]]) 
            {
                int dist = abs(p - j);
                int rotate = min(dist, R - dist);
                dp[i][j] = min(dp[i][j], rotate + 1 + dp[i + 1][p]);
            }
        }
    }

    // Start at ring position 0
    return dp[0][0];
}

/// Painting a Grid With Three Different Colors 

/// Space Complexity - O(S * m + n * S)
/// Time Complexity - O(2^m + S^2 * m + S * n * avgDegree)

// Memoization
void generateValidCols(int row, int m, vector<int>& col, vector<vector<int>>& validCols) 
{
    if (row == m) 
    {
        validCols.push_back(col);
        return;
    }

    for (int color = 0; color < 3; color++) 
    {
        if (row > 0 && col[row - 1] == color) continue;
        
        col[row] = color;
        generateValidCols(row + 1, m, col, validCols);
    }
}

bool isCompatibleHorizontally(const vector<int>& a, const vector<int>& b, int m) 
{
    for (int i = 0; i < m; i++) 
    {
        if (a[i] == b[i]) return false;
    }
    return true;
}

int colorTheGrid_DFS(int col, int n, int prev, const vector<vector<int>>& adj, unordered_map<long long, int>& memo) 
{
    if (col == n) return 1;

    long long key = ((long long)col << 32) | prev; // [ col (32 bits) ][ prev (32 bits) ]
    if (memo.count(key)) return memo[key];

    long long ways = 0;
    for (int next : adj[prev]) 
    {
        ways += colorTheGrid_DFS(col + 1, n, next, adj, memo);
    }

    return memo[key] = ways;
}

int colorTheGrid(int m, int n) 
{
    // Step 1: Generate valid columns
    vector<vector<int>> validCols;
    vector<int> col(m);
    generateValidCols(0, m, col, validCols);

    int S = validCols.size();

    // Step 2: Build adjacency list
    vector<vector<int>> adj(S);
    for (int i = 0; i < S; i++) 
    {
        for (int j = i + 1; j < S; j++) 
        {
            if (isCompatibleHorizontally(validCols[i], validCols[j], m)) 
            {
                adj[i].push_back(j);
            }
        }
    }

    // Step 3: DP recursion
    unordered_map<long long, int> memo;
    long long result = 0;

    for (int i = 0; i < S; i++) 
    {
        result += colorTheGrid_DFS(1, n, i, adj, memo);
    }

    return result;
}

/// Memoization Optimized
int getColor(int colState, int row, int m) 
{
    return (colState >> ((m - row - 1) * 2)) & 3;
}

int colorTheGrid(int m, int n, int row, int col, int currMask, int prevMask, unordered_map<long long, int> memo) 
{
    // Finished all columns
    if (col == n) return 1;

    // Finished current column → move to next column
    if (row == m) 
    {
        return colorTheGrid(m, n, 0, col + 1, 0, currMask, memo);
    }

    // Create unique DP key
    long long key = ((long long)col << 40) | ((long long)currMask << 20) | prevMask;

    if (memo.count(key)) return memo[key];

    // Get colors that cannot be used
    int upColor = (row > 0) ? (currMask & 3) : 0;
    int leftColor = getColor(prevMask, row, m);

    int ways = 0;

    // Try all 3 colors
    for (int color = 1; color <= 3; color++) 
    {
        if (color != upColor && color != leftColor) 
        {
            int newMask = (currMask << 2) | color;
            ways = (ways + colorTheGrid(m, n, row + 1, col, newMask, prevMask, memo)) % mod;
        }
    }

    return memo[key] = ways;
}

/// Painting The Fence

/// Space Complexity - O(n) 
/// Time Complexity - O(n) 
int countWays(int n, int k) 
{
    if (n == 1) return k;

    long same = k;                 // first two same
    long diff = k * (k - 1);       // first two different

    for (int i = 3; i <= n; i++) 
    {
        long newSame = diff;
        long newDiff = (same + diff) * (k - 1);

        same = newSame;
        diff = newDiff;
    }

    return same + diff;
}

/// Paint House I

/// Space Complexity - O(n) 
/// Time Complexity - O(n)
int minCost(vector<vector<int>>& costs) 
{
    int n = costs.size();
    if (n == 0) return 0;

    vector<vector<int>> dp(n, vector<int>(3, 0));

    // Base case
    dp[0][0] = costs[0][0];
    dp[0][1] = costs[0][1];
    dp[0][2] = costs[0][2];

    // Fill DP table
    for (int i = 1; i < n; i++) 
    {
        dp[i][0] = costs[i][0] + min(dp[i-1][1], dp[i-1][2]);
        dp[i][1] = costs[i][1] + min(dp[i-1][0], dp[i-1][2]);
        dp[i][2] = costs[i][2] + min(dp[i-1][0], dp[i-1][1]);
    }

    return min({dp[n-1][0], dp[n-1][1], dp[n-1][2]});
}

/// Paint House II

/// Space Complexity - O(n * k) 
/// Time Complexity - O(n * k)
int minCostII(vector<vector<int>>& costs) 
{
    int n = costs.size();
    int k = costs[0].size();

    int min1 = 0, min2 = 0, idx1 = -1;

    for (int i = 0; i < n; i++) 
    {
        int newMin1 = INT_MAX, newMin2 = INT_MAX, newIdx1 = -1;

        for (int j = 0; j < k; j++) 
        {
            int cost = costs[i][j] + (j == idx1 ? min2 : min1);

            if (cost < newMin1) 
            {
                newMin2 = newMin1;
                newMin1 = cost;
                newIdx1 = j;
            } 
            else if (cost < newMin2) 
            {
                newMin2 = cost;
            }
        }

        min1 = newMin1;
        min2 = newMin2;
        idx1 = newIdx1;
    }

    return min1;
}

/// Paint House III

/// Space Complexity - O(m * target * n)
/// Time Complexity - O(m * target * n^2)
int dp[101][101][21]; 

int minCostHelper(vector<int>& houses, vector<vector<int>>& cost, int i, int neighborhoods, int prevColor, int m, int n, int target) 
{
    if (neighborhoods > target)
    {
        return INT_MAX;
    } 
    if (i == m)
    {
        return (neighborhoods == target) ? 0 : INT_MAX;
    } 

    if (dp[i][neighborhoods][prevColor] != -1) 
    {
        return dp[i][neighborhoods][prevColor];
    }


    int minCost = INT_MAX;

    if (houses[i] != 0) 
    {
        int currColor = houses[i];
        int newNeighborhoods = neighborhoods + (currColor != prevColor);
        minCost = minCostHelper(houses, cost, i + 1, newNeighborhoods, currColor, m, n, target);
    } 
    else 
    {
        for (int color = 1; color <= n; ++color) 
        {
            int newNeighborhoods = neighborhoods + (color != prevColor);
            int next = minCostHelper(houses, cost, i + 1, newNeighborhoods, color, m, n, target);
            if (next != INT_MAX)
            {
                minCost = min(minCost, cost[i][color - 1] + next);
            }
        }
    }

    return dp[i][neighborhoods][prevColor] = minCost;
}

/// Paint House IV

/// Space Complexity - O(n * 4 * 4)
/// Time Complexity - O(3 * 3 * n / 2 * 4 * 4)
long long housePaintHelper(int idx, int last, int next, int n, vector<vector<int>>& cost, vector<vector<vector<long long>>>& dp)
{
    if(idx >= n / 2)
    {
        return 0;
    }

    if(dp[idx][last][next] != -1)
    {
        return dp[idx][last][next];
    }

    long long minCost = LLONG_MAX;

    for(int j=0; j<3; j++)
    {
        for(int k=0; k<3; k++)
        {
            if(j != k && j != last && k != next)
            {
                minCost = min(minCost, cost[idx][j] + cost[n - idx - 1][k] + housePaintHelper(idx + 1, j, k, n, cost, dp));
            }
        }
    }
    return dp[idx][last][next] = minCost;
}

long long minCost(int n, vector<vector<int>>& cost) 
{
    vector<vector<vector<long long>>>dp(n + 1, vector<vector<long long>>(4, vector<long long>(4, -1)));
    return housePaintHelper(0, 3, 3, n, cost, dp);
}

/// Maximum Dot Product

/// Space Complexity - O(n * m) 
/// Time Complexity - O(n * m) 
int maxDotProduct(vector<int>& nums1, vector<int>& nums2) 
{
    int n = nums1.size();
    int m = nums2.size();

    const int NEG_INF = -1e9;
    vector<vector<int>> memo(n, vector<int>(m, INT_MIN));

    function<int(int, int)> dp = [&](int i, int j) -> int {
        if (i == n || j == m)
            return NEG_INF;

        if (memo[i][j] != INT_MIN)
            return memo[i][j];

        int take = nums1[i] * nums2[j];

        int ans = max({
            take,                         // start & end here
            take + dp(i + 1, j + 1),      // take both & continue
            dp(i + 1, j),                 // skip nums1[i]
            dp(i, j + 1)                  // skip nums2[j]
        });

        return memo[i][j] = ans;
    };

    return dp(0, 0);
}

/// Length of Longest Fibonacci Subsequence

/// Space Complexity - O(n * 2) 
/// Time Complexity - O(n * m) 
int lenLongestFibSubseq(vector<int>& arr)
{
    int n = arr.size();
    unordered_map<int,int> mp;

    for(int i=0; i<n; i++)
    {
        mp[arr[i]] = i;
    }

    vector<vector<int>> dp(n, vector<int>(n, 2));

    int maxLength = 0;

    for(int i=0; i<n; i++)
    {
        for(int j=0; j<i; j++) 
        {
            int prevNum = arr[i] - arr[j];
            if(mp.find(prevNum) != mp.end())
            {
                int k = mp[prevNum];
                if(k < j) 
                {
                    dp[j][i] = max(dp[j][i], dp[k][j] + 1);
                    maxLength = max(maxLength, dp[j][i]);
                }
            }
        }
    }
    return maxLength > 2 ? maxLength : 0;
}

/// Decoding Ways

/// Space Complexity - O(n) 
/// Time Complexity - O(n) 
int numDecodings(string str)
{
    int n = str.size();
    int dp[n + 1];
    memset(dp, 0, sizeof(dp));
    dp[0] = 1;
    dp[1] = 1;
    if(str[0] == '0')
    {
        return 0;
    }
    for(int i=2; i<=n; i++)
    {
        if(str[i - 1] > '0')
        {
            dp[i] = dp[i] + dp[i - 1];
        }
        if(str[i - 2] == '1' || (str[i - 2] == '2' && str[i - 1] <= '6'))
        {
            dp[i] = dp[i] + dp[i - 2];
        }
    }
    return dp[n];
}

/// Assembly Line Scheduling Problem

/// Space Complexity - O(n) 
/// Time Complexity - O(n)
int assemblyLineScheduling(vector<int>& entry, vector<int>& exit, vector<vector<int>>& station, vector<vector<int>>& transfer)
{
    int n = station[0].size();   // number of stations

    vector<int> dp1(n), dp2(n);

    // Base case: first station
    dp1[0] = entry[0] + station[0][0];
    dp2[0] = entry[1] + station[1][0];

    // Fill DP for remaining stations
    for (int i = 1; i < n; i++)
    {
        dp1[i] = min(
            dp1[i - 1],                          // stay on line 1
            dp2[i - 1] + transfer[1][i - 1]      // switch from line 2
        ) + station[0][i];

        dp2[i] = min(
            dp2[i - 1],                          // stay on line 2
            dp1[i - 1] + transfer[0][i - 1]      // switch from line 1
        ) + station[1][i];
    }

    // Add exit cost
    return min(dp1[n - 1] + exit[0], dp2[n - 1] + exit[1]);
}

/// Travelling Salesman Problem

/// Space Complexity - O(n * 2^n) 
/// Time Complexity - O(n * 2^n)
int Travelling_Salesman_Helper(vector<vector<int>>& cost, int start, vector<vector<int>>& dp, int mask)
{
    int n = cost.size();
    if(mask == (1 << n) - 1)
    {
        return cost[start][0];
    }

    if(dp[start][mask] != -1)
    {
        return dp[start][mask];
    }

    int ans = INT_MAX;

    for(int nextCity = 0; nextCity<n; nextCity++)
    {
        if((mask & (1 << nextCity)) == 0)
        {
            int newMask = (mask | (1 << nextCity));
            ans = min(ans, cost[start][nextCity] + Travelling_Salesman_Helper(cost, nextCity, dp, newMask));
        }
    }
    return dp[start][mask] = ans;
}

/// Maximum Score Words Formed By Letters

/// Space Complexity - O(n) because of recursion tree
/// Time Complexity - O(2^n * n * lenOfWord) 
int totalScore = 0;

void maxScoreWordsHelper(int idx, unordered_map<char, int> letterCount, int currScore, vector<string>& words, vector<int>& score)
{
    totalScore = max(totalScore, currScore);
    if (idx == words.size())
    {
        return;
    }

    for (int i=idx; i<words.size(); ++i) 
    {
        unordered_map<char, int> tmpCounter = letterCount;
        string word = words[i];
        int wordScore = 0;
        bool isValid = true;

        for (char ch : word) 
        {
            if (tmpCounter[ch] > 0) 
            {
                tmpCounter[ch]--;
                wordScore += score[ch - 'a'];
            } 
            else 
            {
                isValid = false;
                break;
            }
        }

        if (isValid) 
        {
            maxScoreWordsHelper(i + 1, tmpCounter, currScore + wordScore, words, score);
        }
    }   
}

int maxScoreWords(vector<string>& words, vector<char>& letters, vector<int>& score) 
{
    unordered_map<char, int> lettersCount;
    for(char letter : letters) 
    {
        lettersCount[letter]++;
    } 
    maxScoreWordsHelper(0, lettersCount, 0, words, score);
    return totalScore; 
}

/// Word Wrap Problem

/// Space Complexity - O(n * n) 
/// Time Complexity - O(n * n) 
int solveWordWrap(vector<int>& words, int maxWidth)
{
    int n = words.size();

    // spaceLeft[i][j] = remaining spaces if words i..j are placed in one line
    vector<vector<int>> spaceLeft(n, vector<int>(n, 0));

    for (int i = 0; i < n; i++)
    {
        spaceLeft[i][i] = maxWidth - words[i];

        for (int j = i + 1; j < n; j++)
        {
            spaceLeft[i][j] = spaceLeft[i][j - 1] - words[j] - 1;
        }
    }

    // cost[i][j] = cost of putting words i..j in one line
    vector<vector<int>> cost(n, vector<int>(n, 0));

    for (int i = 0; i < n; i++)
    {
        for (int j = i; j < n; j++)
        {
            if (spaceLeft[i][j] < 0)
            {
                cost[i][j] = INT_MAX;   // not possible
            }
            else if (j == n - 1)
            {
                cost[i][j] = 0;         // last line has no extra cost
            }
            else
            {
                cost[i][j] = spaceLeft[i][j] * spaceLeft[i][j];
            }
        }
    }

    // dp[i] = minimum cost to arrange words 0..i
    vector<int> dp(n, INT_MAX);

    for (int i = 0; i < n; i++)
    {
        for (int j = 0; j <= i; j++)
        {
            if (cost[j][i] == INT_MAX) continue;

            if (j == 0)
            {
                dp[i] = cost[j][i];
            }
            else if (dp[j - 1] != INT_MAX)
            {
                dp[i] = min(dp[i], dp[j - 1] + cost[j][i]);
            }
        }
    }

    return dp[n - 1];
}

/// Burst Balloon Problem

/// Space Complexity - O(n * n) 
/// Time Complexity - O(n * n * n) 
int BurstBalloons(const vector<int>& nums)
{
    int n = nums.size();

    // dp[i][j] = max coins from bursting balloons in range [i, j]
    vector<vector<int>> dp(n, vector<int>(n, 0));

    // gap = length of the interval
    for (int gap = 0; gap < n; gap++)
    {
        for (int i = 0, j = gap; j < n; i++, j++)
        {
            int maxCoins = 0;

            // Try every balloon k as the last balloon to burst
            for (int k = i; k <= j; k++)
            {
                int leftCoins  = (k > i) ? dp[i][k - 1] : 0;
                int rightCoins = (k < j) ? dp[k + 1][j] : 0;

                int leftValue  = (i == 0)     ? 1 : nums[i - 1];
                int rightValue = (j == n - 1) ? 1 : nums[j + 1];

                int currCoins = leftValue * nums[k] * rightValue;

                maxCoins = max(maxCoins, leftCoins + currCoins + rightCoins);
            }

            dp[i][j] = maxCoins;
        }
    }

    return dp[0][n - 1];
}

/// Optimal Binary Search Tree

/// Space Complexity - O(n^2) 
/// Time Complexity - O(n^2) 
int OptimalBST(const vector<int>& keys, const vector<int>& freq) 
{
    int n = keys.size();

    // dp[i][j] = minimum cost of optimal BST for keys i to j
    vector<vector<int>> dp(n, vector<int>(n, 0));

    // gap represents the length of the interval
    for (int gap = 0; gap < n; gap++) 
    {
        for (int i = 0, j = gap; j < n; i++, j++) 
        {
            // Case 1: Single key
            if (i == j) 
            {
                dp[i][j] = freq[i];
            }
            // Case 2: Two keys
            else if (j == i + 1) 
            {
                dp[i][j] = min(freq[i] * 2 + freq[j], freq[i] + freq[j] * 2);
            }
            // Case 3: More than two keys
            else 
            {
                int sumFreq = 0;
                for (int k = i; k <= j; k++) 
                {
                    sumFreq += freq[k];
                }

                int minCost = INT_MAX;

                // Try each key as root
                for (int root = i; root <= j; root++) 
                {
                    int leftCost  = (root > i) ? dp[i][root - 1] : 0;
                    int rightCost = (root < j) ? dp[root + 1][j] : 0;

                    minCost = min(minCost, leftCost + rightCost + sumFreq);
                }

                dp[i][j] = minCost;
            }
        }
    }

    return dp[0][n - 1];
}

/// Boolean Parenthesization

/// Space Complexity - O(n^2) 
/// Time Complexity - O(n^3) 
int countWays(int size, string S) 
{
    vector<char> operands;
    vector<char> operators;

    // Separate operands and operators
    for (char c : S) {
        if (c == 'T' || c == 'F')
            operands.push_back(c);
        else
            operators.push_back(c);
    }

    int n = operands.size();

    vector<vector<int>> dpT(n, vector<int>(n, 0));
    vector<vector<int>> dpF(n, vector<int>(n, 0));

    // Gap DP
    for (int g = 0; g < n; g++) 
    {
        for (int i = 0, j = g; j < n; i++, j++) 
        {

            // Base case
            if (g == 0) {
                if (operands[i] == 'T') {
                    dpT[i][j] = 1;
                    dpF[i][j] = 0;
                } else {
                    dpT[i][j] = 0;
                    dpF[i][j] = 1;
                }
            }
            else {
                for (int k = i; k < j; k++) {
                    char op = operators[k];

                    int lT = dpT[i][k];
                    int lF = dpF[i][k];
                    int rT = dpT[k + 1][j];
                    int rF = dpF[k + 1][j];

                    if (op == '&') {
                        dpT[i][j] = (dpT[i][j] + lT * rT);
                        dpF[i][j] = (dpF[i][j] + lT * rF + lF * rT + lF * rF);
                    }
                    else if (op == '|') {
                        dpT[i][j] = (dpT[i][j] + lT * rT + lT * rF + lF * rT);
                        dpF[i][j] = (dpF[i][j] + lF * rF);
                    }
                    else if (op == '^') {
                        dpT[i][j] = (dpT[i][j] + lT * rF + lF * rT);
                        dpF[i][j] = (dpF[i][j] + lT * rT + lF * rF);
                    }
                }
            }
        }
    }

    return dpT[0][n - 1];
}

/// Wild-card Pattern Matching

/// Space Complexity - O(n * m) 
/// Time Complexity - O(n * m) 
int wildCard(string pat, string str)
{
    bool dp[pat.size() + 1][str.size() + 1];
    memset(dp, 0, sizeof(dp));
    dp[0][0] = true;
    for(int i=1; i<=pat.size(); i++)
    {
        if(pat[i - 1] == '*')
        {
            dp[i][0] = true;
        }
    }
    for(int i=1; i<=pat.size(); i++)
    {
        for(int j=1; j<=str.size(); j++)
        {
            if(pat[i - 1] == str[j - 1] || pat[i - 1] == '?')
            {
                dp[i][j] = dp[i - 1][j - 1];
            }
            else if(pat[i - 1] == '*')
            {
                if(dp[i - 1][j] == true || dp[i][j - 1] == true)
                {
                    dp[i][j] = true;
                }
            }
        }
    }
    return dp[pat.size()][str.size()];
}

/// Regular Expression II

/// Space Complexity - O(n * m) 
/// Time Complexity - O(n * m) 
int isMatch(string str, string pat)
{
    bool dp[pat.size() + 1][str.size() + 1];
    memset(dp, 0, sizeof(dp));
    dp[0][0] = true;
    for(int i=1; i<=pat.size(); i++)
    {
        if(pat[i - 1] == '*')
        {
            dp[i][0] = dp[i - 2][0];
        }
    }
    for(int i=1; i<=pat.size(); i++)
    {
        for(int j=1; j<=str.size(); j++)
        {
            if(pat[i - 1] == str[j - 1] || pat[i - 1] == '.')
            {
                dp[i][j] = dp[i - 1][j - 1];
            }
            else if(pat[i - 1] == '*')
            {
                dp[i][j] = dp[i - 2][j];

                else if(pat[i - 2] == str[j - 1] || pat[i - 2] == '.')
                {
                    dp[i][j] = dp[i][j] || dp[i][j - 1];
                }
            }
        }
    }
    return dp[pat.size()][str.size()];
}

/// Arrange II

/// Space Complexity - O(n * n) 
/// Time Complexity - O(2^n) 
int Horses_And_Stables(int idx, string str, int k, vector<vector<int>>& dp)
{
    if(idx == str.size())
    {
        return 0;
    }

    if(k == 1)
    {
        int white = 0;
        int black = 0;
        for(int i=idx; i<str.size(); i++)
        {
            if(str[i] == 'W')
            {
                white++;
            }
            else
            {
                black++;
            }
        }
        return (white * black);
    }

    if(dp[idx][k] != -1)
    {
        return dp[idx][k];
    }

    int min_res = INT_MAX;
    for(int i=idx; i<str.size(); i++)
    {
        int white = 0;
        int black = 0;
        for(int j=idx; j<=i; j++)
        {
            if(str[i] == 'W')
            {
                white++;
            }
            else
            {
                black++;
            }
        }
        min_res = min(min_res, (white * black) + Horses_And_Stables(i + 1, str, k - 1, dp));
    }
   return dp[idx][k] = min_res;
}

/// Minimum Number of Refueling Stops

/// Space Complexity - O(n * target)
/// Time Complexity - O(n * target) 

/// Memoization
int minRefuelStops_Recursion(int index, long long fuel, vector<vector<int>>& stations, int target, unordered_map<string, int>& memo) 
{
    // Base case: already reached target
    if (fuel >= target) return 0;

    // No more stations left
    if (index == stations.size()) return INT_MAX;

    // Memo key
    string key = to_string(index) + "," + to_string(fuel);
    if (memo.count(key)) return memo[key];

    int stationPos = stations[index][0];
    int fuelAtStation = stations[index][1];

    // Option 1: Skip this station
    int skip = minRefuelStops_Recursion(index + 1, fuel, stations, target, memo);

    // Option 2: Take fuel from this station (only if reachable)
    int take = INT_MAX;
    if (fuel >= stationPos) 
    {
        int res = minRefuelStops_Recursion(index + 1, fuel + fuelAtStation, stations, target, memo);
        if (res != INT_MAX) 
        {
            take = res + 1;
        }
    }

    int result = min(skip, take);
    memo[key] = result;
    return result;
}

/// DP
int minRefuelStops(int target, int startFuel, vector<vector<int>>& stations) 
{
    int n = stations.size();
    vector<long long> dp(n + 1, 0);
    dp[0] = startFuel;

    for (int i = 0; i < n; i++) 
    {
        int pos = stations[i][0];
        int fuel = stations[i][1];

        for (int j = i; j >= 0; j--) 
        {
            if (dp[j] >= pos) 
            {
                dp[j + 1] = max(dp[j + 1], dp[j] + fuel);
            }
        }
    }

    for (int j = 0; j <= n; j++) 
    {
        if (dp[j] >= target) return j;
    }

    return -1;
}

/// Priority Queue
int minRefuelStops(int target, int startFuel, vector<vector<int>>& stations) 
{
    // Max heap to store fuels of reachable stations
    priority_queue<int> maxHeap;

    long long fuel = startFuel;  // current reachable distance
    int refuels = 0;             // number of refuels
    int i = 0;                   // station index
    int n = stations.size();

    while (fuel < target) 
    {
        // Add all reachable stations to heap
        while (i < n && stations[i][0] <= fuel) 
        {
            maxHeap.push(stations[i][1]);
            i++;
        }

        // No station to refuel from
        if (maxHeap.empty()) 
        {
            return -1;
        }

        // Refuel at station with maximum fuel
        fuel += maxHeap.top();
        maxHeap.pop();
        refuels++;
    }

    return refuels;
}

/// Minimum Operations to Reduce an Integer to 0

/// Space Complexity - O(logn)
/// Time Complexity - O(logn)
int dp(int n, unordered_map<int, int>& memo) 
{
    // Base case
    if (n == 0) return 0;

    // If n is already a power of two
    if ((n & (n - 1)) == 0) 
    {
        memo[n] = 1;
        return 1;
    }

    // Memoization check
    if (memo.count(n)) return memo[n];

    // Find the smallest power of 2 greater than n
    int power = 1;
    while (power < n) 
    {
        power <<= 1;
    }

    // Two choices
    int option1 = dp(power - n, memo);
    int option2 = dp(n - (power >> 1), memo);

    int minOps = 1 + min(option1, option2);
    return memo[n] = minOps;
}

/// Remove Boxes

/// Space Complexity - O(n^3) 
/// Time Complexity - O(n^4)
int helper(int i, int j, int streak, vector<int>& boxes, vector<vector<vector<int>>>& dp)
{
    if (i > j) return 0;

    if (dp[i][j][streak] != -1)
        return dp[i][j][streak];

    // Merge consecutive boxes of same color at the start
    while (i + 1 <= j && boxes[i] == boxes[i + 1])
    {
        i++;
        streak++;
    }

    // Option 1: Remove boxes[i] now
    int best = (streak + 1) * (streak + 1) + helper(i + 1, j, 0, boxes, dp);

    // Option 2: Try to merge boxes[i] with same color later
    for (int k = i + 1; k <= j; k++)
    {
        if (boxes[k] == boxes[i])
        {
            best = max(best, helper(i + 1, k - 1, 0, boxes, dp) + helper(k, j, streak + 1, boxes, dp));
        }
    }

    return dp[i][j][streak] = best;
}

/// Strange Printer

/// Space Complexity - O(n^2) 
/// Time Complexity - O(n^3)
int solve(int i, int j, string &s, vector<vector<int>> &dp) 
{
    if (i > j) return 0;

    if (dp[i][j] != -1) return dp[i][j];

    char firstChar = s[i];

    // Skip all continuous same characters
    int mid = i + 1;
    while (mid <= j && s[mid] == firstChar) 
    {
        mid++;
    }

    // Case 1: Print s[i] alone
    int ans = 1 + solve(mid, j, s, dp);

    // Case 2: Try to merge prints
    for (int k = mid; k <= j; k++) 
    {
        if (s[k] == firstChar) 
        {
            int better = solve(mid, k - 1, s, dp) + solve(k, j, s, dp);
            ans = min(ans, better);
        }
    }

    return dp[i][j] = ans;
}

/// Shopping Offers

/// Space Complexity - O(O(number of states))
/// Time Complexity - O(O( (product of (needs[i]+1)) × specialSize × priceSize ))
int findMinCost(vector<int>& price, vector<vector<int>>& special, vector<int>& needs, unordered_map<string, int>& memo) 
{
    // Convert needs to string key for memoization
    string key;
    for (int x : needs) 
    {
        key += to_string(x) + ",";
    }

    if (memo.count(key)) return memo[key];

    // Cost without any special offer
    int minCost = 0;
    for (int i = 0; i < needs.size(); i++) 
    {
        minCost += price[i] * needs[i];
    }

    // Try every special offer
    for (auto& offer : special) 
    {
        vector<int> newNeeds;
        bool isOfferValid = true;

        for (int i = 0; i < needs.size(); i++) 
        {
            if (needs[i] < offer[i]) 
            {
                isOfferValid = false;
                break;
            }
            newNeeds.push_back(needs[i] - offer[i]);
        }

        if (isOfferValid) 
        {
            int offerPrice = offer.back();
            minCost = min(minCost, offerPrice + findMinCost(price, special, newNeeds, memo));
        }
    }

    memo[key] = minCost;
    return minCost;
}

/// Nth catalan number
/// Count Number of Binary Search Trees with N Nodes

/// Space Complexity - O(n^2) 
/// Time Complexity - O(n) 
int GetNthCatalanNumber(int n)
{
    if (n <= 1) return 1;

    vector<long long> dp(n + 1, 0);
    dp[0] = 1;
    dp[1] = 1;

    for (int i = 2; i <= n; i++)
    {
        for (int j = 0; j < i; j++)
        {
            dp[i] += dp[j] * dp[i - j - 1];
        }
    }

    return dp[n];
}

/// Ways of Polygon Triangulation

/// Space Complexity - O(n) 
/// Time Complexity - O(n^2) 
int Get_All_Ways_Of_Polygon_Triangulation(int n)
{
    if(n == 0 || n == 1 || n == 2 || n == 3)
    {
        return 1;
    }
    // -->> dp[n] == catalan(n - 2)
    return Get_Nth_Catalan_Number(n - 2);
}

/// Special Keyboard

/// Space Complexity - O(n) 
/// Time Complexity - O(n^2) 
int optimalKeys(int n)
{
    int* dp = new int[n + 1];
    for(int i=0; i<=n; i++)
    {
        dp[i] = i;
    }
    for(int i=4; i<=n; i++)
    {
        int j = 0;
        while(i - 3 - j >= 1)
        {
            dp[i] = max(dp[i], dp[i - 3 - j] * (j + 2));
            j++;
        }
    }
    return dp[n];
}

/// Unique BST's 2

/// Space Complexity - O(catlan(n)) 
/// Time Complexity - O(2^n * n * catlan(n) * catlan(n)) 
class TreeNode
{
    public:
    int val;
    TreeNode* left;
    TreeNode* right;

    TreeNode(int val)
    {
        this->val = val;
        this->left = NULL;
        this->right = NULL;
    }
};

vector<TreeNode*> Construct_Trees(int start, int end)
{
    vector<TreeNode*> list;

    if (start > end)
    {
        list.push_back(NULL);
        return list;
    }

    for(int i=start; i<=end; i++)
    {
        vector<TreeNode*> leftSubtree  = Construct_Trees(start, i - 1);
        vector<TreeNode*> rightSubtree = Construct_Trees(i + 1, end);

        for(int j=0; j<leftSubtree.size(); j++)
        {
            TreeNode* left = leftSubtree[j];
            for(int k=0; k<rightSubtree.size(); k++)
            {
                TreeNode* right = rightSubtree[k];
                TreeNode* root = new TreeNode(i);
                root->left = left;
                root->right = right;
                list.push_back(root);
            }
        }
    }
    return list;
}

/// All Possible Full Binary Trees

/// Space Complexity - O(2^n - 2) 
/// Time Complexity - O(2^n) 
vector<TreeNode*> Get_All_Full_Binary_Tree(int n)
{
    vector<TreeNode*> ans;
    if(n == 1)
    {
        TreeNode* root = new TreeNode(0);
        ans.push_back(root);
        return ans;
    }

    for(int i=1; i<n; i+=2)
    {
        vector<TreeNode*> Lans = Get_All_Full_Binary_Tree(i);
        vector<TreeNode*> Rans = Get_All_Full_Binary_Tree(n - i - 1);

        for(int j=0; j<Lans.size(); j++)
        {
            for(int k=0; k<Rans.size(); k++)
            {
                TreeNode* root = new TreeNode(0);
                root->left = Lans[j];
                root->right = Rans[k];
                ans.push_back(root);
            }
        }
    }
    return ans;
}

/// Maximum Subsequence Sum such that no three are Consecutive

/// Space Complexity - O(n) 
/// Time Complexity - O(n) 
int maxSumNoThreeConsecutive(int arr[], int n) 
{
    if (n == 0) return 0;
    if (n == 1) return arr[0];
    if (n == 2) return arr[0] + arr[1];

    vector<int> dp(n);

    dp[0] = arr[0];
    dp[1] = arr[0] + arr[1];
    dp[2] = max({dp[1], arr[0] + arr[2], arr[1] + arr[2]});

    for (int i = 3; i < n; i++) {
        dp[i] = max({
            dp[i - 1],
            dp[i - 2] + arr[i],
            dp[i - 3] + arr[i - 1] + arr[i]
        });
    }

    return dp[n - 1];
}

/// Count Derangements

/// Space Complexity - O(n) 
/// Time Complexity - O(n)
long long countDerangements(int n) 
{
    vector<long long> dp(n + 1);

    dp[0] = 1;
    if (n >= 1) dp[1] = 0;

    for (int i = 2; i <= n; i++) 
    {
        dp[i] = (i - 1) * (dp[i - 1] + dp[i - 2]);
    }

    return dp[n];
}

/// Minimum Cost Of Ticket

/// Space Complexity - O(n) 
/// Time Complexity - O(3^n) 

/// Memoization
int Min_Cost_Days(int ind, vector<int>&costs, unordered_set<int>& days, vector<int>& dp)
{
    if(ind > 365)
    {
        return 0;
    }
    if(dp[ind] != -1)
    {
        return dp[ind];
    }
    if(days.find(ind) == days.end())
    {
       return Min_Cost_Days(ind + 1, costs, days, dp);
    }

    int day1 = costs[0] + Min_Cost_Days(ind + 1, costs, days, dp);
    int day7 = costs[1] + Min_Cost_Days(ind + 7, costs, days, dp);
    int day30 = costs[2] + Min_Cost_Days(ind + 30, costs, days, dp);

    return dp[ind] = min({day1 ,day7, day30});
}

int mincostTickets(vector<int>& days, vector<int>& costs)
{
    unordered_set<int> temp;
    vector<int>dp(366, -1);
    for(int i=0; i<days.size(); i++)
    {
        temp.insert(days[i]);
    }

    return Min_Cost_Days(days[0], costs, temp, dp);
}

/// DP
int mincostTickets(vector<int>& days, vector<int>& costs) 
{
    vector<bool> travel(366, false);
    for (int d : days) 
    {
        travel[d] = true;
    }

    vector<int> dp(366, 0);

    for (int d = 1; d <= 365; d++) 
    {
        if (!travel[d]) 
        {
            dp[d] = dp[d - 1];
        } 
        else 
        {
            dp[d] = min(
                dp[d - 1] + costs[0],
                min(
                    dp[max(0, d - 7)] + costs[1],
                    dp[max(0, d - 30)] + costs[2]
                )
            );
        }
    }

    return dp[365];
}

/// Profitable Schemes 

/// Space Complexity - O(N * maxPeople * minProfit) 
/// Time Complexity - O(N * maxPeople * minProfit)

/// Memoization
int countSchemes(int idx, int currentPeople, int currentProfit, int maxPeople, int minProfit, vector<int>& group, vector<int>& profit, vector<vector<vector<int>>>& dp) 
{
    // Base case
    if (idx == profit.size()) 
    {
        return currentProfit >= minProfit ? 1 : 0;
    }

    int cappedProfit = min(currentProfit, minProfit);

    // Memo check
    if (dp[idx][currentPeople][cappedProfit] != -1) 
    {
        return dp[idx][currentPeople][cappedProfit];
    }

    // Exclude current scheme
    int exclude = countSchemes(idx + 1, currentPeople, currentProfit, maxPeople, minProfit, group, profit, dp);

    // Include current scheme
    int include = 0;
    if (currentPeople + group[idx] <= maxPeople) 
    {
        include = countSchemes(idx + 1, currentPeople + group[idx], currentProfit + profit[idx], maxPeople, minProfit, group, profit, dp);
    }

    // Store result
    return dp[idx][currentPeople][cappedProfit] = (exclude + include);
}

/// DP
int profitableSchemes(int maxPeople, int minProfit, vector<int>& group, vector<int>& profit) 
{
    int numCrimes = group.size();

    // dp[i][j][k]:
    // using first i crimes
    // with j people
    // having profit at least k (capped at minProfit)
    vector<vector<vector<int>>> dp(numCrimes + 1, vector<vector<int>>(maxPeople + 1, vector<int>(minProfit + 1, 0)));
    dp[0][0][0] = 1;

    for (int i = 1; i <= numCrimes; i++) 
    {
        int membersRequired = group[i - 1];
        int profitEarned = profit[i - 1];

        for (int j = 0; j <= maxPeople; j++) 
        {
            for (int k = 0; k <= minProfit; k++) 
            {
                // Exclude current crime
                dp[i][j][k] = dp[i - 1][j][k];

                // Include current crime
                if (j >= membersRequired) 
                {
                    int profitIndex = max(0, k - profitEarned);
                    dp[i][j][k] += dp[i - 1][j - membersRequired][profitIndex];
                }
            }
        }
    }

    int totalSchemes = 0;
    for (int j = 0; j <= maxPeople; j++) 
    {
        totalSchemes = (totalSchemes + dp[numCrimes][j][minProfit]);
    }

    return totalSchemes;
}

/// Minimum Health Needed To Reach At Last Index In Matrix (Health Can Not Be <= 0)

/// Space Complexity - O(n * m) 
/// Time Complexity - O(n * m) 
int calculateMinimumHP(vector<vector<int>>& grid)
{
    int m = grid.size();
    int n = grid[0].size();

    vector<vector<int>> dp(m, vector<int>(n));

    // Base case
    dp[m - 1][n - 1] = max(1, 1 - grid[m - 1][n - 1]);

    // Last row
    for (int j = n - 2; j >= 0; j--)
        dp[m - 1][j] = max(1, dp[m - 1][j + 1] - grid[m - 1][j]);

    // Last column
    for (int i = m - 2; i >= 0; i--)
        dp[i][n - 1] = max(1, dp[i + 1][n - 1] - grid[i][n - 1]);

    // Remaining cells
    for (int i = m - 2; i >= 0; i--)
    {
        for (int j = n - 2; j >= 0; j--)
        {
            int need = min(dp[i + 1][j], dp[i][j + 1]);
            dp[i][j] = max(1, need - grid[i][j]);
        }
    }

    return dp[0][0];
}

/// Minimum Cost Climbing Stairs

/// Space Complexity - O(n) 
/// Time Complexity - O(n) 
int minCostClimbingStairs(vector<int>& cost)
{
    vector<int> dp(cost.size(), 0);
    int n = cost.size();
    dp[0] = cost[0];
    dp[1] = cost[1];

    for(int i=2; i<n; i++)
    {
        dp[i] = cost[i] + min(dp[i - 1], dp[i - 2]);
    }
    return min(dp[n - 1], dp[n - 2]);
}

/// InterLeveling String (Recursion + Memoization)

/// Space Complexity - O(2^x) 
/// Time Complexity - O(x * x) where x = max(n, m) 
int dp[1001][1001];
bool Check_Interleveling(string A, string B, string C, int len1, int len2, int len3)
{
    if(len3 == 0)
    {
        return 1;
    }
    if(dp[len1][len2] != -1)
    {
        return dp[len1][len2];
    }
    bool temp1 = 0;
    bool temp2 = 0;
    if(len1 >= 1 && (A[len1 - 1] == C[len3 - 1]))
    {
        temp1 = Check_Interleveling(A, B, C, len1 - 1, len2, len3 - 1);
        if(temp1 == true)
        {
            dp[len1][len2] = true;
            return true;
        }
    }
    if(len2 >= 1 && (B[len2 - 1] == C[len3 - 1]))
    {
        temp2 = Check_Interleveling(A, B, C, len1, len2 - 1, len3 - 1);
        if(temp2 == true)
        {
            dp[len1][len2] = true;
            return true;
        }
    }
    return false;
}

/// InterLeveling String (DP)

/// Space Complexity - O(n * m) 
/// Time Complexity - O(n * m) 
bool isInterleave(string A, string B, string C)
{
    int len1 = A.size();
    int len2 = B.size();
    int len3 = C.size();
    if(len3 != (len1 + len2))
    {
        return false;
    }
    bool dp[len1 + 1][len2 + 1];
    memset(dp, 0, sizeof(dp));

    for(int i=0; i<=len1; i++)
    {
        for(int j=0; j<=len2; j++)
        {
            if(i == 0 && j == 0)
            {
                dp[i][j] = true;
            }
            else if(i == 0)
            {
                dp[i][j] = B[j - 1] == C[i + j - 1] ? dp[i][j - 1] : false;
            }
            else if(j == 0)
            {
                dp[i][j] = A[i - 1] == C[i + j - 1] ? dp[i - 1][j] : false;
            }
            else
            {
                if(A[i - 1] == C[i + j - 1])
                {
                    dp[i][j] = dp[i - 1][j];
                }
                if(B[j - 1] == C[i + j - 1])
                {
                    dp[i][j] = dp[i][j - 1];
                }
            }
        }
    }
    return dp[len1][len2];
}

/// Find the Original Typed String II 

/// Space Complexity - O(n * k)
/// Time Complexity - O(n * k * maxFreq) 

/// Memoization
int possibleInvalidStringCount(int i, int count, vector<int>& freq, int k, vector<vector<int>>& DP) 
{
    // Base case
    if (i >= freq.size()) 
    {
        return (count < k) ? 1 : 0;
    }

    // Memoization check
    if (DP[i][count] != -1) 
    {
        return DP[i][count];
    }

    long long result = 0;

    // Try taking 1 to freq[i] characters
    for (int take = 1; take <= freq[i]; take++) 
    {
        if (count + take < k) 
        {
            result += possibleInvalidStringCount_Recursion(i + 1, count + take, freq, k, DP);
        } 
        else 
        {
            break;
        }
    }

    return DP[i][count] = (int)result;
}

/// DP
int possibleInvalidStringCount(const string& word, int k, vector<vector<int>>& DP, int n, vector<int>& freq) 
{
    // Base case: when all groups are processed
    for (int count = k - 1; count >= 0; count--) 
    {
        DP[n][count] = 1;
    }

    // Fill DP table bottom-up
    for (int i = n - 1; i >= 0; i--) 
    {
        for (int count = k - 1; count >= 0; count--) 
        {
            long long result = 0;

            for (int take = 1; take <= freq[i]; take++) 
            {
                if (count + take < k) 
                {
                    result += DP[i + 1][count + take];
                } 
                else 
                {
                    break;
                }
            }

            DP[i][count] = (int)result;
        }
    }

    return DP[0][0];
}

/// DP Optimized
int possibleInvalidStringCount(const string& word, int k, vector<vector<int>>& DP, int n, vector<int>& freq) 
{
    // Base case: all groups processed
    for (int count = k - 1; count >= 0; count--) 
    {
        DP[n][count] = 1;
    }

    // Bottom-up DP
    for (int i = n - 1; i >= 0; i--) 
    {
        // Build prefix sum array
        vector<int> prefix(k, 0);
        prefix[0] = DP[i + 1][0];

        for (int h = 1; h < k; h++) 
        {
            prefix[h] = prefix[h - 1] + DP[i + 1][h];
        }

        // Try all current lengths
        for (int count = k - 1; count >= 0; count--) 
        {

            int L = count + 1;
            int R = min(count + freq[i], k - 1);

            if (L <= R) 
            {
                DP[i][count] = prefix[R] - (L > 0 ? prefix[L - 1] : 0);
            }
        }
    }

    return DP[0][0];
}

int possibleStringCount(string word, int k) 
{
    if (k > word.length()) return 0;

    // Step 1: Build frequency array of consecutive characters
    vector<int> freq;
    int count = 1;
    for (int i = 1; i < word.length(); i++) 
    {
        if (word[i] == word[i - 1]) 
        {
            count++;
        } 
        else 
        {
            freq.push_back(count);
            count = 1;
        }
    }
    freq.push_back(count);

    // Step 2: Total possible strings (product of frequencies)
    long long totalPossibleStrings = 1;
    for (int f : freq) 
    {
        totalPossibleStrings *= f;
    }

    // Step 3: If minimum possible length already >= k
    if (freq.size() >= k) return (int)totalPossibleStrings;

    // Step 4: DP for invalid strings (length < k)
    int n = freq.size();
    vector<vector<int>> DP(n + 1, vector<int>(k + 1, -1));

    long long invalidCount = possibleInvalidStringCount_Recursion(0, 0, freq, k, DP);

    // Step 5: Valid = total - invalid
    return (int)(totalPossibleStrings - invalidCount);
}

/// Palindromic partitioning

/// Space Complexity - O(n * n) 
/// Time Complexity - O(n * n) 
void Is_Palindrome(vector<vector<bool>>& dp, int n, string str)
{
    for(int g=0; g<n; g++)
    {
        int i = 0;
        for(int j=g; j<n; j++)
        {
            if(i == j)
            {
                dp[i][j] = true;
            }
            else if(str[i] == str[j])
            {
                if((j - i) == 1)
                {
                    dp[i][j] = true;
                }
                else
                {
                    dp[i][j] = dp[i + 1][j - 1];
                }
            }
            else
            {
                dp[i][j] = false;
            }
            i++;
        }
    }
}

int palindromicPartition(string str)
{
    vector<vector<bool>> dp(str.size(), vector<bool>(str.size(), 0));
    Is_Palindrome(dp, str.size(), str);

    vector<int> res(str.size(), 0);
   
    for(int i=1; i<str.size(); i++)
    {
        if(dp[0][i] == true)
        {
            res[i] = 0;
        }
        else
        {
            int ans = INT_MAX;
            for(int j=i; j>=1; j--)
            {
                if(dp[j][i] == true)
                {
                    ans = min(ans, res[j - 1]);
                }
            }
            res[i] = ans + 1;
        }
    }
    return res[str.size() - 1];
}

/// Partition Array for Maximum Sum

/// Space Complexity - O(n) 
/// Time Complexity - O(k * 2^n) 
int Partition_Array_Maximum_Sum(vector<int>& arr, int idx, int k, vector<int>& dp)
{
    int n = arr.size();
    if(idx == n)
    {
        return 0;
    }

    if(dp[idx] != -1)
    {
        return dp[idx];
    }

    int curr_partition_len = 0;
    int mx_value = 0;
    int local_max = INT_MIN;

    int len = min(idx + k, n);
    for(int j=idx; j<len; j++)
    {
        curr_partition_len++;
        local_max = max(local_max, arr[j]);
        int cost = (curr_partition_len * local_max) + Partition_Array_Maximum_Sum(arr, j + 1, k, dp);
        mx_value = max(mx_value, cost);
    }
    dp[idx] = mx_value;
    return dp[idx];
}

/// Count Substrings That Differ by One Character 

/// Space Complexity - O(1) 
/// Time Complexity - O(n^2)

/// Two Pointer 
int countSubstrings(string s, string t) 
{
    int n = s.size(), m = t.size();
    int ans = 0;

    // Fix starting points in s
    for (int startS = 0; startS < n; startS++) 
    {
        int i = startS, j = 0;
        int left = 0, mismatch = 0;

        while (i < n && j < m) 
        {
            if (s[i] != t[j]) mismatch++;

            while (mismatch > 1) 
            {
                if (s[startS + left] != t[left]) mismatch--;
                left++;
            }

            if (mismatch == 1) 
            {
                ans += (i - (startS + left) + 1);
            }

            i++; j++;
        }
    }

    // Fix starting points in t
    for (int startT = 1; startT < m; startT++) 
    {
        int i = 0, j = startT;
        int left = 0, mismatch = 0;

        while (i < n && j < m) 
        {
            if (s[i] != t[j]) mismatch++;

            while (mismatch > 1) 
            {
                if (s[left] != t[startT + left]) mismatch--;
                left++;
            }

            if (mismatch == 1) 
            {
                ans += (i - left + 1);
            }

            i++; j++;
        }
    }

    return ans;
}

/// DP 
int countSubstrings(string s, string t) 
{
    int n = s.size(), m = t.size();
    int ans = 0;

    vector<vector<int>> same(n + 1, vector<int>(m + 1, 0));
    vector<vector<int>> diff(n + 1, vector<int>(m + 1, 0));

    for (int i = 1; i <= n; i++) 
    {
        for (int j = 1; j <= m; j++) 
        {
            if (s[i - 1] == t[j - 1]) 
            {
                same[i][j] = same[i - 1][j - 1] + 1;
                diff[i][j] = diff[i - 1][j - 1];
            } 
            else 
            {
                same[i][j] = 0;
                diff[i][j] = same[i - 1][j - 1] + 1;
            }
            ans += diff[i][j];
        }
    }

    return ans;
}

/// Soup Servings

/// Space Complexity - O(n^2) 
/// Time Complexity - O(n^2)
vector<pair<int, int>> serves = { {100, 0}, {75, 25}, {50, 50}, {25, 75} };

double soupServingsRecursion(int A, int B, vector<vector<double>>& memo) 
{
    if (A <= 0 && B <= 0) return 0.5;
    if (A <= 0) return 1.0;
    if (B <= 0) return 0.0;

    if (memo[A][B] != -1.0) return memo[A][B];

    double probability = 0.0;
    for (auto& serve : serves) 
    {
        probability += 0.25 * soupServingsRecursion(A - serve.first, B - serve.second, memo);
    }

    return memo[A][B] = probability;
}

double soupServings(int n) 
{
    if (n >= 5000) return 1.0;

    vector<vector<double>> memo(n + 1, vector<double>(n + 1, -1.0));
    return soupServingsRecursion(n, n, memo);
}

/// Maximum Score from Performing Multiplication Operations

/// Space Complexity - O(n * m) 
/// Time Complexity - O(n * m) 
int Find_Maximum_Score(int i, int k, vector<int>& arr, vector<int>& mult, vector<vector<int>>& dp)
{
    if(k == mult.size())
    {
        return 0;
    }
    int j = (arr.size() - 1) - (k - i);
    if(dp[i][k] != INT_MAX)
    {
        return dp[i][k];
    }
    if(i == j)
    {
        dp[i][k] = arr[i] * mult[k];
        return dp[i][k];
    }
    int temp1 = (mult[k] * arr[i]) + Find_Maximum_Score(i + 1, k + 1, arr, mult, dp);
    int temp2 = (mult[k] * arr[j]) + Find_Maximum_Score(i, k + 1, arr, mult, dp);
    return dp[i][k] = max(temp1, temp2);
}

/// Cherry Pickup I 

/// BackTracking

/// Space Complexity - O(1) 
/// Time Complexity - O(2^n)
int final_cherry = 0;
void Get_Cherry_Bottom_To_Top(vector<vector<int>>& grid, int i, int j, int num_cherry)
{
    if(i < 0 || j < 0 || i >= grid.size() || j >= grid[0].size() || grid[i][j] == -1)
    {
        return;
    }

    int val = grid[i][j];
    grid[i][j] = 0;

    if(i == 0 && j == 0)
    {
        final_cherry = max(final_cherry, num_cherry + val);
    }

    Get_Cherry_Bottom_To_Top(grid, i - 1, j, num_cherry + val);
    Get_Cherry_Bottom_To_Top(grid, i, j - 1, num_cherry + val);

    grid[i][j] = val;
}

void Get_Cherry_Top_To_Bottom(vector<vector<int>>& grid, int i, int j, int num_cherry)
{
    if(i < 0 || j < 0 || i >= grid.size() || j >= grid[0].size() || grid[i][j] == -1)
    {
        return;
    }

    int val = grid[i][j];
    grid[i][j] = 0;

    if(i == grid.size() - 1 && j == grid[0].size() - 1)
    {
        Get_Cherry_Bottom_To_Top(grid, i, j, num_cherry + val);
    }

    Get_Cherry_Top_To_Bottom(grid, i + 1, j, num_cherry + val);
    Get_Cherry_Top_To_Bottom(grid, i, j + 1, num_cherry + val);

    grid[i][j] = val;
}

/// Optimized Backtracking

/// Space Complexity - O(n^3) 
/// Time Complexity - O(n^3)
int Get_Maximum_Cherry(vector<vector<int>>& grid, int i1, int j1, int i2, vector<vector<vector<int>>>& dp, int n)
{
    int j2 = i1 + j1 - i2;
    if(i1 >= n || i2 >= n || j1 >= n || j2 >= n || grid[i1][j1] == -1 || grid[i2][j2] == -1)
    {
        return INT_MIN;
    }

    if(i1 == n - 1 && j1 == n - 1 && i2 == n - 1 && j2 == n - 1)
    {
        return dp[i1][j1][i2] = grid[i1][j1];
    }

    if(dp[i1][j1][i2] != -1)
    {
        return dp[i1][j1][i2];
    }

    int temp_val = grid[i1][j1];
    if(i1 != i2 && j1 != j2)
    {
        temp_val += grid[i2][j2];
    }

    int path1 = Get_Maximum_Cherry(grid, i1 + 1, j1, i2 + 1, dp, n);
    int path2 = Get_Maximum_Cherry(grid, i1, j1 + 1, i2, dp, n);
    int path3 = Get_Maximum_Cherry(grid, i1 + 1, j1, i2, dp, n);
    int path4 = Get_Maximum_Cherry(grid, i1, j1 + 1, i2 + 1, dp, n);

    dp[i1][j1][i2] = temp_val + max({path1, path2, path3, path4});
    return dp[i1][j1][i2];
}

/// Cherry Pickup 2

/// Space Complexity - O(n^3) 
/// Time Complexity - O(9^n)
int Get_Maximum_Cherry(vector<vector<int>>& grid, int i, int j1, int j2, vector<vector<vector<int>>>& dp)
{
    if(j1 < 0 || j2 < 0 || j1 >= grid[0].size() || j2 >= grid[0].size())
    {
        return INT_MIN;
    }

    int val = 0;
    if(j1 == j2)
    {
        val = grid[i][j1];
    }
    else
    {
        val = grid[i][j1] + grid[i][j2];
    }

    if(i == grid.size() - 1)
    {
        dp[i][j1][j2] = val;
        return dp[i][j1][j2];
    }

    if(dp[i][j1][j2] != -1)
    {
        return dp[i][j1][j2];
    }

    int max_val = INT_MIN;
    for(int k1=-1; k1<=1; k1++)
    {
        for(int k2=-1; k2<=1; k2++)
        {
            max_val = max(max_val, Get_Maximum_Cherry(grid, i + 1, j1 + k1, j2 + k2, dp));
        }
    }

    return dp[i][j1][j2] = val + max_val;
}

/// The Earliest and Latest Rounds Where Players Complete

/// Space Complexity - O(2^n)
/// Time Complexity - O(n) 
int earliest = INT_MAX;
int latest = INT_MIN;

int player1, player2;

void earliestAndLatestHelper(int mask, int round, int i, int j, int n) 
{
    // If all matches in this round are processed → next round
    if (i >= j) {
        earliestAndLatestHelper(mask, round + 1, 0, n - 1);
        return;
    }

    // Skip eliminated player at i
    if ((mask & (1 << i)) == 0) 
    {
        earliestAndLatestHelper(mask, round, i + 1, j);
        return;
    }

    // Skip eliminated player at j
    if ((mask & (1 << j)) == 0) 
    {
        earliestAndLatestHelper(mask, round, i, j - 1);
        return;
    }

    // If the two players meet
    if ((i == player1 && j == player2) || (i == player2 && j == player1)) 
    {
        earliest = min(earliest, round);
        latest   = max(latest, round);
        return;
    }

    // Try eliminating i (if not special players)
    if (i != player1 && i != player2) 
    {
        dfs(mask ^ (1 << i), round, i + 1, j - 1);
    }

    // Try eliminating j (if not special players)
    if (j != player1 && j != player2) 
    {
        dfs(mask ^ (1 << j), round, i + 1, j - 1);
    }
}

vector<int> earliestAndLatest(int n, int firstPlayer, int secondPlayer) 
{
    player1 = firstPlayer - 1;
    player2 = secondPlayer - 1;

    int initialMask = (1 << n) - 1; // all players alive
    earliestAndLatestHelper(initialMask, 1, 0, n - 1);

    return {earliest, latest};
}

/// Maximum Points in an Archery Competition

/// Space Complexity - O(n) 
/// Time Complexity - O(2^n) 
vector<int> ans;
int max_score = 0;

void Find_Bob_Score(int idx, int arrow, int score, vector<int>& alice, vector<int>& temp)
{
    if(idx == 12)
    {
        if(max_score < score)
        {
            max_score = score;
            ans = temp;
            for(int i=0; i<12; i++)
            {
                if(ans[i] != 0)
                {
                    ans[i] += arrow;
                    break;
                }
            }
        }
        return;
    }
    int need = alice[idx] + 1;
    if(arrow >= need)
    {
        temp[idx] = need;
        Find_Bob_Score(idx + 1, arrow - need, score + idx, alice, temp);
        temp[idx] = 0;
    }
    Find_Bob_Score(idx + 1, arrow, score, alice, temp);
}

vector<int> maximumBobPoints(int num, vector<int>& alice)
{
    vector<int> temp(12, 0);
    Find_Bob_Score(0, num, 0, alice, temp);
    return ans;
}

/// Stone Game II

/// Space Complexity - O(n * n) 
/// Time Complexity - O(n * n * n) 
int dp[101][201];
int Stone_Game_Helper(vector<int>& arr, int M, int i)
{
    if(i >= arr.size())
    {
        return 0;
    }

    if(dp[i][M] != -1)
    {
        return dp[i][M];
    }

    int ans = INT_MIN;
    int total_stones = 0;
    for(int j=0; j<2*M; j++)
    {
        if(i + j < arr.size())
        {
            total_stones += arr[i + j];
            int opp_value = Stone_Game_Helper(arr, max(M, j + 1), i + j + 1);
            ans = max(ans, total_stones - opp_value);
        }
    }
    dp[i][M] = ans;
    return ans;
}

int stoneGameII(vector<int>& arr)
{
    int n = arr.size();
    memset(dp, -1, sizeof(dp));
    int M = 1;
    int diff_stones = Stone_Game_Helper(arr, M, 0);

    int total = 0;
    for(int i=0; i<n; i++)
    {
        total += arr[i];
    }

    int alice_value = (diff_stones + total) / 2;
    return alice_value;
}

/// Stone Game III

/// Space Complexity - O(n) 
/// Time Complexity - O(n) 
string stoneGameIII(vector<int>& stones)
{
    int n = stones.size();
    vector<int> dp(n + 1, 0);

    for(int i=n-1; i>=0; i--)
    {
        int ans = INT_MIN;
        ans = max(ans, stones[i] - dp[i + 1]);
        if(i + 1 < stones.size())
        {
            ans = max(ans, stones[i] + stones[i + 1] - dp[i + 2]);
        }
        if(i + 2 < stones.size())
        {
            ans = max(ans, stones[i] + stones[i + 1] + stones[i + 2] - dp[i + 3]);
        }
        dp[i] = ans;
    }

    if(dp[0] > 0)
    {
        return "Alice";
    }
    if(dp[0] == 0)
    {
        return "Tie";
    }
    return "Bob";
}

/// Stone Game IV

/// Space Complexity - O(n) 
/// Time Complexity - O(n * n) 
bool Stone_Game_helper(int n, vector<int>& dp)
{
    if(n <= 0)
    {
        return false;
    }

    if(dp[n] != -1)
    {
        return dp[n];
    }

    bool ans = false;
    for(int i=1; i*i<=n; i++)
    {

        int rem = n - (i * i);
        if(Stone_Game_helper(rem, dp) == false)
        {
            ans = true;
            break;
        }
    }
    return dp[n] = ans;
}

/// Stone Game V

/// Space Complexity - O(n^2) 
/// Time Complexity - O(n^2) 
int solve(int left, int right, vector<vector<int>>& dp, vector<int>& prefixSum) 
{
    // Base case: only one pile
    if (left == right) return 0;

    // Memoized result
    if (dp[left][right] != -1)
        return dp[left][right];

    int maxScore = 0;

    // Try all possible split points
    for (int i = left; i < right; i++) 
    {
        int leftSum  = prefixSum[i + 1] - prefixSum[left];
        int rightSum = prefixSum[right + 1] - prefixSum[i + 1];

        if (leftSum < rightSum) 
        {
            maxScore = max(maxScore, leftSum + solve(left, i, dp, prefixSum));
        }
        else if (leftSum > rightSum) 
        {
            maxScore = max(maxScore, rightSum + solve(i + 1, right, dp, prefixSum));
        }
        else 
        {
            maxScore = max(maxScore, leftSum + max(solve(left, i, dp, prefixSum), solve(i + 1, right, dp, prefixSum)));
        }
    }

    return dp[left][right] = maxScore;
}

int stoneGameV(vector<int>& stoneValue) 
{
    int n = stoneValue.size();

    vector<vector<int>> dp(n, vector<int>(n, -1));
    vector<int> prefixSum(n + 1, 0);

    // Build prefix sum
    for (int i = 0; i < n; i++) 
    {
        prefixSum[i + 1] = prefixSum[i] + stoneValue[i];
    }

    return solve(0, n - 1, dp, prefixSum);
}

/// Stone Game VI

/// Space Complexity - O(n) 
/// Time Complexity - O(nlogn) 
int stoneGameVI(vector<int>& aliceValues, vector<int>& bobValues)
{
    priority_queue<pair<int,int>> pq;

    for(int i=0; i<aliceValues.size(); i++)
    {
        pq.push({aliceValues[i] + bobValues[i], i});
    }

    int flag = 0;
    int alice = 0;
    int bob = 0;
    while(pq.size() != 0)
    {
        pair<int,int> obj = pq.top();
        pq.pop();
        if(flag == 0)
        {
            alice = alice + (obj.first - bobValues[obj.second]);
            flag = 1;
        }
        else if(flag == 1)
        {
            bob = bob + (obj.first - aliceValues[obj.second]);
            flag = 0;
        }
    }

    if(alice > bob)
    {
        return 1;
    }
    else if(alice < bob)
    {
        return -1;
    }
    return 0;
}

/// Stone Game VII

/// Space Complexity - O(n * n) 
/// Time Complexity - O(n * n) 
int stoneGameVII(vector<int>& stones)
{
    int n = stones.size();

    // Prefix sum
    vector<int> prefix(n + 1, 0);
    for (int i = 0; i < n; i++)
        prefix[i + 1] = prefix[i] + stones[i];

    // dp[i][j] = max score difference for stones[i..j]
    vector<vector<int>> dp(n, vector<int>(n, 0));

    // gap = j - i
    for (int gap = 1; gap < n; gap++)
    {
        for (int i = 0, j = gap; j < n; i++, j++)
        {
            // Remove left stone
            int removeLeft =
                (prefix[j + 1] - prefix[i + 1]) - dp[i + 1][j];

            // Remove right stone
            int removeRight =
                (prefix[j] - prefix[i]) - dp[i][j - 1];

            dp[i][j] = max(removeLeft, removeRight);
        }
    }

    return dp[0][n - 1];
}

/// Tallest Billboard 

/// Space Complexity - O(n * SumOfRodsLen)
/// Time Complexity - O(n * SumOfRodsLen)
int tallestBillboard_DP(vector<int>& rods, int index, int diff, unordered_map<string, int>& memo) 
{
    // Base case
    if (index == rods.size()) 
    {
        return (diff == 0) ? 0 : INT_MIN;
    }

    // Memo key
    string key = to_string(index) + "," + to_string(diff);
    if (memo.count(key)) 
    {
        return memo[key];
    }

    // Option 1: Skip current rod
    int skip = tallestBillboard_DP(rods, index + 1, diff, memo);

    // Option 2: Add to LEFT (increase diff)
    int addToLeft = tallestBillboard_DP(rods, index + 1, diff + rods[index], memo);

    // Option 3: Add to RIGHT (decrease diff)
    int addToRight = tallestBillboard_DP(rods, index + 1, diff - rods[index], memo);

    if (addToRight != INT_MIN) {
        addToRight += rods[index];
    }

    if (addToLeft != INT_MIN) {
        addToLeft += rods[index];
    }

    // Take maximum
    int result = max({skip, addToLeft, addToRight});
    memo[key] = result;

    return result;
}

/// Best Team With No Conflicts

/// Space Complexity - O(n) 
/// Time Complexity - O(n^2 + nlogn) 
int bestTeamScore(vector<int>& scores, vector<int>& ages)
{
    int n = ages.size();
    vector<int> dp(n);
    vector<pair<int,int>> players;
    for(int i=0; i<n; i++)
    {
        players.push_back({ages[i], scores[i]});
    }

    sort(players.begin(),players.end());
    int max_score = 0;

    for(int i=0; i<n; i++)
    {
        dp[i] = players[i].second;
        for(int j=0; j<i; j++)
        {
            if(players[j].second <= players[i].second)
            {
                dp[i] = max(dp[i], dp[j] + players[i].second);
            }
        }
        max_score = max(max_score, dp[i]);
    }
    return max_score;
}

/// Closest Dessert Cost

/// Space Complexity - O(1) 
/// Time Complexity - O(n * 3^m) 
int final_cost = INT_MAX;

void Closest_Dessert_Cost_Helper(vector<int>& toppingCosts, int pos, int cost, int target)
{
    if(abs(cost - target) < abs(final_cost - target))
    {
        final_cost = cost;
    }
    else if(abs(cost - target) == abs(final_cost - target))
    {
        final_cost = (final_cost > cost ? cost : final_cost);
    }
    if(pos >= toppingCosts.size() || cost >= target)
    {
        return;
    }

    Closest_Dessert_Cost_Helper(toppingCosts, pos + 1, cost, target);
    Closest_Dessert_Cost_Helper(toppingCosts, pos + 1, cost + toppingCosts[pos], target);
    Closest_Dessert_Cost_Helper(toppingCosts, pos + 1, cost + 2 * toppingCosts[pos], target);
}

int closestCost(vector<int>& baseCosts, vector<int>& toppingCosts, int target)
{
    for(int i=0; i<baseCosts.size(); i++)
    {
        Closest_Dessert_Cost_Helper(toppingCosts, 0, baseCosts[i], target);
    }
    return final_cost;
}

/// Count Number of Texts

/// Space Complexity - O(n) 
/// Time Complexity - O(n * 4) 
int countTexts(string str)
{
    vector<long> dp(str.size(), 0);
    dp[0] = 1;
    for (int i=1; i<str.size(); i++)
    {
        char ch = str[i];
        int max_num = (ch == '7' || ch == '9') ? 4 : 3;

        for (int j=0; j<max_num; j++)
        {
            if(i - j < 0 || str[i - j] != ch)
            {
                break;
            }
            dp[i] += (i - j - 1 < 0) ? 1 : dp[i - j - 1];
        }
    }
    return dp.back();
}

/// Count Sorted Vowel Strings

/// Space Complexity - O(1) 
/// Time Complexity - O(n) 
int countVowelStrings(int n) 
{
    vector<int> dp(5, 1); // a,e,i,o,u

    for (int i = 2; i <= n; i++) 
    {
        for (int j = 1; j < 5; j++) 
        {
            dp[j] += dp[j - 1];
        }
    }

    int sum = 0;
    for (int x : dp) sum += x;
    return sum;
}

/// Student Attendance Record II

/// Space Complexity - O(n * 2 * 3) 
/// Time Complexity - O(n * 2 * 3)
int Get_Records(int i, int n, int ab, int lt, vector<vector<vector<int>>>& dp)
{
    if(ab >= 2 || lt >= 3)
    {
        return 0;
    }
    if(dp[i][ab][lt] != -1)
    {
        return dp[i][ab][lt];
    }
    if(i == n)
    {
        return 1;
    }

    int count = 0;
    count += Get_Records(i + 1, n, ab, 0, dp);
    count += Get_Records(i + 1, n, ab + 1, 0, dp);
    count += Get_Records(i + 1, n, ab, lt + 1, dp);
    return dp[i][ab][lt] = count;
}

/// Make Array Strictly Increasing

/// Space Complexity - O(n * m) 
/// Time Complexity - O(n * mlogm)
int Get_Minimum_Steps(int idx, vector<int>& arr1, vector<int>& arr2, int prev, map<pair<int,int>, int>& mp)
{
    if(idx == arr1.size())
    {
        return 0;
    }

    int result1 = 1e9 + 1;
    int result2 = 1e9 + 1;

    if(mp.find({idx, prev}) != mp.end())
    {
        return mp[{idx, prev}];
    }

    if(arr1[idx] > prev)
    {
        result1 = Get_Minimum_Steps(idx + 1, arr1, arr2, arr1[idx], mp);
    }

    int i = upper_bound(arr2.begin(), arr2.end(), prev) - arr2.begin();
    if(i != arr2.size())
    {
        result2 = 1 + Get_Minimum_Steps(idx + 1, arr1, arr2, arr2[i], mp);
    }
    return mp[{idx, prev}] = min(result1, result2);
}

int makeArrayIncreasing(vector<int>& arr1, vector<int>& arr2)
{
    sort(arr2.begin(), arr2.end());
    map<pair<int,int>, int> mp;

    int result = Get_Minimum_Steps(0, arr1, arr2, INT_MIN, mp);
    return result == 1e9 + 1 ? -1 : result;
}

/// Maximum Non-Overlapping Bridges

/// Space Complexity - O(n) 
/// Time Complexity - O(n^2) 
int Maximum_Non_Overlapping_Bridges(vector<pair<int,int>> arr)
{
    int n = arr.size();
    int count = 0;
    sort(arr.begin(), arr.end());
    vector<int> dp(n, 1);
    for(int i=1; i<n; i++)
    {
        for(int j=0; j<i; j++)
        {
            if(arr[j].second <= arr[i].second)
            {
                dp[i] = max(dp[i], dp[j] + 1);
            }
        }
        count = max(count, dp[i]);
    }
    return count;
}

/// Minimum Total Distance Traveled

/// Space Complexity - O(F + R * F) 
/// Time Complexity - O(RlogR + FlogF + R * F)
long long minimumTotalDistance(int R_idx, int F_idx, vector<int>& robot, vector<int>& fact, vector<vector<long long>>& dp) 
{
    if(R_idx == robot.size())
    {
        return 0;
    }
    if(F_idx == fact.size())
    {
        return LONG_MAX / 10;
    }
    if(dp[R_idx][F_idx] != -1)
    {
        return dp[R_idx][F_idx];
    }
    
    long long notPick = minimumTotalDistance(R_idx, F_idx + 1, robot, fact, dp);
    long long pick = abs(robot[R_idx] - fact[F_idx]) + minimumTotalDistance(R_idx + 1, F_idx + 1, robot, fact, dp);
    return dp[R_idx][F_idx] = min(notPick, pick);
}

long long minimumTotalDistance(vector<int>& robot, vector<vector<int>>& factory) 
{
    sort(robot.begin(), robot.end());
    sort(factory.begin(), factory.end());
    vector<int> fact;
    for(int i=0; i<factory.size(); i++)
    {
        for(int j=0; j<factory[i][1]; j++)
        {
            fact.push_back(factory[i][0]);
        }
    }
    //vector<long long> dp(robot.size() + 1, -1);
    vector<vector<long long>> dp(robot.size() + 1, vector<long long>(fact.size() + 1, -1));
    return minimumTotalDistance(0, 0, robot, fact, dp);
}

/// Russian Doll Envelopes

/// Space Complexity - O(n) 
/// Time Complexity - O(nlogn) 
bool Compare_Height_Width(vector<int>& obj1, vector<int>& obj2)
{
    if(obj1[0] == obj2[0])
    {
        return (obj1[1] > obj2[1]);
    }
    return (obj1[0] < obj2[0]);
}

int maxEnvelopes(vector<vector<int>>& arr)
{
    int n = arr.size();
    sort(arr.begin(), arr.end(), Compare_Height_Width);
    vector<int> dp;
    dp.push_back(arr[0][1]);
    for(int i=1; i<n; i++)
    {
        if(arr[i][1] > dp.back())
        {
            dp.push_back(arr[i][1]);
        }
        else
        {
            int idx = lower_bound(dp.begin(), dp.end(), arr[i][1]) - dp.begin();
            dp[idx] = arr[i][1];
        }
    }
    return dp.size();
}

/// Minimum Sideway Jumps

/// Space Complexity - O(n * 4) 
/// Time Complexity - O(3^n) 
int Min_Sideway_Jumps_Helper(vector<int>& obstacles, vector<vector<int>>& dp, int idx, int lane, int n)
{
    if(idx == n)
    {
        return 0;
    }
    if(dp[idx][lane] != -1)
    {
        return dp[idx][lane];
    }

    if(obstacles[idx + 1] != lane)
    {
        return dp[idx][lane] = Min_Sideway_Jumps_Helper(obstacles, dp, idx + 1, lane, n);
    }

    int ans = INT_MAX;
    for(int l=1; l<=3; l++)
    {
        if(obstacles[idx] != l && l != lane)
        {
            ans = min(ans, 1 + Min_Sideway_Jumps_Helper(obstacles, dp, idx, l, n));
        }
    }
    return dp[idx][lane] = ans;
}

int minSideJumps(vector<int>& obstacles)
{
    int n = obstacles.size();
    vector<vector<int>> dp(n, vector<int>(4, -1));
    return Min_Sideway_Jumps_Helper(obstacles, dp, 0, 2, n - 1);
}

/// Expression Add Operators

/// Space Complexity - O(1) 
/// Time Complexity - O(3^n * n)
void Add_Operator_Helper(int i, string s, long sum, long prev, string num, int target, vector<string>& ans)
{
	if(i == num.size())
    {
		if(sum == target)
        {
			ans.push_back(s);
            return;
		}
	}

    for(int j=i; j<num.size(); j++)
    {
		if(j > i && num[i] == '0')
        {
            break;
        }

		long number = stol(num.substr(i, j - i + 1));
		if(i == 0)
        {
            Add_Operator_Helper(j + 1, s + num.substr(i, j - i + 1), number, number, num, target, ans);
        }
		else
        {
            Add_Operator_Helper(j + 1, s + "+" + num.substr(i, j - i + 1), sum + number, number, num, target, ans);
            Add_Operator_Helper(j + 1, s + "-" + num.substr(i, j - i + 1), sum - number, -number, num, target, ans);
            Add_Operator_Helper(j + 1, s + "*" + num.substr(i, j - i + 1), sum - prev + prev * number, prev * number, num, target, ans);
		}
	}
}

/// Box Stacking

/// Space Complexity - O(3 * n) 
/// Time Complexity - O(n * n) 
class Node
{
    public:
    int len;
    int wid;
    int high;

    Node(int len, int wid, int high)
    {
        this->len = len;
        this->wid = wid;
        this->high = high;
    }
};

bool Compare_Area(const Node obj1, const Node obj2)
{
    return (obj1.len * obj1.wid > obj2.len * obj2.wid);
}

int maxHeight(int height[], int width[], int length[], int n)
{
    vector<Node> arr;
    int H, W, L;
    for(int i=0; i<n; i++)
    {
        H = height[i];
        W = max(width[i], length[i]);
        L = min(width[i], length[i]);
        arr.push_back(Node(L, W, H));

        H = length[i];
        W = max(width[i], height[i]);
        L = min(width[i], height[i]);
        arr.push_back(Node(L, W, H));

        H = width[i];
        W = max(length[i], height[i]);
        L = min(length[i], height[i]);
        arr.push_back(Node(L, W, H));
    }
    sort(arr.begin(), arr.end(), Compare_Area);

    int size = arr.size();

    int* LIS = new int[arr.size()];
    for(int i=0; i<size; i++)
    {
        LIS[i] = arr[i].high;
    }

    for(int i=0; i<size; i++)
    {
        for(int j=0; j<i; j++)
        {
            if(arr[i].len < arr[j].len && arr[i].wid < arr[j].wid && LIS[i] < LIS[j] + arr[i].high)
            {
                LIS[i] = LIS[j] + arr[i].high;
            }
        }
    }
    return *max_element(LIS, LIS + size);
}

/// Maximum Height by Stacking Cuboids

/// Space Complexity - O(n) 
/// Time Complexity - O(n * n) 
int maxHeight(vector<vector<int>>& cuboids)
{
    for(auto box : cuboids)
    {
        sort(box.begin(), box.end());
    }
    sort(cuboids.begin(), cuboids.end());
    vector<int> dp(cuboids.size(), 0);

    for(int i=0; i<cuboids.size(); i++)
    {
        dp[i] = cuboids[i][2];
        for(int j=0; j<i; j++)
        {
            if((cuboids[i][0] >= cuboids[j][0]) && (cuboids[i][1] >= cuboids[j][1]) && (cuboids[i][2] >= cuboids[j][2]))
            {
                dp[i] = max(dp[i], dp[j] + cuboids[i][2]);
            }
        }
    }
    return *max_element(dp.begin(), dp.end());
}

/// Filling Bookcase Shelves

/// Space Complexity - O(n) 
/// Time Complexity - O(n^2) 
int Filling_Bookcase_Shelves(vector<vector<int>>& books, int width, int idx, vector<int>& dp)
{
    if(idx >= books.size())
    {
        return 0;
    }

    if(dp[idx] != -1)
    {
        return dp[idx];
    }

    int cal_width = 0;
    int max_height = 0;
    int res = INT_MAX;
    int i = idx;
    while(i < books.size() && cal_width + books[i][0] <= width)
    {
        cal_width += books[i][0];
        max_height = max(max_height, books[i][1]);

        res = min(res, max_height + Filling_Bookcase_Shelves(books, width, i + 1, dp));
        i++;
    }
    dp[idx] = res;
    return res;
}

/// Cut Rope To Maximize The Product

/// Space Complexity - O(n) 
/// Time Complexity - O(n^2) 
int cutRope(int n) 
{
    vector<int> dp(n + 1, 0);

    for (int i = 2; i <= n; i++) 
    {
        for (int j = 1; j < i; j++) 
        {
            dp[i] = max(dp[i], max(j * (i - j), j * dp[i - j]));
        }
    }
    return dp[n];
}

/// Rod Cutting To Maximize The Sum

/// Space Complexity - O(n) 
/// Time Complexity - O(n^2) 
int cutRod(vector<int>& price)
{
    int n = price.size();
    vector<int> dp(n + 1, 0);

    // dp[i] = maximum value for rod of length i
    for (int i = 1; i <= n; i++)
    {
        for (int j = 1; j <= i; j++)
        {
            dp[i] = max(dp[i], price[j - 1] + dp[i - j]);
        }
    }

    return dp[n];
}

/// Count Number of Balanced Permutations

/// Space Complexity - O(10 * n^2 * Sum)
/// Time Complexity - O(10 * n * Sum)

static const int MOD = 1e9 + 7;

long long modPow(long long a, long long b) 
{
    long long res = 1;
    while (b) 
    {
        if (b & 1) res = (res * a) % MOD;
        a = (a * a) % MOD;
        b >>= 1;
    }
    return res;
}

long long modInv(long long x) 
{
    return modPow(x, MOD - 2);
}

long long dfs(int d, int used, int sum, int evenSlots, int targetSum, vector<int>& freq, vector<long long>& invFact, vector<vector<vector<long long>>>& memo) 
{
    // Base case: all digits processed
    if (d == 10) 
    {
        return (used == evenSlots && sum == targetSum) ? 1 : 0;
    }

    // Memo check
    if (memo[d][used][sum] != -1)
    {
        return memo[d][used][sum];
    }
        
    long long ans = 0;

    // Option: take `take` copies of digit d
    for (int take = 0; take <= freq[d]; take++) 
    {
        if (used + take > evenSlots) break;
        if (sum + take * d > targetSum) break;

        long long ways = dfs(d + 1, used + take, sum + take * d, evenSlots, targetSum, freq, invFact, memo);

        // divide by take! to handle duplicates
        ways = (ways * invFact[take]) % MOD;

        ans = (ans + ways) % MOD;
    }

    return memo[d][used][sum] = ans;
}

int countBalancedPermutations(string num) 
{
    int n = num.size();

    vector<int> freq(10, 0);
    int totalSum = 0;

    for (char c : num) 
    {
        int d = c - '0';
        freq[d]++;
        totalSum += d;
    }

    // If total sum is odd → impossible
    if (totalSum % 2 != 0) return 0;

    int evenSlots = (n + 1) / 2;
    int oddSlots  = n / 2;
    int targetSum = totalSum / 2;

    // factorials
    vector<long long> fact(n + 1, 1), invFact(n + 1, 1);
    for (int i = 1; i <= n; i++) 
    {
        fact[i] = (fact[i - 1] * i) % MOD;
        invFact[i] = modInv(fact[i]);
    }

    long long result = dfs(1, 0, 0, evenSlots, targetSum, freq, invFact, memo);

    // multiply permutations of even and odd positions
    result = (result * fact[evenSlots]) % MOD;
    result = (result * fact[oddSlots]) % MOD;

    // divide by duplicates factorials
    for (int d = 0; d <= 9; d++) 
    {
        result = (result * invFact[freq[d]]) % MOD;
    }

    return (int)result;
}

/// Allocate Mailboxes

/// Space Complexity - O(n * k)
/// Time Complexity - O(n * n * k)
vector<vector<int>> dp;

int allocateMailBoxesHelper(int idx, int k, vector<int>& houses)
{
    int n = houses.size();

    if (idx >= n) return 1e9;

    if (dp[idx][k] != -1)
        return dp[idx][k];

    // Base case: only one mailbox left
    if (k == 1) {
        int mid = (idx + n - 1) / 2;
        int midPoint = houses[mid];

        int result = 0;
        for (int i = idx; i < n; i++) {
            result += abs(houses[i] - midPoint);
        }
        return dp[idx][k] = result;
    }

    int result = 1e9;

    for (int i = idx; i < n; i++) {
        int mid = (idx + i) / 2;
        int midPoint = houses[mid];

        int currResult = 0;
        for (int j = idx; j <= i; j++) {
            currResult += abs(houses[j] - midPoint);
        }

        result = min(
            result,
            currResult + allocateMailBoxesHelper(i + 1, k - 1, houses)
        );
    }

    return dp[idx][k] = result;
}

int minDistance(vector<int>& houses, int k) {
    sort(houses.begin(), houses.end());
    int n = houses.size();
    dp.assign(n, vector<int>(k + 1, -1));
    return allocateMailBoxesHelper(0, k, houses);
}

/// Parallel Courses II

/// Space Complexity - O(2^n)
/// Time Complexity - O(2^n × (n + 2^n))
int minNumberOfSemesters(int n, vector<vector<int>>& relations, int k)
{
    vector<int> prereq(n, 0);

    // Build prerequisite bitmask
    for (auto& r : relations) 
    {
        int u = r[0] - 1;
        int v = r[1] - 1;
        prereq[v] |= (1 << u);
    }

    int FULL = (1 << n) - 1;
    vector<int> dp(1 << n, INT_MAX);
    dp[0] = 0;

    for (int mask = 0; mask <= FULL; mask++) 
    {
        if (dp[mask] == INT_MAX) continue;

        // Find available courses
        int available = 0;
        for (int i = 0; i < n; i++) 
        {
            if ((mask & (1 << i)) == 0 && (prereq[i] & mask) == prereq[i]) 
            {
                available |= (1 << i);
            }
        }

        // Enumerate subsets of available
        for (int sub = available; sub != 0; sub = (sub - 1) & available) 
        {
            if (__builtin_popcount(sub) <= k) 
            {
                dp[mask | sub] = min(dp[mask | sub], dp[mask] + 1);
            }
        }
    }

    return dp[FULL];
}

/// Special Binary String

/// Space Complexity - O(n^2)
/// Time Complexity - O(n^2)
string makeLargestSpecial(string s) 
{
    int count = 0, i = 0;
    vector<string> res;
    
    for (int j = 0; j < s.length(); j++)
        {
        // Track balance: +1 for '1', -1 for '0'
        count += (s[j] == '1') ? 1 : -1;
        
        // Found a balanced chunk when count returns to 0
        if (count == 0)
        {
            // Recursively maximize inner part, wrap with 1...0
            res.push_back('1' + makeLargestSpecial(s.substr(i + 1, j - i - 1)) + '0');
            i = j + 1; // Move to next potential chunk
        }
    }
    
    // Sort chunks in descending order for largest arrangement
    sort(res.begin(), res.end(), greater<string>());
    
    string result;
    for (const string& str : res) 
    {
        result += str;
    }
    return result;
}

