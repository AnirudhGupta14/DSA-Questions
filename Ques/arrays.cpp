#include<bits/stdc++.h>
using namespace std;

/// Reverse Number with overflow condition 

/// Space Complexity - O(1) 
/// Time Complexity - O(NoOfDigits)
int Reverse_Signed_Number(int N)
{
    int sign = 1;
    int rev = 0;
    int rem = 0;
    if(N < 0)
    {
        sign = -1;
    }
    N = N * sign;
    while(N > 0)
    {
        rem = N % 10;
        if(rev > INT_MAX / 10 || rev == INT_MAX / 10 && rem > 7)
        {
            return 0;
        }
        rev = (rev * 10) + rem;
        N = N / 10;
    }
    return (rev * sign);
}

/// Product of Array Except Self

/// Space Complexity - O(n)
/// Time complexity - O(n)
vector<int> productExceptSelf(vector<int>& nums) 
{
    int n = nums.size();

    vector<int> ans(n);
    vector<int> left_Product(n);
    vector<int> right_Product(n);

    left_Product[0] = 1;
    for(int i=1; i<n; i++)
    {
        left_Product[i] = left_Product[i-1] * nums[i-1];
    }

    right_Product[n-1] = 1;
    for(int i=n-2; i>=0; i--)
    {
        right_Product[i] = right_Product[i+1] * nums[i+1];
    }

    for(int i=0; i<n; i++)
    {
        ans[i] = left_Product[i] * right_Product[i];
    }
    return ans;
}

/// Minimum Time Difference

/// Space Complexity - O(n)
/// Time complexity - O(nlogn)
int findMinDifference(vector<string>& timePoints) 
{
    vector<int> minutes; 
    for(int i=0; i<timePoints.size(); i++)
    {
        minutes.push_back(stoi(timePoints[i].substr(0, 2)) * 60 + stoi(timePoints[i].substr(3)));
    }
    sort(minutes.begin(), minutes.end());

    int minDiff = INT_MAX;
    for(int i=0; i<minutes.size() - 1; i++)
    {
        minDiff = min(minDiff, minutes[i + 1] - minutes[i]);
    }
    minDiff = min(minDiff, 24 * 60 - minutes.back() + minutes.front());
    return minDiff;
}

/// Minimum number of swaps required to sort an array

/// Space Complexity - O(n)
/// Time complexity - O(n + nlogn)
int Get_Minimum_Moves(vector<int>& arr)
{
    vector<pair<int,int>> vec;
    for(int i=0; i<arr.size(); i++)
    {
        vec.push_back({arr[i], i});
    }
    sort(vec.begin(), vec.end());

    vector<bool> visit(arr.size(), false);

    int res = 0;
    for(int i=0; i<arr.size(); i++)
    {
        if(i == vec[i].second || visit[i] == true)
        {
            continue;
        }
        else
        {
            int count = 1;
            int pos = i;
            while(visit[pos] == false)
            {
                visit[pos] = true;
                pos = vec[pos].second;
                count++;
            }
            res += (count - 1);
        }
    }
    return res;
}

/// Maximum Units on a Truck

/// Space Complexity - O(1)
/// Time complexity - O(nlogn + n)
bool Sort_By_Unit_Size(vector<int>& obj1, vector<int>& obj2)
{
    return (obj1[1] > obj2[1]);
}

int maximumUnits(vector<vector<int>>& boxTypes, int truckSize)
{
    sort(boxTypes.begin(), boxTypes.end(), Sort_By_Unit_Size);
    int total = 0;
    for(auto x: boxTypes)
    {
        if(x[0] >= truckSize)
        {
            total += truckSize * x[1];
            break;
        }
        else
        {
            total += x[0] * x[1];
            truckSize -= x[0];
        }
    }
    return total;
}

/// Minimum Initial Energy to Finish Tasks

/// Space Complexity - O(1)
/// Time Complexity - O(nlogn)
int minimumEffort(vector<vector<int>>& tasks) 
{
    // Sort tasks by descending order of (minimum - actual)
    sort(tasks.begin(), tasks.end(), [](const vector<int>& a, const vector<int>& b) 
    {
        return (b[1] - b[0]) < (a[1] - a[0]);
    });

    int totalEnergyRequired = 0;
    int currentEnergy = 0;

    for (auto& task : tasks) 
    {
        int actual = task[0];
        int minimum = task[1];

        if (currentEnergy < minimum) {
            int borrow = minimum - currentEnergy;
            totalEnergyRequired += borrow;
            currentEnergy += borrow;
        }

        currentEnergy -= actual;
    }

    return totalEnergyRequired;
}

/// Patching Array

/// Space Complexity - O(1) 
/// Time Complexity - O(n)
int minPatches(vector<int>& nums, int n) 
{
    int count = 0;
    long long reach = 1;
    int i = 0;
    while(reach <= n)
    {
        if(i < nums.size() && nums[i] <= reach)
        {
            reach += nums[i];
            i++;
        }
        else
        {
            count++;
            reach += reach;
        }
    }
    return count;
}

/// Make Lexicographically Smallest Array by Swapping Elements

/// Space Complexity - O(n) 
/// Time Complexity - O(n)
vector<int> lexicographicallySmallestArray(vector<int>& nums, int limit)
{
    vector<pair<int, int>> arr;
      
    for(int i=0; i<nums.size(); i++)
    {
        arr.push_back(make_pair(nums[i], i));
    }
    
    sort(arr.begin(), arr.end());
    vector<vector<pair<int, int>>> output;

    vector<pair<int, int>> temp;
    temp.push_back(arr[0]);

    for(int i=1; i<nums.size(); i++)
    {
        if(arr[i].first - arr[i - 1].first > limit)
        {
            output.push_back(temp);
            temp.clear();
        }
        temp.push_back(arr[i]);
    }
    output.push_back(temp);

    for(vector<pair<int,int>> x : output)
    {
        vector<int> idx;
        for(pair<int,int> p : x)
        {
            idx.push_back(p.second);
        }
        sort(idx.begin(), idx.end());
        for(int i=0; i<idx.size(); i++)
        {
            nums[idx[i]] = x[i].first;
        }
    }
    return nums;
}

/// Super Washing Machines

/// Space Complexity - O(1) 
/// Time Complexity - O(n)
int findMinMoves(vector<int>& arr) 
{
    int total = 0;
    int sum = accumulate(arr.begin(), arr.end(), 0);
    if(sum % arr.size() != 0)
    {
        return -1;
    }

    int target = sum / arr.size();
    int moves = 0;

    int balance = 0;

    for(int i = 0; i<arr.size(); i++)
    {
        balance += arr[i];
        moves = max(moves, max(abs(balance - (i + 1) * target), arr[i] - target));

    }
    return moves;
}

/// First Missing Positive Integer

/// Space Complexity - O(1)
/// Time complexity - O(n)
int firstMissingPositive(vector<int>& arr) 
{
    int n = arr.size();
    bool one = false;
    for(int i=0; i<n; i++)
    {
        if(arr[i] <= 0 || arr[i] > n)
        {
            arr[i] = 1;
        }
        else if(arr[i] == 1)
        {
            one = true;
        }
    }
    if(one == false)
    {
        return 1;
    }
    for(int i=0; i<n; i++)
    {
        int idx = abs(arr[i]);
        arr[idx - 1] = - abs(arr[idx - 1]);
    }
    for(int i=0; i<n; i++)
    {
        if(arr[i] > 0)
        {
            return (i + 1);
        }
    }
    return (n + 1);   
}

/// Most Profit Assigning Work

/// Space Complexity - O(n)
/// Time complexity - O(nlogn)
int maxProfitAssignment(vector<int>& difficulty, vector<int>& profit, vector<int>& worker)
{
    vector<pair<int,int>> v;

    for(int i=0; i<profit.size(); i++)
    {
        v.push_back(make_pair(difficulty[i], profit[i]));
    }

    sort(v.begin(), v.end());

    int maxProfit = 0;

    for(auto ability : worker)
    {
        int worker_profit = 0;
        for(auto obj : v)
        {
            if(obj.first > ability)
            {
                break;
            }
            if(obj.first <= ability)
            {
                worker_profit = max(worker_profit, obj.second);
            }
        }
        maxProfit = maxProfit + worker_profit;
    }
    return maxProfit;
}

/// Kadane's Algorithm

/// Space Complexity - O(1)
/// Time complexity - O(n)
int Get_Maximum_Subarray_Sum(vector<int>& arr)
{
    int n = arr.size();
    int ans = 0;
    int temp = INT_MIN;
    for(int i=0; i<n; i++)
    {
        ans = max(arr[i], (ans + arr[i]));
        temp = max(temp, ans);
    }
    return temp;
}

/// Smallest sum contiguous sub Array

/// Space Complexity - O(1)
/// Time complexity - O(n)
int smallestSumSubarray(vector<int>& arr)
{
    int temp = INT_MAX;
    int ans = 0;
    for(int i=0; i<arr.size(); i++)
    {
        ans = min(arr[i], ans + arr[i]);
        temp = min(temp, ans);
    }
    return temp;
}

/// Maximum difference of zeros and ones in binary string

/// Space Complexity - O(1)
/// Time complexity - O(n)
int maxSubstring(string str)
{
    int ans = 0;
    int temp = INT_MIN;
    for(int i=0; i<str.size(); i++)
    {
        int num = (str[i] == '1') ? -1 : 1;
        ans = max(num, (ans + num));
        temp = max(temp, ans);
    }
    return temp;
}

/// K-Concatenation Maximum Sum

/// Space Complexity - O(n)
/// Time complexity - O(n)
int kConcatenationMaxSum(vector<int>& arr, int k)
{
    int n = arr.size();
    if(k == 1)
    {
        return Get_Maximum_Subarray_Sum(arr);
    }

    int sum = 0;
    for(int i=0; i<n; i++)
    {
        sum += arr[i];
    }

    vector<int> temp;
    for(int j=0; j<2; j++)
    {
        for(int i=0; i<n; i++)
        {
            temp.push_back(arr[i]);
        }
    }
    int res = Get_Maximum_Subarray_Sum(temp);

    if(sum < 0)
    {
        return res < 0 ? 0 : res;
    }
    return (res + (k - 2) * sum);
}

/// Maximum Absolute Sum of Any Subarray

/// Space Complexity - O(1)
/// Time complexity - O(n)
int maxAbsoluteSum(vector<int>& arr)
{
    int posSum = 0;
    int negSum = 0;
    int max_sum = INT_MIN;
    int n = arr.size();

    for(int i=0; i<n; i++)
    {
        posSum += arr[i];
        negSum += arr[i];
        max_sum = max({max_sum, posSum, abs(negSum)});
        if(posSum < 0)
        {
            posSum = 0;
        }
        if(negSum > 0)
        {
            negSum = 0;
        }
    }
    return max_sum;
}

/// Sum of Absolute Differences in a Sorted Array

/// Space Complexity - O(n)
/// Time complexity - O(n)
vector<int> getSumAbsoluteDifferences(vector<int>& arr)
{
    int n = arr.size();
    vector<int> presum(n);
    presum[0] = arr[0];
    for(int i=1; i<n; i++)
    {
        presum[i] = arr[i] + presum[i - 1];
    }

    vector<int> res(n, 0);
    for(int i=0; i<n; i++)
    {
        int curr_small = arr[i] * (i + 1);
        int curr_big = arr[i] * (n - i - 1);
        int prefix_small = presum[i];
        int prefix_big = presum[n - 1] - presum[i];

        res[i] = (curr_small - prefix_small) + (prefix_big - curr_big);
    }
    return res;
}

/// H - Index I

/// Space Complexity - O(1)
/// Time complexity - O(nlogn)
int hIndex(vector<int>& citations) 
{
    int n = citations.size();
    sort(citations.begin(), citations.end());

    for (int i = 0; i < n; i++) 
    {
        if (citations[i] >= n - i) 
        {
            return n - i;
        }
    }

    return 0;
}

/// Total count of elements having frequency one in each Subarray

/// Space Complexity - O(n) 
/// Time Complexity - O(n)
int Get_Sub_Array_Frequency(vector<int>& arr)
{
    int n = arr.size();
    unordered_map<int, vector<int>> mp;

    for(int i=0; i<n; i++)
    {
        if(mp.find(arr[i]) == mp.end())
        {
            mp[arr[i]].push_back(-1);
        }
        mp[arr[i]].push_back(i);
    }
    for(auto it : mp)
    {
        mp[it.first].push_back(n);
    }

    int ans = 0;

    for(auto it : mp)
    {
        vector<int> temp = it.second;
        for(int i=1; i<temp.size()-1; i++)
        {
            int left = temp[i] - temp[i - 1];
            int right = temp[i + 1] - temp[i];
            ans = ans + (left * right);
        }
    }

    return ans;
}

/// Count Number of Nice Sub arrays

/// Space Complexity - O(n)
/// Time complexity - O(n)
int numberOfSubarrays(vector<int>& arr, int k)
{
    for(int i=0; i<arr.size(); i++)
    {
        if(arr[i] % 2 == 0)
        {
            arr[i] = 0;
        }
        else
        {
            arr[i] = 1;
        }
    }
    int count = 0;
    unordered_map<int,int> mp;
    mp[0] = 1;
    int sum = 0;

    for(int i=0; i<arr.size(); i++)
    {
        sum += arr[i];
        if(mp.find(sum - k) != mp.end())
        {
            count += mp[sum - k];
        }
        mp[sum]++;
    }
    return count;
}

/// Maximum Sum Of 3 Non Overlapping Subarrays
/// Space Complexity - O(n) 
/// Time Complexity - O(n)
vector<int> maxSumOfThreeSubarrays(vector<int>& nums, int k)
{
    int n = nums.size();
    
    vector<int> windowSum(n - k + 1, 0);
    int currSum = 0;
    for (int i = 0; i < n; i++) 
    {
        currSum += nums[i];
        if (i >= k) 
        {
            currSum -= nums[i - k];
        }
        if (i >= k - 1) 
        {
            windowSum[i - k + 1] = currSum;
        }
    }

    vector<int> left(windowSum.size(), 0);
    int best = 0;
    for (int i = 0; i < windowSum.size(); i++) 
    {
        if (windowSum[i] > windowSum[best]) 
        {
            best = i;
        }
        left[i] = best;
    }

    vector<int> right(windowSum.size(), 0);
    best = windowSum.size() - 1;
    for (int i = windowSum.size() - 1; i >= 0; --i) 
    {
        if (windowSum[i] >= windowSum[best]) 
        {
            best = i;
        }
        right[i] = best;
    }

    vector<int> result(3, -1);
    for (int j = k; j < windowSum.size() - k; ++j) {
        int i = left[j - k];  
        int l = right[j + k]; 
        if (result[0] == -1 || windowSum[i] + windowSum[j] + windowSum[l] > windowSum[result[0]] + windowSum[result[1]] + windowSum[result[2]]) 
        {
            result[0] = i;
            result[1] = j;
            result[2] = l;
        }
    }

    return result;
}

/// Maximum Frequency Of An Element After Performing Operations I

/// Space Complexity - O(n) 
/// Time Complexity - O(n)
int maxFrequency(vector<int>& arr, int k, int numOperations) 
{
    int minNum = *min_element(arr.begin(), arr.end());
    int maxNum = *max_element(arr.begin(), arr.end());
    int ans = 0;

    vector<int> freq(maxNum + 1, 0);
    for(int num : nums)
    {
        freq[num]++;
            
    }

    for(int i=1; i<=maxNum; i++)
    {
        freq[i] += freq[i - 1];
    }

    for(int curr = minNum; curr<=maxNum; curr++)
    {

        int l = max(minNum,curr - k);
        int r = min(maxNum,curr + k);

        int f = freq[curr] - freq[curr - 1];

        int extra = min(numOperations, freq[r] - freq[l - 1] - f);
        ans = max(ans, f + extra);
    }

    return ans;
}


/// Maximum Frequency Of An Element After Performing Operations II

/// Space Complexity - O(n) 
/// Time Complexity - O(n)
int maxFrequency(vector<int>& nums, int k, int numOperations) 
{
        
    int ans = 1;
    int adjustable = 0;

    // Containers for line sweep Algo
    unordered_map<int, int> frequency;
    set<int> candidates;
    unordered_map<int, int> critical_points;

    for(int num: nums) 
    {
        frequency[num]++;
        critical_points[num - k]++;
        critical_points[num + k + 1]--;
        candidates.insert(num);
        candidates.insert(num - k);
        candidates.insert(num + k + 1);
    }

    for(int num: candidates) 
    {
        adjustable += critical_points.contains(num) ? critical_points[num] : 0;
        int frequencyOfNum = frequency.contains(num) ? frequency[num] : 0;
        int adjusted = adjustable - frequencyOfNum;
        ans = max(ans, frequencyOfNum + min(adjusted, numOperations));
    }

    return ans;
}

/// Continuous Subarray

/// Space Complexity - O(n)
/// Time complexity - O(nlogn)
long long continuousSubarrays(vector<int>& nums)
{
    map<int, int> freq;
    int left = 0;
    int right = 0;
       
    long long count = 0;  

    while(right < nums.size()) 
    {
        freq[nums[right]]++;

        while(freq.rbegin()->first - freq.begin()->first > 2)
        {
            freq[nums[left]]--;
            if(freq[nums[left]] == 0)
            {
                freq.erase(nums[left]);
            }
            left++;
        }

        count += right - left + 1;
        right++;
    }
    return count;
}

/// Sort 0 1 (Partition)

/// Space Complexity - O(1)
/// Time Complexity - O(n)
void Sort01(int* arr, int n)
{
    int j = 0;
    for(int i=0; i<n; i++)
    {
        if(arr[i] != 1)
        {
            swap(arr[j], arr[i]);
            j++;
        }
    }
}

/// Sort 0 1 2

/// Space Complexity - O(1)
/// Time Complexity - O(n)
void Sort012(int* arr, int n)
{
    int j = 0;
    int k = n - 1;
    int i = 0;
    while(i < n && i <= k)
    {
        if(arr[i] == 0)
        {
            swap(arr[j], arr[i]);
            j++;
            i++;
        }
        else if(arr[i] == 1)
        {
            i++;
        }
        else if(arr[i] == 2)
        {
            swap(arr[k], arr[i]);
            k--;
        }
    }
}

/// Count Nice Pairs in an Array (nums[i] + rev(nums[j]) == nums[j] + rev(nums[i]))

/// Space Complexity - O(n)
/// Time Complexity - O(n + n * len(max(arr))) 
int rev(int n)
{
    int num = 0;
    while(n > 0)
    {
        num = (num * 10) + (n % 10);
        n = n / 10;
    }
    return num;
}

int countNicePairs(vector<int>& arr)
{
    unordered_map<int, int> mp;
    int n = arr.size();
    int count = 0;
    for(int i=0; i<n; i++)
    {
        count += mp[arr[i] - rev(arr[i])];
        mp[arr[i] - rev(arr[i])]++;
    }
    return count;
}

/// Make Array Elements Equal to Zero

/// Space Complexity - O(1)
/// Time Complexity - O(n) 
int countValidSelections(vector<int>& nums) 
{
    int total = accumulate(nums.begin(), nums.end(), 0LL), ls = 0, cases = 0;
    for (int num : nums) {
        int rs = total - ls - num;
        if (num == 0) {
            if (ls == rs) {
                cases += 2;
            } else if (ls == rs - 1 || ls - 1 == rs) {
                cases++;
            }
        }
        ls += num;
    }
    return cases;
}

/// Find All Duplicates in an Array

/// Space Complexity - O(1)
/// Time Complexity - O(n) 
vector<int> findDuplicates(vector<int>& arr)
{
    vector<int> res;
    int n = arr.size();
    for(int i=0; i<n; i++)
    {
        int idx = abs(arr[i]) - 1;
        if(arr[idx] < 0)
        {
            res.push_back(abs(arr[i]));
        }
        else
        {
            arr[idx] = -1 * arr[idx];
        }
    }
    return res;
}

/// Rearrange the given array so that arr[i] becomes arr[arr[i]] with O(1) extra space
/// arr[i] = new * n + old

/// Space Complexity - O(1)
/// Time Complexity - O(n) 
void arrange(long long arr[], int n)
{
    for(int i=0; i<n; i++)
    {
        int new_num = arr[arr[i]] % n;
        int old_num = arr[i] % n;
        arr[i] = new_num * n + old_num;
    }

    for(int i=0; i<n; i++)
    {
        arr[i] = arr[i] / n;
    }
}

/// Smallest Positive Number That Can Not Be Form From Some Elements Sum

/// Space Complexity - O(1)
/// Time Complexity - O(nlogn)
int findSmallest(int* arr, int n)
{
    sort(arr, arr + n);
    int res = 1;
    for(int i=0; i<n; i++)
    {
        if(arr[i] > res)
        {
            return res;
        }
        res = res + arr[i];
    }
    return res;
}

/// Find Duplicate range of element (1 to n)

/// Space Complexity - O(1)
/// Time Complexity - O(n) 
int Get_Duplicate(int* num, int n)
{
    int slow = 0;
    int fast = 0;
    while(true)
    {
        slow = num[slow];
        fast = num[num[fast]];
        if(slow == fast)
        {
            break;
        }
    }
    fast = 0;
    while(fast != slow)
    {
        slow = num[slow];
        fast = num[fast];
    }
    return slow;
}

/// Maximum Sum Obtained of Any Permutation

/// Space Complexity - O(n)
/// Time Complexity - O(nlogn) 
int maxSumRangeQuery(vector<int>& arr, vector<vector<int>>& req)
{
    int n = arr.size();
    vector<int> ranges(n + 1);
    for(int i=0; i<req.size(); i++)
    {
        ranges[req[i][0]]++;
        ranges[req[i][1] + 1]--;
    }
    for(int i=1; i<=n; i++)
    {
        ranges[i] = ranges[i - 1] + ranges[i];
    }
    sort(ranges.begin(), ranges.end(), greater<int>());
    sort(arr.begin(), arr.end(), greater<int>());
    int mod = 1e9 + 7;
    int i = 0;
    long long sum = 0;
    while(ranges[i] != 0)
    {
        sum += (long long) ranges[i] * arr[i];
        i++;
    }
    return sum % mod;
}


/// Pairs with certain difference

/// Space Complexity - O(1)
/// Time Complexity - O(nlogn) 
int maxSumPair(vector<int>& arr, int n, int k)
{
    int max_sum = 0;
    sort(arr.begin(), arr.end());

    int i = n - 1;
    while(i >= 1)
    {
        if(arr[i] - arr[i - 1] < k)
        {
            max_sum += arr[i] + arr[i - 1];
            i = i - 2;
        }
        else
        {
            i--;
        }
    }
    return max_sum;
}

/// Maximize Number Of 1's By Flipping O's

/// Space Complexity - O(1)
/// Time Complexity - O(n)
int findZeroes(int arr[], int n, int m)
{
    int zeroCount = 0;
    int len = 0;
    int j = 0;

    for(int i=0; i<n; i++)
    {
        if(arr[i] == 0)
        {
            zeroCount++;
        }
        while(zeroCount > m)
        {
            if(arr[j] == 0)
            {
                zeroCount--;
            }
            j++;
        }
        len = max(len, i - j + 1);
    }
    return len;
}

/// Maximum Length of Subarray With Positive Product

/// Space Complexity - O(1)
/// Time Complexity - O(n)
int getMaxLen(vector<int>& arr)
{
    int i = 0;
    int len = 0;

    while(i < arr.size())
    {
        int si = i;
        while(si < arr.size() && arr[si] == 0)
        {
            si++;
        }
        int ei = si;

        int count = 0;
        int st_n = -1;
        int en_n = -1;
        while(ei < arr.size() && arr[ei] != 0)
        {
            if(arr[ei] < 0)
            {
                count++;
                if(st_n == -1)
                {
                    st_n = ei;
                }
                en_n = ei;
            }
            ei++;
        }
        if(count % 2 == 0)
        {
            len = max(len, ei - si);
        }
        else
        {
            len = max(len, ei - st_n - 1);
            len = max(len, en_n - si);
        }
        i = ei;
    }
    return len;
}

/// Minimum Swaps to Group All 1's Together II

/// Space Complexity - O(1)
/// Time Complexity - O(2 * n)
int minSwaps(vector<int>& arr)
{
    int n = arr.size() ;
    int one = 0;

    for(auto x : arr)
    {
        if(x == 1)
        {
            one++;
        }
    }
    if(one == 0)
    {
        return 0;
    }

    int min_swaps = INT_MAX;
    int zero = 0;

    for(int i=0; i<one; i++)
    {
        if(arr[i] == 0)
        {
            zero++;
        }
    }

    min_swaps = min(min_swaps, zero);

    int j = 0;
    int size = n * 2;
    for(int i=one; i<size && j<=(size-one); i++)
    {
        if(arr[j % n] == 0)
        {
            zero--;
        }
        j++;
        if(arr[i % n] == 0)
        {
            zero++;
        }
        min_swaps = min(min_swaps, zero);
    }
    return min_swaps;
}

/// Searching in an array where adjacent differ by at most k

/// Space Complexity - O(1)
/// Time Complexity - O(n)
int search(int* arr, int n, int x, int k)
{
    int i = 0;
    int diff = -1;
    while(i < n)
    {
        if(arr[i] == x)
        {
            return i;
        }
        else
        {
            diff = abs(arr[i] - x);
            i = i + max(1,diff/k);
        }
    }
    return -1;
}

/// Pair with greatest product in array

/// Space Complexity - O(n)
/// Time Complexity - O(nlogn)
int findGreatest(int arr[], int n)
{
    sort(arr, arr + n);
    unordered_map<int,int> mp;
    for(int i=0; i<n; i++)
    {
        mp[arr[i]]++;
    }
    for(int i=n-1; i>=0; i--)
    {
        int num = arr[i];
        for(int j=1; j<=sqrt(num); j++)
        {
            if(mp.find(j) != mp.end() && num % j == 0)
            {
                if(mp.find(num / j) != mp.end())
                {
                    if((num / j == j && mp[j] < 2) || (j == 1 && mp[num] < 2))
                    {
                        continue;
                    }
                    return arr[i];
                }
            }
        }
    }
    return -1;
}

/// Make Sum Divisible by P

/// Space Complexity - O(n)
/// Time Complexity - O(n) 
int minSubarray(vector<int>& arr, int p)
{
    int n = arr.size();
    int rem_sum = 0;

    for(auto x : arr)
    {
        rem_sum = (rem_sum + x) % p;
    }
    if(rem_sum == 0)
    {
        return 0;
    }
    unordered_map<long long, int> mp;
    mp[0] = -1;
    long long pre_sum = 0;
    int ans = INT_MAX;
    for(int i=0; i<n; i++)
    {
        pre_sum = (pre_sum + arr[i]) % p;
        mp[pre_sum] = i;
        long long key = (pre_sum - rem_sum + p) % p;
        if(mp.find(key) != mp.end())
        {
            ans = min(ans, i - mp[key]);
        }
    }
    if(ans == INT_MAX || ans == n)
    {
        return -1;
    }
    return ans;
}

/// Longest Continuous Subarray With Absolute Difference Less Than or Equal to Limit

/// Space Complexity - O(n)
/// Time Complexity - O(n) 
int longestSubarray(vector<int>& nums, int limit) 
{
    int n = nums.size();
    multiset<int> st;
    int i = 0;
    int j = 0;
    int maxLength = 0;

    while (j < n)
    {
        st.insert(nums[j]);

        while (*st.rbegin() - *st.begin() > limit) 
        {
            st.erase(st.find(nums[i]));
            ++i;
        }

        maxLength = max(maxLength, j - i + 1);
        j++;
    }

    return maxLength;
}

/// Count Subarrays With Fixed Bounds

/// Space Complexity - O(n)
/// Time Complexity - O(n)
long long countSubarrays(vector<int>& nums, int minK, int maxK) 
{
    long long ans = 0;
    int n = nums.size();
    int lastMin = -1, lastMax = -1, lastInvalid = -1;

    for(int i = 0; i < n; i++) {
        if(nums[i] < minK || nums[i] > maxK) {
            lastInvalid = i;
        }
        if(nums[i] == minK) {
            lastMin = i;
        }
        if(nums[i] == maxK) {
            lastMax = i;
        }
        int validStart = min(lastMin, lastMax);
        long long tempRes = validStart - lastInvalid;
        ans += tempRes <= 0 ? 0 : tempRes;
    }

    return ans;
}

/// Maximum Number of Non-Overlapping Sub arrays With Sum Equals Target

/// Space Complexity - O(n)
/// Time Complexity - O(n) 
int maxNonOverlapping(vector<int>& arr, int target)
{
    unordered_map<int,int> mp;
    int sum = 0;
    int count = 0;
    int prev_idx = INT_MIN;
    mp[0] = -1;

    for(int i=0; i<arr.size(); i++)
    {
        sum += arr[i];
        if(mp.find(sum - target) != mp.end() && mp[sum - target] >= prev_idx)
        {
            count++;
            prev_idx = i;
        }
        mp[sum] = i;
    }
    return count;
}

/// Count of Interesting Subarrays

/// Space Complexity - O(n)
/// Time Complexity - O(n)
long long countInterestingSubarrays(vector<int>& nums, int modulo, int k) 
{
    long long count = 0;
    long long equals = 0;
    unordered_map<int, long long> mp;
    mp[0] = 1;

    for (int ele : nums) 
    {
        if (ele % modulo == k) equals++;

        int rem = equals % modulo;
        int needed = (rem - k + modulo) % modulo;

        count += mp[needed];
        mp[rem]++;
    }

    return count;
}

/// Count Subarrays With Score Less Than K

/// Space Complexity - O(1)
/// Time Complexity - O(n)
long long countSubarrays(vector<int>& nums, int k) 
{
    long long count = 0;
    long long sum = 0;
    int left = 0;
    for (int right = 0; right < nums.size(); right++) 
    {
        sum += nums[right];
        while (sum * (right - left + 1) >= k) 
        {
            sum -= nums[left++];
        }
        count += (right - left + 1);
    }
    return count;
}

/// Count Number Of Element Of Largest Sub-Array Sum Equal To K (Prefix Sum) (store sum & index)

/// Space Complexity - O(n)
/// Time Complexity - O(n)
int CountSubArrayLength(int* arr, int n, int k)
{
    unordered_map<int, int> mp;
    int count = 0;
    int sum = 0;
    for(int i=0; i<n; i++)
    {
        sum = sum + arr[i];
        if(sum == k)
        {
            count = max(count, i + 1);
        }
        if(mp.find(sum - k) != mp.end())
        {
            count = max(count, i - mp[sum - k]);
        }
        if(mp.find(sum) == mp.end())
        {
            mp[sum] = i;
        }
    }
    return count;
}

/// Count Number Of Sub-Array in which Element Sum is Divisible by K (Prefix Sum) (store sum & frequency)

/// Space Complexity - O(n)
/// Time Complexity - O(n)
int SubArrayDivisibleByK(int* arr, int n, int k)
{
    unordered_map<int, int> mp;
    int count = 0;
    int sum = 0;
    int rem = 0;
    mp[0] = 1;
    for(int i=0; i<n; i++)
    {
        sum = sum + arr[i];
        rem = sum % k;
        while(rem < 0)
        {
            rem = rem + k;
        }
        if(mp.find(rem) != mp.end())
        {
            count = count + mp[rem];
        }
        mp[rem]++;
    }
    return count;
}

/// Longest Sub-Array in which Element Sum is Divisible by K (Prefix Sum) (store sum & index)

/// Space Complexity - O(n)
/// Time Complexity - O(n)
int LongestSubArrayDivisibleByK(int* arr, int n, int k)
{
    unordered_map<int, int> mp;
    int count = 0;
    int sum = 0;
    int rem = 0;
    for(int i=0; i<n; i++)
    {
        sum = sum + arr[i];
        rem = sum % k;
        while(rem < 0)
        {
            rem = rem + k;
        }
        if(rem == 0)
        {
            count = max(count, i + 1);
        }
        if(mp.find(rem) != mp.end())
        {
            count = max(count, i - mp[rem]);
        }
        if(mp.find(rem) == mp.end())
        {
            mp[rem] = i;
        }
    }
    return count;
}

/// Check If Array Can Be Pair Where Each Pair Sum Is Divisible By K

/// Space Complexity - O(n)
/// Time Complexity - O(n)
bool canPair(vector<int> arr, int k)
{
    int n = arr.size();
    unordered_map<int,int> mp;
    for(int i=0; i<n; i++)
    {
        mp[arr[i] % k]++;
    }
    if(mp[0] % 2 != 0)
    {
        return false;
    }
    for(int i=0; i<n; i++)
    {
        int rem = arr[i] % k;
        if(rem == 0)
        {
            continue;
        }
        if(mp.find(k - rem) == mp.end())
        {
            return false;
        }
        mp[k - rem]--;
        if(mp[k - rem] == 0)
        {
            mp.erase(k - rem);
        }
    }
    return true;
}

/// Count Subarrays Where Max Element Appears At Least K Times

/// Space Complexity - O(n)
/// Time Complexity - O(n)
long long countSubarrays(vector<int>& arr, int k) 
{
    long long count = 0;
    int maxEle = *max_element(arr.begin(), arr.end());
    long long maxEleCount = 0;
    int si = 0;
    for(int ei=0; ei<arr.size(); ei++)
    {
        if(arr[ei] == maxEle)
        {
            maxEleCount++;
        }
        while(maxEleCount >= k)
        {
            if(arr[si] == maxEle)
            {
                maxEleCount--;
            }
            si++;
        }
        count += si;
    }
    return count;      
}

/// Count the Number of Good Subarrays

/// Space Complexity - O(n) 
/// Time Complexity - O(n)
long long countGood(vector<int>& arr, int k)
{
    long long res = 0;
    unordered_map<int,int> mp;

    int i = 0;
    int j = 0;
    long long pairs = 0;

    while(j < arr.size())
    {
        pairs += mp[arr[j]];
        mp[arr[j]]++;
        if(pairs >= k)
        {
            while(i <= j && pairs >= k)
            {
                res += (arr.size() - j);
                mp[arr[i]]--;
                pairs -= mp[arr[i]];
                i++;
            }
        }
        j++;
    }
    return res;
}

/// Count Number Of Sub - array With Equal 0, 1, 2

/// Space Complexity - O(1)
/// Time Complexity - O(n)
int Count_Sub_Array(int* arr, int n)
{
    int zeros = 0;
    int ones = 0;
    int twos = 0;
    int count = 0;
    unordered_map<string,int> mp;
    int temp1 = ones - zeros;
    int temp2 = twos - ones;
    string key = to_string(temp1) + "#" + to_string(temp2);
    mp[key]++;
    for(int i=0; i<n; i++)
    {
        if(arr[i] == 0)
        {
            zeros++;
        }
        else if(arr[i] == 1)
        {
            ones++;
        }
        else if(arr[i] == 2)
        {
            twos++;
        }
        temp1 = ones - zeros;
        temp2 = twos - ones;
        key = to_string(temp1) + "#" + to_string(temp2);
        if(mp.find(key) != mp.end())
        {
            count = count + mp[key];
        }
        mp[key]++;
    }
    return count;
}

/// Number of sub arrays with sum in given range

/// Space Complexity - O(1)
/// Time Complexity - O(n)
int countSubLessEqual(vector<int> arr, int n, int x)
{
    int i = 0;
    int j = 0;
    long long sum = 0;
    long long count = 0;
    while(i < n)
    {
        sum = sum + arr[i];
        while(sum > x)
        {
            sum = sum - arr[j];
            j++;
        }
        count = count + (i - j + 1);
        i++;
    }
    return count;
}

int countSubarray(int n, vector<int> arr, int L, int R)
{
    int right = countSubLessEqual(arr, n, R);
    int left = countSubLessEqual(arr, n, L - 1);
    return (right - left);
}

/// Right Most Non - Zero Digit in the product of array elements

/// Space Complexity - O(1)
/// Time Complexity - O(n)
int rightmostNonZeroDigit(int n, int arr[])
{
    int count = 0;
    long long int product = 1;
    for(int i=0; i<n; i++)
    {
        if(arr[i] == 0)
        {
            return -1;
        }
        while(arr[i] > 0 && arr[i] % 5 == 0)
        {
            arr[i] = arr[i] / 5;
            count++;
        }
    }
    for(int i=0; i<n; i++)
    {
        if(count == 0)
        {
            break;
        }
        while(arr[i] > 0 && count > 0 && arr[i] % 2 == 0)
        {
            arr[i] = arr[i] / 2;
            count--;
        }
    }
    if(count > 0)
    {
        return 5;
    }
    long long int LastDigit = 1;
    for(int i=0; i<n; i++)
    {
        LastDigit = (LastDigit * arr[i]) % 10;
    }
    return LastDigit;
}

/// Rotate a sorted array by k

/// Space Complexity - O(1)
/// Time Complexity - O(n)
int* RotateArrayByK(int* arr, int n, int k)
{
    if(k < 0)
    {
        k = k + n;
    }
    k = k % n;
    int i = 0;
    int j = n - k - 1;
    while(i <= j)
    {
        swap(arr[i], arr[j]);
        i++;
        j--;
    }
    i = n - k;
    j = n - 1;
    while(i <= j)
    {
        swap(arr[i], arr[j]);
        i++;
        j--;
    }
    i = 0;
    j = n - 1;
    while(i <= j)
    {
        swap(arr[i], arr[j]);
        i++;
        j--;
    }
    return arr;
}

/// Maximum Sum Path In Two Array

/// Space Complexity - O(1)
/// Time Complexity - O(max(n, m))
int max_path_sum(int arr1[], int arr2[], int n1, int n2)
{
    int i = 0;
    int j = 0;
    int sum1 = 0;
    int sum2 = 0;
    int res = 0;
    while(i < n1 && j < n2)
    {
        if(arr1[i] > arr2[j])
        {
            sum1 = sum1 + arr2[j];
            j++;
        }
        else if(arr1[i] < arr2[j])
        {
            sum2 = sum2 + arr1[i];
            i++;
        }
        else if(arr1[i] == arr2[j])
        {
            res = res + max(sum1,sum2) + arr1[i];
            sum1 = 0;
            sum2 = 0;
            i++;
            j++;
        }
    }
    while(i < n1)
    {
        sum2 = sum2 + arr1[i];
        i++;
    }
    while(j < n2)
    {
        sum1 = sum1 + arr2[j];
        j++;
    }
    return res + max(sum1,sum2);
}

/// Maximum Length of Chain with (arr[i].second < arr[j].first)
/// Space Complexity - O(1)
/// Time Complexity - O(nlogn + n)
bool Compare(pair<int,int> obj1, pair<int,int> obj2)
{
    return obj1.second < obj2.second;
}

int maxChainLen(vector<pair<int,int>>& p, int n)
{
    vector<pair<int,int>> arr;
    for(int i=0; i<n; i++)
    {
        int num1 = p[i].first;
        int num2 = p[i].second;
        arr.push_back(make_pair(num1, num2));
    }
    sort(arr.begin(), arr.end(), Compare);

    int length = 1;
    int prev = arr[0].second;

    for(int i=1; i<n; i++)
    {
        if(prev < arr[i].first)
        {
            length++;
            prev = arr[i].second;
        }
    }
    return length;
}

/// Container With Most Water

/// Space Complexity - O(1)
/// Time Complexity - O(n)
int maxArea(vector<int>& arr)
{
    int maxx = INT_MIN;
    int l = 0;
    int r = arr.size() - 1;
    int ans = 0;
    while(l < r)
    {
        if(arr[l] <= arr[r])
        {
            ans = arr[l] * (r - l);
            l++;
        }
        else
        {
            ans = arr[r] * (r - l);
            r--;
        }
        maxx = max(maxx, ans);
    }
    return maxx;
}

/// Triplet closest to Sum

/// Space Complexity - O(1)
/// Time Complexity - O(nlogn + n^2)
int threeSumClosest(vector<int> arr, int target)
{
    sort(arr.begin(), arr.end());
    int n = arr.size();
    int diff = INT_MAX;
    int value = 0;
    for(int i=0; i<n-2; i++)
    {
        int j = i + 1;
        int k = n - 1;
        while(j < k)
        {
            if(arr[i] + arr[j] + arr[k] == target)
            {
                return (arr[i] + arr[j] + arr[k]);
            }
            if(abs(arr[i] + arr[j] + arr[k] - target) < diff)
            {
                diff = abs(arr[i] + arr[j] + arr[k] - target);
                value = arr[i] + arr[j] + arr[k];
            }
            if((arr[i] + arr[j] + arr[k]) <= target)
            {
                j++;
            }
            else
            {
                k--;
            }
        }
    }
    return value;
}

/// Four Sum Problem

/// Space Complexity - O(1)
/// Time Complexity - O(nlogn + n^3)
vector<vector<int>> Four_Sum(vector<int>& nums, int target)
{
    set<vector<int>> ans;
    int n = nums.size();
    sort(nums.begin(), nums.end());

    for(int i=0; i<n-3; i++)
    {
        for(int j=i+1; j<n-2; j++)
        {
            int left = j + 1;
            int right = n - 1;

            while(left < right)
            {
                int sum = nums[i] + nums[j] + nums[left] + nums[right];
                if(sum == target)
                {
                    vector<int> temp;
                    temp.push_back(nums[i]);
                    temp.push_back(nums[j]);
                    temp.push_back(nums[left]);
                    temp.push_back(nums[right]);
                    ans.insert(temp);
                    left++;
                }
                else if(sum < target)
                {
                    left++;
                }
                else
                {
                    right++;
                }
            }
        }
    }
    vector<vector<int>> res;
    for(auto it : ans)
    {
        res.push_back(it);
    }
    return res;
}

/// Two sum problem 

/// Space Complexity - O(1)
/// Time Complexity - O(n)
vector<int> Two_Sum(vector<int>& arr, int target)
{
    vector<int> res;
    unordered_map<int,int> mp;
    int n = arr.size();

    for(int i=0; i<n; i++)
    {
        if(mp.find(target - arr[i]) != mp.end())
        {
            res.push_back(mp[target - arr[i]]);
            res.push_back(i + 1);
            return res;
        }
        if(mp.find(arr[i]) == mp.end())
        {
            mp[arr[i]] = i + 1;
        }
    }
    return res;
}

/// Maximum Beauty of an Array After Applying Operation

/// Space Complexity - O(300002)
/// Time Complexity - O(300002)
int maximumBeauty(vector<int>& arr, int k)
{
    int len = 0;
    int offset = 1e5;

    vector<int> vec(300002, 0);

    for(int i=0; i<arr.size(); i++)
    {
        vec[arr[i] - k + offset]++;
        vec[arr[i] + k + 1 + offset]--;
    }

    int temp_len = 0;
    for(auto x : vec)
    {
        temp_len += x;
        len = max(len, temp_len);
    }
    return len;
}

/// Count Number Of Possible Triangles

/// Space Complexity - O(1)
/// Time Complexity - O(nlogn + n^2)
int findNumberOfTriangles(int* arr, int n)
{
    sort(arr, arr + n);
    int l;
    int h;
    int count = 0;
    for(int i=n-1; i>=2; i--)
    {
        l = 0;
        h = i - 1;
        while(l < h)
        {
            if(arr[l] + arr[h] > arr[i])
            {
                count = count + (h - l);
                h--;
            }
            else if(arr[l] + arr[h] <= arr[i])
            {
                l++;
            }
        }
    }
    return count;
}

/// Shortest Subarray to be Removed to Make Array Sorted

/// Space Complexity - O(1)
/// Time Complexity - O(n) 
int findLengthOfShortestSubarray(vector<int>& arr)
{
    int n = arr.size();
    int si = 0;
    int ei = n - 1;
    int len = INT_MAX;
    while(si < n - 1 && arr[si] <= arr[si + 1])
    {
        si++;
    }
    if(si == n - 1)
    {
        return 0;
    }
    len = min(len, n - si - 1);
    while(ei > 0 && arr[ei] >= arr[ei - 1])
    {
        ei--;
    }
    len = min(len, ei);

    int i = 0;
    int j = ei;
    while(i <= si && j < n)
    {
        if(arr[i] <= arr[j])
        {
            len = min(len, j - i - 1);
            i++;
        }
        else
        {
            j++;
        }
    }
    return len;
}

/// Rabbits In Forest

/// Space Complexity - O(n)
/// Time Complexity - O(n)
int numRabbits(vector<int>& answers) 
{
    unordered_map<int, int> freq;
    int res = 0;

    for (int ans : answers) 
    {
        if (ans == 0)
        {
            res += 1;
        } 
        else if (freq[ans] == 0) 
        {
            res += ans + 1;  
            freq[ans] = ans;
        } 
        else
        {
            freq[ans]--;  
        }
    }
    return res;
}

/// Closest Palindrome

/// Space Complexity - O(n)
/// Time Complexity - O(n) where n = number of digits
int Get_Palindrome(int num, bool even)
{
    int res = num;

    if(even != true)
    {
        num = num / 10;
    }

    while(num > 0)
    {
        res = res * 10 + num % 10;
        num = num / 10;
    }
    return res;
}

int closestPalindrome(int num)
{
	string str = to_string(num);
	int len = str.size();

	int i = (len % 2 == 0) ? (len / 2 - 1) : (len / 2);
	int left = stoi(str.substr(0, i + 1));

    vector<int> arr;

    arr.push_back(Get_Palindrome(left, len % 2 == 0));
    arr.push_back(Get_Palindrome(left + 1, len % 2 == 0));
    arr.push_back(Get_Palindrome(left - 1, len % 2 == 0));

    long long int temp1 = pow(10, len - 1) - 1;
    long long int temp2 = pow(10, len) + 1;
    arr.push_back(temp1);
    arr.push_back(temp2);

    int diff = INT_MAX;
    int res = 0;

    for(auto x : arr)
    {
        if(x == num)
        {
            continue;
        }
        else if(abs(x - num) < diff)
        {
            diff = abs(x - num);
            res = x;
        }
        else if(abs(x - num) == diff)
        {
            res = min(res, x);
        }
    }
    return res;
}

/// Count Equal and Divisible Pairs in an Array 

/// Space Complexity - O(n)
/// Time complexity - O(n + sqrt(k) + n * sqrt(k) * log(min(k, n)))
int countPairs(vector<int>& nums, int k) 
{
    int pairs = 0;
    unordered_map<int, vector<int>> mpp;

    for (int i = 0; i < nums.size(); i++) 
    {
        mpp[nums[i]].push_back(i);
    }

    vector<int> divisors;
    for (int d = 1; d * d <= k; d++) 
    {
        if (k % d == 0) 
        {
            divisors.push_back(d);
            if (d != k / d)
            {
                divisors.push_back(k / d);
            }
        }
    }

    for (auto& [key, vec] : mpp) 
    {
        unordered_map<int, int> mpp2;
        for (int i : vec) 
        {
            int gcdd = gcd(i, k);
            int need = k / gcdd;
            
            pairs += mpp2[need]; 

            for (int d : divisors) 
            {
                if (i % d == 0)
                {
                    mpp2[d]++;
                }
            }
        }
    }

    return pairs;
}

/// Minimum Operations to Make the Array Alternating

/// Space Complexity - O(n) 
/// Time Complexity - O(n) 
int minimumOperations(vector<int>& nums) 
{
    int n = nums.size();
    if (n == 1) return 0; // Already alternating

    unordered_map<int, int> freqEven, freqOdd;
    int totalEven = 0, totalOdd = 0;

    // Step 1: Count frequency for even and odd indices
    for (int i = 0; i < n; i++) 
    {
        if (i % 2 == 0) 
        {
            freqEven[nums[i]]++;
            totalEven++;
        } else 
        {
            freqOdd[nums[i]]++;
            totalOdd++;
        }
    }

    // Step 2: Find top 2 most frequent numbers in even and odd positions
    auto getTopTwo = [](unordered_map<int,int>& freq) {
        pair<int,int> first = {0, 0};  // (count, number)
        pair<int,int> second = {0, 0};

        for (auto& entry : freq) {
            int num = entry.first;
            int count = entry.second;
            if (count > first.first) {
                second = first;
                first = {count, num};
            } else if (count > second.first) {
                second = {count, num};
            }
        }
        return make_pair(first, second);
    };

    auto evenTop = getTopTwo(freqEven);
    auto oddTop  = getTopTwo(freqOdd);

    int firstEvenCount = evenTop.first.first;
    int firstEven = evenTop.first.second;
    int secondEvenCount = evenTop.second.first;
    int secondEven = evenTop.second.second;

    int firstOddCount = oddTop.first.first;
    int firstOdd = oddTop.first.second;
    int secondOddCount = oddTop.second.first;
    int secondOdd = oddTop.second.second;

    // Step 3: Calculate minimum operations
    int opsCase1 = totalEven - firstEvenCount;  // Fix even positions
    if (firstEven != firstOdd)
        opsCase1 += (totalOdd - firstOddCount);
    else
        opsCase1 += (totalOdd - secondOddCount);

    int opsCase2 = totalOdd - firstOddCount;   // Fix odd positions
    if (firstOdd != firstEven)
        opsCase2 += (totalEven - firstEvenCount);
    else
        opsCase2 += (totalEven - secondEvenCount);

    return min(opsCase1, opsCase2);
}

/// Maximize Subarrays After Removing One Conflicting Pair

/// Space Complexity - O(n)
/// Time Complexity - O(n)
long long maxSubarrays(int n, vector<vector<int>>& conflictingPairs) 
{
    vector<vector<int>> rightToLeft(n + 1);

    // Build right -> left mapping
    for (auto& pair : conflictingPairs) 
    {
        int leftVal = min(pair[0], pair[1]);
        int rightVal = max(pair[0], pair[1]);
        rightToLeft[rightVal].push_back(leftVal);
    }

    long long result = 0;
    int top1 = 0, top2 = 0;

    vector<long long> bonus(n + 1, 0);

    for (int b = 1; b <= n; b++) 
    {
        for (int a : rightToLeft[b]) 
        {
            if (a > top1) 
            {
                top2 = top1;
                top1 = a;
            } 
            else if (a > top2) 
            {
                top2 = a;
            }
        }

        result += b - top1;
        bonus[top1] += top1 - top2;
    }

    long long maxBonus = 0;
    for (long long b : bonus) 
    {
        maxBonus = max(maxBonus, b);
    }

    return result + maxBonus;
}

/// Odd Number At Odd Places And Even Number At Even Places 

/// Space Complexity - O(1)
/// Time Complexity - O(n)
void reArrange(int arr[], int n)
{
    int even = 0;
    int odd = 1;
    while(even < n && odd < n)
    {
        while(even < n && arr[even] % 2 == 0)
        {
            even = even + 2;
        }
        while(odd < n && arr[odd] % 2 != 0)
        {
            odd = odd + 2;
        }
        if(even < n && odd < n)
        {
            swap(arr[even], arr[odd]);
        }
    }
}

/// Distribute N candies among K people

/// Space Complexity - O(1)
/// Time Complexity - O(n^2)
vector<int> distributeCandies(int candles, int persons)
{
    vector<int> ans(persons, 0);
    int num = 0;
    int value = 1;
    while(candles != 0)
    {
        for(int i=0; i<persons; i++)
        {
            if(candles >= value)
            {
                ans[i] = ans[i] + value;
                candles = candles - value;
                value++;
            }
            else
            {
                ans[i] = ans[i] + candles;
                candles = 0;
                break;
            }
        }
    }
    return ans;
}

/// Distribute Minimum Number Of Candies Among N Students

/// Space Complexity - O(n)
/// Time Complexity - O(n)
int getMin(vector<int> rating)
{
    vector<int> dp(rating.size(), 1);
    for (int i=1; i<rating.size(); i++)
    {
        if(rating[i] > rating[i - 1])
        {
            dp[i] = dp[i - 1] + 1;
        }
    }
    for(int i=rating.size()-2; i>=0; i--)
    {
        if(rating[i] > rating[i + 1] && dp[i] <= dp[i + 1])
        {
            dp[i] = dp[i + 1] + 1;
        }
    }
    return accumulate(dp.begin(), dp.end(), 0);
}

/// Find Good Days to Rob the Bank

/// Space Complexity - O(n) 
/// Time Complexity - O(n) 
vector<int> goodDaysToRobBank(vector<int>& arr, int time) 
{
    int n = arr.size();
    vector<int> res;
        
    vector<int> left(n, 1);
    vector<int> right(n, 1);
        
    for(int i=1; i<n; i++)
    {
        if(arr[i - 1] >= arr[i])
        {
            left[i] = left[i - 1] + 1;
        }
    }
        
    for(int i=n-2; i>=0; i-- )
    {
        if(arr[i + 1] >= arr[i])
        {
            right[i] = right[i + 1] + 1;
        }
    }
        
    for(int i=0;i<n;i++)
    {
        if(left[i] - 1 >= time && right[i] - 1 >= time)
        {
            res.push_back(i);
        }
    }
    return res;
}

/// Circular tour

/// Space Complexity - O(1)
/// Time Complexity - O(n)
int tour(vector<int> petrol, vector<int>& dist, int n)
{
    
    int startidx = 0;
    int fueltank = 0;
    int shortage = 0;
    for(int i=0; i<n; i++)
    {
        fueltank = fueltank + petrol[i] - dist[i];
        if(fueltank < 0)
        {
            startidx = i + 1;
            shortage = shortage + fueltank;
            fueltank = 0;
        }
    }
    if(fueltank + shortage > 0)
    {
        return startidx;
    }
    return -1;
}

/// Assign Cookies

/// Space Complexity - O(1)
/// Time Complexity - O(nlogn) 
int findContentChildren(vector<int>& child, vector<int>& cookie)
{
    sort(child.begin(), child.end());
    sort(cookie.begin(), cookie.end());
    int i = 0;
    int j = 0;
    while(i < child.size() && j < cookie.size())
    {
        if(child[i] <= cookie[j])
        {
            i++;
            j++;
        }
        else
        {
            j++;
        }
    }
    return i;
}

/// Police Catch Thieves

/// Space Complexity - O(n)
/// Time Complexity - O(n) 
int catchThieves(char arr[], int n, int k)
{
    vector<int> police;
    vector<int> chor;
    for(int i=0; i<n; i++)
    {
        if(arr[i] == 'P')
        {
            police.push_back(i);
        }
        else
        {
            chor.push_back(i);
        }
    }

    int count = 0;
    int i = 0;
    int j = 0;
    while(i < police.size() && j < chor.size())
    {
        if(abs(police[i] - chor[j]) <= k)
        {
            i++;
            j++;
            count++;
        }
        else if(police[i] < chor[j])
        {
            i++;
        }
        else if(police[i] > chor[j])
        {
            j++;
        }
    }
    return count;
}

/// minimum time at which there were maximum guests at the party

/// Space Complexity - O(1)
/// Time Complexity - O(nlogn)
vector<int> findMaxGuests(int Entry[], int Exit[], int n)
{
    sort(Entry, Entry + n);
	sort(Exit, Exit + n);

	int in_guest = 0;
	int max_person = 0;
	int res_time = 0;

	int i = 0;
	int j = 0;

	vector<int> output;

    while(i < n && j < n)
    {
        if(Entry[i] <= Exit[j])
        {
            in_guest++;
            if(in_guest > max_person)
            {
                max_person = in_guest;
                res_time = Entry[i];
            }
            i++;
        }
        else if(Entry[i] > Exit[j])
        {
            in_guest--;
            j++;
        }
    }
    output.push_back(max_person);
    output.push_back(res_time);

	return output;
}

/// Minimum Number Of Platform

/// Space Complexity - O(1)
/// Time Complexity - O(nlogn)
int findPlatform(int arr[], int dep[], int n)
{
    sort(arr, arr+n);
    sort(dep, dep+n);
    int i = 0;
    int j = 0;
    int platform = INT_MIN;
    int maxtrain = 0;
    while(i < n && j < n)
    {
        if(arr[i] <= dep[j])
        {
            maxtrain++;
            i++;
        }
        else
        {
            maxtrain--;
            j++;
        }
        platform = max(maxtrain, platform);
    }
    return platform;
}

/// Hit most Balloons
/// Max Points on a Line

/// Space Complexity - O(n)
/// Time Complexity - O(n^2) 
int mostBalloons(int n, pair<int, int> arr[])
{
    if(n <= 1)
    {
        return 1;
    }

    int res = 0;
    for(int i=0; i<n; i++)
    {
        int x1 = arr[i].first;
        int y1 = arr[i].second;
        unordered_map<double,int> mp;
        int count = 0;
        for(int j=0; j<n; j++)
        {
            int x2 = arr[j].first;
            int y2 = arr[j].second;
            if(x1 == x2 && y1 == y2)
            {
                count++;
            }
            else
            {
                double slope = double(y2 - y1) / double(x2 - x1);
                mp[slope]++;
            }
        }
        auto it = mp.begin();
        while(it != mp.end())
        {
            res = max(res,it->second + count);
            it++;
        }
    }
    return res;
}

/// Longest Consecutive Sequence

/// Space Complexity - O(n)
/// Time Complexity - O(n) 
int Find_Longest_Conseq_Subseq(int* arr, int n)
{
    unordered_set<int> S;
    int ans = 0;

    for(int i=0; i<n; i++)
    {
        S.insert(arr[i]);
    }

    for(int i=0; i<n; i++)
    {
        if(S.find(arr[i] - 1) == S.end())
        {
            int j = arr[i];
            while(S.find(j) != S.end())
            {
                j++;
            }
            ans = max(ans, j - arr[i]);
        }
    }
    return ans;
}

/// Minimum Operations to Make the Array K Increasing

/// Space Complexity - O(n)
/// Time Complexity - O(k * nlogn) 
int kIncreasing(vector<int>& arr, int k) 
{
    int ans = arr.size();
        
    for(int i = 0; i < k; i ++) 
    {
        vector<int> tails;
        for(int j = i; j < arr.size(); j += k) 
        {
            if(tails.size() == 0 or arr[j] >= tails[tails.size() - 1]) 
            {
                tails.push_back(arr[j]);
            } 
            else 
            {
                tails[upper_bound(tails.begin(), tails.end(), arr[j]) - tails.begin()] = arr[j];
            }
        }
            ans -= tails.size();
    }

    return ans;
}

/// Right Intervals

/// Space Complexity - O(n)
/// Time Complexity - O(nlogn)
vector<int> findRightInterval(vector<vector<int>>& intervals)
{
    int n = intervals.size();
    vector<int> ans(n, -1);
    if(n == 1)
    {
        return ans;
    }
    map<int, int> mp;

    for(int i=0; i<n; i++)
    {
        mp[intervals[i][0]] = i;
    }

    for(int i=0; i<n; i++)
    {
        int end = intervals[i][1];
        auto it = mp.lower_bound(end);
        if(it != mp.end())
        {
            ans[i] = (it->second);
        }
    }
    return ans;
}

/// Remove Covered Intervals

/// Space Complexity - O(1)
/// Time Complexity - O(nlogn)
bool Compare_Sort(vector<int>& obj1, vector<int>& obj2)
{
    if(obj1[0] == obj2[0])
    {
        return (obj1[1] > obj2[1]);
    }
    return (obj1[0] < obj2[0]);
}

int removeCoveredIntervals(vector<vector<int>>& arr)
{
    sort(arr.begin(), arr.end(), Compare_Sort);

    int size = arr.size();
    int a = arr[0][0];
    int b = arr[0][1];

    int count = 0;

    for(int i=1; i<size; i++)
    {
        if(arr[i][1] <= b)
        {
            count++;
        }
        b = max(b, arr[i][1]);
    }
    return (size - count);
}

/// Tuple with Same Product

/// Space Complexity - O(n)
/// Time Complexity - O(n^2)
int tupleSameProduct(vector<int>& arr)
{
    unordered_map<int, int> mp;
    int count = 0;

    for(int i=0; i<arr.size(); i++)
    {
        for(int j=i+1; j<arr.size(); j++)
        {
            mp[arr[i] * arr[j]]++;
        }
    }

    for(auto x : mp)
    {
        if(x.second > 1)
        {
            int n = x.second;
            count += (n - 1) * (n) * 4;
        }
    }
    return count;
}

/// Count Good Meals

/// Space Complexity - O(n)
/// Time Complexity - O(n * 21)
int mod = 1e9 + 7;    
int countPairs(vector<int>& arr) 
{
    long long count = 0;
    vector<long long> temp;
    temp.push_back(1);
    for(int i=1; i<=21; i++)
    {
        temp.push_back(1<<i);
    }
    
    unordered_map<long long, long long> mp;
    for(int ele : arr)
    {
        for(long long pow_val : temp)
        {
            if(mp.find(pow_val - ele) != mp.end())
            {
                count += mp[pow_val - ele] % mod;
            }
        }
        mp[ele]++;
    }
    return count % mod;
}

/// Quick Sort

/// Space Complexity - O(1)
/// Time Complexity - O(nlogn)
int partition(vector<int>& arr, int low, int high) 
{
    int pivot = arr[high];  // pick the last element as pivot
    int smallIndex = low;   // place for smaller elements

    for (int j = low; j < high; j++) 
    {
        if (arr[j] < pivot) 
        {
            swap(arr[j], arr[smallIndex]);
            smallIndex++;
        }
    }

    // put pivot in its correct position
    swap(arr[smallIndex], arr[high]);
    return smallIndex;
}

// Recursive QuickSort
void quickSort(vector<int>& arr, int low, int high) 
{
    if (low < high) {
        int pivotIndex = partition(arr, low, high);
        quickSort(arr, low, pivotIndex - 1);   // sort left part
        quickSort(arr, pivotIndex + 1, high); // sort right part
    }
}

/// Swap Pair To Make Sum Of Both Arrays Equal

/// Space Complexity - O(1)
/// Time Complexity - O(n)
int findSwapValues(int arr1[], int n, int arr2[], int m)
{
    unordered_map<int,int> mp;

    int sum1 = 0;
    int sum2 = 0;
    for(int i=0; i<n; i++)
    {
        sum1 = sum1 + arr1[i];
    }
    for(int i=0; i<m; i++)
    {
        sum2 = sum2 + arr2[i];
        mp[2 * arr2[i]]++;
    }

    for(int i=0; i<n; i++)
    {
        int b = (sum2 - sum1) + 2 * arr1[i];
        if(mp.find(b) != mp.end())
        {
            return 1;
        }
    }
    return -1;
}

/// Count Sorting 

/// Space Complexity - O(k)
/// Time Complexity - O(n + k) where k is range of elements
vector<int> Count_Sorting(vector<int>& arr)
{
    int maxele = *max_element(arr.begin(), arr.end());
    int minele = *min_element(arr.begin(), arr.end());
    
    int size = maxele - minele + 1;
    vector<int> freq(size, 0);
    for(int i=0; i<arr.size(); i++)
    {
        freq[arr[i] - minele]++;
    }
    for(int i=1; i<size; i++)
    {
        freq[i] = freq[i - 1] + freq[i];
    }
    for(int i=0; i<size; i++)
    {
        freq[i] = freq[i] - 1;
    }
    vector<int> ans(arr.size(), 0);
    for(int i=arr.size()-1; i>=0; i--)
    {
        int pos = freq[arr[i] - minele];
        ans[pos] = arr[i];
        freq[arr[i] - minele]--;
    }
    return ans;
}

/// Radix Sorting

/// Space Complexity - O(k)
/// Time Complexity - O(d(n + k)) where k is range of elements & d = power of exponent
void Radix_Sorting_Helper(vector<int>& arr, int exp)
{
    vector<int> freq(10, 0);
    for(int i=0; i<arr.size(); i++)
    {
        int j = (arr[i] / exp) % 10;
        freq[j]++;
    }
    for(int i=1; i<10; i++)
    {
        freq[i] = freq[i - 1] + freq[i];
    }
    for(int i=0; i<10; i++)
    {
        freq[i] = freq[i] - 1;
    }
    vector<int> temp(arr.size(), 0);
    
    for(int i=arr.size()-1; i>=0; i--)
    {
        int num = (arr[i] / exp) % 10;
        int pos = freq[num];
        temp[pos] = arr[i];
        freq[(arr[i] / exp) % 10]--;
    }
    arr = temp;
}

vector<int> Radix_Sorting(vector<int>& arr)
{
    int maxele = *max_element(arr.begin(), arr.end());
    int exp = 1;
    while(maxele <= exp)
    {
        Radix_Sorting_Helper(arr, exp);
        exp = exp * 10;
    }
    return arr;
}

/// Wiggle Sort 2

/// Space Complexity - O(n)
/// Time Complexity - O(nlogn) 
void wiggleSort(vector<int>& arr)
{
    int n = arr.size();
    vector<int> temp = arr;
    sort(temp.begin(), temp.end());
    int idx = n - 1;
    for(int i=1; i<n; i+=2)
    {
        arr[i] = temp[idx];
        idx--;
    }
    for(int i=0; i<n; i+=2)
    {
        arr[i] = temp[idx];
        idx--;
    }
}

/// Minimum Moves to Equal Array Elements II

/// Space Complexity - O(1)
/// Time Complexity - O(nlogn) 
int minMoves2(vector<int>& arr)
{
    sort(arr.begin(),arr.end());
    int l = 0;
    int h = arr.size() - 1;
    int ans = 0;
    while(l <= h)
    {
        ans += abs(arr[h] - arr[l]);
        l++;
        h--;
    }
    return ans;
}


/// Pancake Sorting

/// Space Complexity - O(n)
/// Time Complexity - O(n^2) 
void Reverse_Sub_Array(vector<int>& arr, int low, int high)
{
    while(low <= high)
    {
        swap(arr[low], arr[high]);
        low++;
        high--;
    }
}

vector<int> pancakeSort(vector<int>& arr)
{
    vector<int> res;
    int n = arr.size();

    for(int i=n-1; i>=0; i--)
    {
        int max_idx = i;
        for(int j=i-1; j>=0; j--)
        {
            if(arr[j] > arr[max_idx])
            {
                max_idx = j;
            }
        }
        if(max_idx != i)
        {
            Reverse_Sub_Array(arr, 0, max_idx);
            res.push_back(max_idx + 1);
            Reverse_Sub_Array(arr, 0, i);
            res.push_back(i + 1);
        }
    }
    return res;
}

/// Heap Sort

/// Space Complexity - O(n) 
/// Time Complexity - O(nlogn)
vector<int> arr;
void Insert_Into_Heap(int val)
{
    arr.push_back(val);
    int child = arr.size() - 1;
    int parent = (child - 1) / 2;
    while(parent >= 0)
    {
        if(arr[parent] < arr[child])
        {
            swap(arr[parent], arr[child]);
            child = parent;
            parent = (child - 1) / 2;
        }
    }
}

void heapify(vector<int>& arr, int n, int i) 
{
    int largest = i;           
    int left = 2 * i + 1;      
    int right = 2 * i + 2;

    if(left < n && arr[left] > arr[largest]) 
    {
        largest = left;
    }
    if(right < n && arr[right] > arr[largest]) 
    {
        largest = right;
    }

    if(largest != i) 
    {
        swap(arr[i], arr[largest]);
        heapify(arr, n, largest);
    }
}

void heapSort(vector<int>& arr) 
{
    int n = arr.size();

    for(int i=n/2-1; i>=0; i--)
    {
        heapify(arr, n, i);
    }

    for(int i=n-1; i>0; i--) 
    {
        swap(arr[0], arr[i]);
        heapify(arr, i, 0);
    }
}

/// Merge two binary Max heaps

/// Space Complexity - O(n + m) 
/// Time Complexity - O(n + m * log(n + m))
void heapify(vector<int>& v, int child)
{
    int size = v.size();
    int parent = (child - 1) / 2;
    while(parent >= 0 && v[parent] < v[child])
    {
        swap(v[parent], v[child]);
        child = parent;
        parent = (child - 1) / 2;
    }
}

vector<int> mergeHeaps(vector<int> &a, vector<int> &b, int n, int m)
{
    vector<int> v;
    for(int i=0; i<n; i++)
    {
        v.push_back(a[i]);
    }
    int idx = n - 1;
    for(int i=0; i<m; i++)
    {
        v.push_back(b[i]);
        idx++;
        heapify(v, idx);
    }
    return v;
}

/// Count Inversions (Merge Sorting)

/// Space Complexity - O(n)
/// Time Complexity - O(nlogn)
int Merge_Sort_Array(vector<int>& arr, int low, int high, int mid) 
{
    int count = 0;
    vector<int> temp_arr; 
    int i = low;          
    int j = mid + 1;      

    while (i <= mid && j <= high) 
    {
        if (arr[i] <= arr[j]) 
        {
            temp_arr.push_back(arr[i]);
            i++;
        } 
        else 
        {
            temp_arr.push_back(arr[j]);
            count += (mid - i + 1);
            j++;
        }
    }

    while (i <= mid) 
    {
        temp_arr.push_back(arr[i]);
        i++;
    }

    while (j <= high) 
    {
        temp_arr.push_back(arr[j]);
        j++;
    }

    int k = 0;
    for (int i = low; i <= high; i++) 
    {
        arr[i] = temp_arr[k];
        k++;
    }
    return count;
}

int Merge_Sort(vector<int>& arr, int low, int high)
{
    int count = 0;
    if(low >= high)
    {
        return count;
    }
    int mid = (low + high) / 2;
    count += Merge_Sort(arr, low, mid);  
    count += Merge_Sort(arr, mid + 1, high); 
    count += Merge_Sort_Array(arr, low, high, mid); 
}

/// Count Smaller elements after self 

/// Space Complexity - O(n)
/// Time Complexity - O(nlogn)
void Merging(vector<pair<int,int>>& temparr, int low, int mid, int high, vector<int>& count)
{
    vector<pair<int,int>> arr;
    int i = low;
    int j = mid + 1;
    while(i <= mid && j <= high)
    {
        if(temparr[i].first <= temparr[j].first)
        {
            arr.push_back(temparr[j]);
            j++;
        }
        else
        {
            count[temparr[i].second] += (high - j + 1);
            arr.push_back(temparr[i]);
            i++;
        }
    }
    while(i <= mid)
    {
        arr.push_back(temparr[i]);
        i++;
    }
    while(j <= high)
    {
        arr.push_back(temparr[j]);
        j++;
    }
    int n = arr.size();
    for(int i=0; i<n; i++)
    {
        temparr[low + i] = arr[i];
    }
}

void Merge_Sort_Count(vector<pair<int,int>>& temparr, int low, int high, vector<int>& count)
{
    if(low < high)
    {
        int mid = (low + high)/2;
        Merge_Sort_Count(temparr, low, mid, count);
        Merge_Sort_Count(temparr, mid + 1, high, count);
        Merging(temparr, low, mid, high, count);
    }
}

vector<int> constructLowerArray(int *arr, int n)
{
    vector<pair<int,int>> temparr;
    for(int i=0; i<n; i++)
    {
        temparr.push_back(make_pair(arr[i],i));
    }
    vector<int> count(n, 0);
    Merge_Sort_Count(temparr, 0, n - 1, count);
    return count;
}

/// Reverse Pairs
/// condition arr[i] <= (2 * arr[j])

/// Space Complexity - O(n)
/// Time Complexity - O(nlogn)
int Merge(vector<int>& arr, int low, int mid, int high)
{
    int total = 0;
    int i = low;
    int j = mid + 1;

    for(int i=low; i<=mid; i++)
    {
        while(j <= high && arr[i] > (2ll * arr[j]))
        {
            j++;
        }
        total += (j - (mid + 1));
    }

    vector<int> temp;
    i = low;
    j = mid + 1;

    while(i <= mid && j <= high)
    {
        if(arr[i] <= arr[j])
        {
            temp.push_back(arr[i]);
            i++;
        }
        else
        {
            temp.push_back(arr[j]);
            j++;
        }
    }
    while(i <= mid)
    {
        temp.push_back(arr[i]);
        i++;
    }
    while(j <= high)
    {
        temp.push_back(arr[j]);
        j++;
    }

    for(int i=0; i<temp.size(); i++)
    {
        arr[low + i] = temp[i];
    }
    return total;
}

int MergeSort(vector<int>& arr, int low, int high)
{
    int count = 0;
    if(low >= high)
    {
        return count;
    }
    int mid = (low + high) / 2;
    count += MergeSort(arr, low, mid);
    count += MergeSort(arr, mid + 1, high);
    count += Merge(arr, low, mid, high);
    return count;
}

/// Largest Perimeter

/// Space Complexity - O(1)
/// Time Complexity - O(nlogn)
int largestPerimeter(vector<int>& arr)
{
    sort(arr.begin(), arr.end(), greater<int>());
    int n = arr.size();

    for(int i=0; i<n-2; i++)
    {
        if(arr[i] < arr[i + 1] + arr[i + 2])
        {
            return (arr[i] + arr[i + 1] + arr[i + 2]);
        }
    }
    return 0;
}

/// Merge Two Sorted Array Without Extra Space

/// Space Complexity - O(1)
/// Time Complexity - O(min(n, m) + nlogn + mlogm)
void merge(int arr1[], int arr2[], int n, int m)
{
    int i = 0;
    int j = 0;
    int k = n - 1;
    while(k >= 0 && j < m)
    {
        if(arr1[k] >= arr2[j])
        {
            swap(arr1[k], arr2[j]);
            k--;
            j++;
        }
        else
        {
            break;
        }
    }
    sort(arr1, arr1 + n);
    sort(arr2, arr2 + m);
}

/// Merge Sort - Merge Function In-Place

/// Space Complexity - O(1)
/// Time Complexity - O(n^2)
void Merge_Function(vector<int>& arr, int si, int mid, int ei)
{
    int si1 = si;
    int si2 = mid + 1;

    while(si1 <= mid && si2 <= ei)
    {
        if(arr[si1] <= arr[si2])
        {
            si1++;
        }
        else
        {
            int value = arr[si2];
            int idx = si2;

            while(idx != si)
            {
                arr[idx] = arr[idx - 1];
                idx--;
            }
            arr[si1] = value;

            si1++;
            si2++;
            mid++;
        }
    }
}

/// Median of 2 Sorted Arrays of Different Sizes

/// Space Complexity - O(1)
/// Time Complexity - O(n + m)
double findMedianSortedArrays(vector<int>& arr1, vector<int>& arr2) 
{
    int n = arr1.size();
    int m = arr2.size();
    int i = 0;
    int j = 0;
    int ele1 = 0;
    int ele2 = 0;

    for(int count = 0; count <= (n + m) / 2; count++) 
    {
        ele2 = ele1;
        if (i != n && j != m) 
        {
            if(arr1[i] >= arr2[j])
            {
                ele1 = arr2[j++];
            } 
            else 
            {
                ele1 = arr1[i++];
            }
        } 
        else if(i < n) 
        {
            ele1 = arr1[i++];
        } 
        else 
        {
            ele1 = arr2[j++];
        }
    }

    if((n + m) % 2 == 1) 
    {
        return ele1;
            
    } 
    else 
    {
        return (ele1 + ele2) / 2.0;
    }
    return 0.0;
}

/// Space Complexity - O(1)
/// Time Complexity - O(min(logn, logm))
double MedianOfArrays(vector<int>& arr1, vector<int>& arr2)
{
    int n = arr1.size();
    int m = arr2.size();

    int low = 0;
    int high = arr1.size();

    while(low <= high)
    {
        int cut1 = (low + high) / 2;
        int cut2 = (n + m + 1) / 2 - cut1;

        int left1 = cut1 == 0 ? INT_MIN : arr1[cut1 - 1];
        int right1 = cut1 == n ? INT_MAX : arr1[cut1];

        int left2 = cut2 == 0 ? INT_MIN : arr2[cut2 - 1];
        int right2 = cut2 == m ? INT_MAX : arr2[cut2];

        if(left1 <= right2 && left2 <= right1)
        {
            if((n + m) % 2 == 0)
            {
                return (max(left1, left2) + min(right1, right2)) / 2.0;
            }
            else
            {
                return max(left1, left2);
            }
        }
        else if(left1 > right2)
        {
            high = cut1 - 1;
        }
        else
        {
            low = cut1 + 1;
        }
    }
    return 0.0;
}

/// K-th element of two sorted Arrays

/// Space Complexity - O(1)
/// Time Complexity - O(min(logn, logm))
int kthElement(int arr1[], int arr2[], int n, int m, int k)
{
    int low = max(0, k - m);
    int high = min(k, n);

    while(low <= high)
    {
        int cut1 = (low + high) / 2;
        int cut2 = k - cut1;

        int l1 = cut1 == 0 ? INT_MIN : arr1[cut1 - 1];
        int l2 = cut2 == 0 ? INT_MIN : arr2[cut2 - 1];
        int r1 = cut1 == n ? INT_MAX : arr1[cut1];
        int r2 = cut2 == m ? INT_MAX : arr2[cut2];

        if(l1 <= r2 && l2 <= r1)
        {
            return max(l1, l2);
        }
        else if(l1 > r2)
        {
            high = cut1 - 1;
        }
        else
        {
            low = cut1 + 1;
        }
    }
    return 1;
}

/// Maximum Circular Sub - Array Sum

/// Space Complexity - O(1)
/// Time Complexity - O(n)
int circularSubarraySum(vector<int>& arr)
{
    int Arrsum = 0;
    int Maxsum = INT_MIN;
    int Minsum = INT_MAX;

    int Temp_Maxsum = 0;
    int Temp_Minsum = 0;

    for(int i=0; i<arr.size(); i++)
    {
        Arrsum += arr[i];

        Temp_Maxsum += arr[i];
        Maxsum = max(Maxsum, Temp_Maxsum);
        Temp_Maxsum = Temp_Maxsum < 0 ? 0 : Temp_Maxsum;

        Temp_Minsum += arr[i];
        Minsum = min(Minsum, Temp_Minsum);
        Temp_Minsum = Temp_Minsum > 0 ? 0 : Temp_Minsum;
    }

    return max(Arrsum - Minsum, Maxsum);
}

/// Pascal's Triangle

/// Space Complexity - O(n^2)
/// Time Complexity - O(n^2)
vector<vector<int>> solve(int n)
{
    vector<vector<int>> res;

    for(int i=0; i<n; i++)
    {
        vector<int> temp(i + 1);
        res.push_back(temp);
        res[i][0] = 1;
        res[i][i] = 1;
        for(int j=1; j<i; j++)
        {
            res[i][j] = res[i - 1][j - 1] + res[i - 1][j];
        }
    }
    return res;
}

/// Print kth Row Of Pascal's Triangle

/// Space Complexity - O(k)
/// Time Complexity - O(k)
vector<int> getRow(int k)
{
    vector<int> out;
    out.push_back(1);
    if(k == 1)
    {
        return out;
    }

    int res = 1;
    for(int i=0; i<k; i++)
    {
        res *= (k - i);
        res /= (i + 1);
        out.push_back(res);
    }
    return out;
}

/// Town Judge

/// Space Complexity - O(n)
/// Time Complexity - O(n)
int findJudge(int n, vector<vector<int>>& trust)
{
    ///1st  value of pair denotes how many he trusts
    ///2nd value of pair denotes how many trusts him
    vector<pair<int,int>> arr(n + 1, {0, 0});
    for(int i=0; i<trust.size(); i++)
    {
        arr[trust[i][0]].first +=1;
        arr[trust[i][1]].second +=1;
    }

    for(int i=1; i<=n; i++)
    {
         if(arr[i].first == 0 && arr[i].second == n - 1)
         {
             return i;
         }
    }
    return -1;
}

/// Video Stitching

/// Space Complexity - O(n)
/// Time Complexity - O(nlogn)
int videoStitching(vector<vector<int>>& clips, int time) 
{
    sort(clips.begin(), clips.end());
    int i = 0;
    int start = 0;
    int count = 0;

    while(start < time)
    {
        int MaxReach = INT_MIN;
        while(i < clips.size())
        {
            if(start < clips[i][0])
            {
                break;
            }
            MaxReach = max(MaxReach, clips[i][1]);
            i++;
        }
        if(MaxReach < start)
        {
            return -1;
        }
        count++;
        start = MaxReach;
    }
    return count;
}

/// Water the plants

/// Space Complexity - O(n)
/// Time Complexity - O(nlogn)
int min_sprinklers(int arr[], int n)
{
    vector<pair<int,int>> range;
    for(int i=0;i<n;i++)
    {
        if(arr[i] != -1)
        {
            int min_range = max(0, i - arr[i]);
            int max_range = min(n - 1, i + arr[i]);
            range.push_back(make_pair(min_range, max_range));
        }
    }
    sort(range.begin(), range.end());

    int start = 0;
    int idx = 0;
    int taps = 0;
    while(start < n)
    {
        int max_range = INT_MIN;
        while(idx < range.size())
        {
            if(start < range[idx].first)
            {
                break;
            }
            max_range = max(max_range, range[idx].second);
            idx++;
        }
        if(max_range < start)
        {
            return -1;
        }
        taps++;
        start = max_range + 1;
    }
    return taps;
}

/// Max sum sub - array by removing at most one element

/// Space Complexity - O(n)
/// Time Complexity - O(n)
int maxSumSubarray(vector<int> arr, int n)
{
    int left[n];
    int right[n];

    left[0] = arr[0];
    int Max_So_Far = arr[0];
    for(int i=1; i<n; i++)
    {
        left[i] = max(arr[i], left[i - 1] + arr[i]);
        Max_So_Far = max(Max_So_Far, left[i]);
    }
    
    int sum = Max_So_Far;

    right[n - 1] = arr[n - 1];
    Max_So_Far = right[n - 1];
    for(int i=n-2; i>=0; i--)
    {
        right[i] = max(arr[i], right[i + 1] + arr[i]);
        Max_So_Far = max(Max_So_Far, right[i]);
    }

    sum = max(sum, Max_So_Far);
    
    for(int i=1; i<n-1; i++)
    {
        sum = max(sum, max(left[i - 1], 0) + max(right[i + 1], 0));
    }
    if(sum == 0)
    {
        return *max_element(arr.begin(), arr.end());
    }
    return sum;
}

/// Task Scheduler

/// Space Complexity - O(n)
/// Time Complexity - O(n) 
int leastInterval(vector<char>& task, int n)
{
    unordered_map<char, int> mp;
    int max_freq = 0;

    for(int i=0; i<task.size(); i++)
    {
        mp[task[i]]++;
        max_freq = max(max_freq, mp[task[i]]);
    }

    int ans = (max_freq - 1) * (n + 1);

    auto it = mp.begin();
    while(it != mp.end())
    {
        if(it->second == max_freq)
        {
            ans++;
        }
        it++;
    }
    int size = task.size();
    int res = max(ans, size);
    return res;
}

/// Task Scheduler II

/// Space Complexity - O(n)
/// Time Complexity - O(n) 
long long taskSchedulerII(vector<int>& tasks, int space)
{
    int n = tasks.size();
    unordered_map<long long, long long>mp;
    long long days = 0;

    for(int i=0; i<n; i++)
    {
        if(mp.find(tasks[i]) == mp.end())
        {
            days++;
            mp[tasks[i]] = days;
        }
        else if(days - mp[tasks[i]] > space)
        {
            days++;
            mp[tasks[i]] = days;
        }
        else
        {
            days = (space + mp[tasks[i]] + 1);
            mp[tasks[i]] = days;
        }
    }
    return days;
}

/// Maximum Product Sub - Array

/// Space Complexity - O(1)
/// Time Complexity - O(n)
int maxProduct(vector<int> arr, int n)
{
    int ans = INT_MIN;
    int pro = 1;
    for(int i=0; i<n; i++)
    {
        pro = pro * arr[i];
        ans = max(ans, pro);
        if(pro == 0)
        {
            pro = 1;
        }
    }
    pro = 1;
    for(int i=n-1; i>=0; i--)
    {
        pro = pro * arr[i];
        ans = max(ans, pro);
        if(pro == 0)
        {
            pro = 1;
        }
    }
    return ans;
}

/// Remove Colored Pieces if Both Neighbors are the Same Color

/// Space Complexity - O(1)
/// Time Complexity - O(n)
bool winnerOfGame(string s) 
{    
    int alice = 0;
    int bob = 0;
        
    for(int i=1; i<s.size()-1; i++)
    {
        if(s[i - 1] == s[i] && s[i] == s[i + 1])
        {
            if(s[i] == 'A')
            {
                alice++;
            }
            else
            {
                bob++;
            }
		}
    }   
                    
     return alice > bob;
}

/// New 21 Game

/// Space Complexity - O(n)
/// Time Complexity - O(n) 
double new21Game(int n, int k, int maxPts) 
{
    // Edge case
    if (k == 0 || n >= k + maxPts - 1) 
    {
        return 1.0;
    }

    vector<double> dp(n + 1, 0.0);
    dp[0] = 1.0;

    double windowSum = 1.0;  // dp[0]
    double result = 0.0;

    for (int i = 1; i <= n; i++) 
    {
        dp[i] = windowSum / maxPts;

        if (i < k) 
        {
            windowSum += dp[i];   // can continue drawing
        } 
        else 
        {
            result += dp[i];      // game ends here
        }

        if (i - maxPts >= 0) 
        {
            windowSum -= dp[i - maxPts];
        }
    }

    return result;
}

/// Maximum Product of Increasing Subsequence of Size 3

/// Space Complexity - O(3)
/// Time Complexity - O(n * logn)
vector<int> maxProductSubsequence(vector<int>& arr, int n)
{
    vector<int> res(3, 0); 
    long long ans = 0;

    vector<int> right(n, 0);
    right[n - 1] = arr[n - 1];
    for(int i=n-2; i>=0; i--)
    {
        right[i] = max(arr[i], right[i + 1]);
    }

    set<int> st;
    st.insert(arr[0]);
    for(int i=1; i<n-1; i++)
    {
        auto it = st.lower_bound(arr[i]);
        if(it == st.begin())
        {
            continue;
        }
        else
        {
            it--;
            int left = *it;
            if(arr[i] < right[i + 1] && ans < (left * arr[i] * right[i + 1]))
            ans = left * arr[i] * right[i + 1];
            res[0] = left;
            res[1] = arr[i];
            res[2] = right[i + 1];
        }
        st.insert(arr[i]);
    }
    return res;
}

/// Insert Intervals 

/// Space Complexity - O(1)
/// Time Complexity - O(n)
vector<pair<int,int>> Insert_And_Merge_Interval(vector<pair<int,int>>& arr, pair<int,int> newPair)
{
    vector<pair<int,int>> res;

    int start = newPair.first;
    int end = newPair.second;
    bool check = false;

    for(int i=0; i<arr.size(); i++)
    {
        if(arr[i].second < start)
        {
            res.push_back(arr[i]);
        }
        else if(arr[i].first > end)
        {
            if(check == false)
            {
                res.push_back(make_pair(start, end));
            }
            res.push_back(arr[i]);
            check = true;
        }
        else
        {
            start = min(start, arr[i].first);
            end = max(end, arr[i].second);
        }
    }
    if(check == false)
    {
        res.push_back(make_pair(start, end));
    }
    return res;
}

/// Maximum Fruits Harvested After at Most K Steps

/// Space Complexity - O(1)
/// Time Complexity - O(logn)
bool canReach(vector<vector<int>>& fruits, int left, int right, int startPos, int k) 
{
    int leftPos = fruits[left][0];
    int rightPos = fruits[right][0];

    int minSteps = min(abs(startPos - leftPos) + (rightPos - leftPos), abs(startPos - rightPos) + (rightPos - leftPos));

    return minSteps <= k;
}
    
int maxTotalFruits(vector<vector<int>>& fruits, int startPos, int k) 
{
    int n = fruits.size();

    int left = 0;
    int right = 0;
    int currFruits = 0;
    int maxFruits = 0;

    while (right < n) 
    {
        currFruits += fruits[right][1];

        while (left <= right && !canReach(fruits, left, right, startPos, k)) 
        {
            currFruits -= fruits[left][1];
            left++; 
        }

        maxFruits = max(maxFruits, currFruits); 
        right++; 
    }

    return maxFruits;
}

/// Find Common Element In 3 Sorted Array

/// Space Complexity - O(n)
/// Time Complexity - O(n1 + n2 + n3) 
vector<int> findCommon(int* arr1, int* arr2, int* arr3, int n1, int n2, int n3)
{
    int i = 0;
    int j = 0;
    int k = 0;
    vector<int> res;

    while(i < n1 && j < n2 && k < n3)
    {
        if(arr1[i] == arr2[j] && arr2[j] == arr3[k])
        {
            res.push_back(arr1[i]);
            i++;
            j++;
            k++;
        }

        else if(arr1[i] < arr2[j])
        {
            i++;
        }
        else if(arr2[j] < arr3[k])
        {
            j++;
        }
        else
        {
            k++;
        }
    }
}

/// Next Permutation

/// Space Complexity - O(1)
/// Time Complexity - O(n)
vector<int> nextPermutation(int n, vector<int> arr)
{
    int idx = -1;
    for(int i=n-2; i>=0; i--)
    {
        if(arr[i] < arr[i + 1])
        {
            idx = i;
            break;
        }
    }
    int j = idx + 1;
    if(idx == -1)
    {
        reverse(arr.begin(),arr.end());
        return arr;
    }
    else
    {
        for(int i=idx+2; i<n; i++)
        {
            if(arr[idx] < arr[i] && arr[j] > arr[i])
            {
                j = i;
            }
        }
    }
    swap(arr[idx], arr[j]);
    j = idx + 1;
    reverse(arr.begin() + j, arr.end());
    return arr;
}

/// Maximum Swap

/// Space Complexity - O(1)
/// Time Complexity - O(n)
int maximumSwap(int num)
{
    string str = to_string(num);
    int L_idx = 0;
    int R_idx = 0;
    int max_idx = str.size() - 1;

    for(int i=str.size()-1; i>=0; i--)
    {
        if(str[i] > str[max_idx])
        {
            max_idx = i;
        }
        else if(str[i] < str[max_idx])
        {
            L_idx = i;
            R_idx = max_idx;
        }
    }
    swap(str[L_idx], str[R_idx]);
    return stoi(str);
}

/// Factorials Of Large Numbers

/// Space Complexity - O(d) where d = number of digits
/// Time Complexity - O(n * d^2)
void Multiply_Number(int x, vector<int>& arr)
{
    int carry = 0;
    for(int i=0; i<arr.size(); i++)
    {
       int product = x * arr[i] + carry;
       arr[i] = product % 10;
       carry = product / 10;
    }
    while(carry != 0)
    {
        arr.push_back(carry % 10);
        carry = carry / 10;
    }
}

vector<int> factorial(int n)
{
    vector<int> arr;
    arr.push_back(1);
    for(int i=2; i<=n; i++)
    {
        Multiply_Number(i, arr);
    }
    vector<int> output;
    for(int i=arr.size()-1; i>=0; i--)
    {
       output.push_back(arr[i]);
    }
    return output;
}

/// Maximum Number of Events That Can Be Attended

/// Space Complexity - O(n)
/// Time Complexity - O(nlogn)
bool compare_end_time(vector<int>& obj1, vector<int>& obj2)
{
    return (obj1[1] < obj2[1]);
}

int maxEvents(vector<vector<int>>& events)
{
    int count = 0;
    int max_days;
    for(auto x : events)
    {
        max_days = max(max_days, x[1]);
    }

    set<int> st;
    for(int i=1; i<=max_days; i++)
    {
        st.insert(i);
    }

    sort(events.begin(), events.end(), compare_end_time);

    for(auto x : events)
    {
        auto it = st.lower_bound(x[0]);
        if(it == st.end() || *it > x[1])
        {
            continue;
        }
        else
        {
            count++;
            st.erase(*it);
        }
    }
    return count;
}

/// K closest elements

/// Space Complexity - O(k)
/// Time Complexity - O(n/2)
vector<int> printKClosest(vector<int> arr, int n, int k, int x)
{
    int left = 0;
    int right = n - 1;
    vector<int> v;
    int j = lower_bound(arr.begin(), arr.end(), x) - arr.begin();
    if(arr[j] == x)
    {
        left = j - 1;
        right = j + 1;
    }
    else
    {
        left = j - 1;
        right = j;
    }
    int count = 0;
    while(left >= 0 && right < n && count != k)
    {
        if(x - arr[left] < arr[right] - x)
        {
            v.push_back(arr[left]);
            left--;
        }
        else
        {
            v.push_back(arr[right]);
            right++;
        }
        count++;
    }
    if(count != k)
    {
        while(right < n && count != k)
        {
            v.push_back(arr[right]);
            right++;
            count++;
        }
        while(left >= 0 && count != k)
        {
            v.push_back(arr[left]);
            left--;
            count++;
        }
    }
    return v;
}

/// Distance Between Bus Stops

/// Space Complexity - O(1)
/// Time Complexity - O(n)
int distanceBetweenBusStops(vector<int>& dist, int si, int ei)
{
    int n = dist.size();
    int sum = 0;
    for(int i=0; i<n; i++)
    {
        sum += dist[i];
    }
    int c_sum =0;
    int a_sum = 0;
    if(si < ei)
    {
        for(int i=si; i<ei; i++)
        {
            c_sum += dist[i];
        }
        a_sum = sum - c_sum;
        return min(c_sum , a_sum);
    }
    else
    {
        for(int i=si-1; i>=ei; i--)
        {
            a_sum += dist[i];
        }
        c_sum = sum - a_sum;
        return min(c_sum, a_sum);
    }
}

/// Maximum Tip Calculator

/// Space Complexity - O(n) 
/// Time Complexity - O(nlogn)
int maxTip(int* arr1, int* arr2, int n, int x, int y)
{
    int sum = 0;
    vector<pair<int,int>> arr;

    for(int i=0; i<n; i++)
    {
        arr.push_back(make_pair(abs(arr1[i] - arr2[i]), i));
    }
    sort(arr.begin(), arr.end());

    for(int i=n-1; i>=0; i--)
    {
        int j = arr[i].second;
        if(arr1[j] > arr2[j])
        {
            if(x > 0)
            {
                sum = sum + arr1[j];
                x--;
            }
            else
            {
               sum = sum + arr2[j];
               y--;
            }
        }
        else
        {
            if(y > 0)
            {
                sum = sum + arr2[j];
                y--;
            }
            else
            {
               sum = sum + arr1[j];
               x--;
            }
        }
    }
    return sum;
}

/// Reach end of array with maximum score

/// Space Complexity - O(1)
/// Time Complexity - O(n)
long long findMaximumScore(vector<int>& arr) 
{
    long long ans = 0;
    int j = 0;

    for(int i=1; i<arr.size(); i++)
    {
        if(arr[i] >= arr[j])
        {
            ans += 1ll * (i - j) * arr[j];
            j = i;
        }
        else if(i == arr.size() - 1)
        {
            ans += 1ll * (i - j) * arr[j];
        }
    }
    return ans;
}

/// Jump Game I

/// Space Complexity - O(n)
/// Time Complexity - O(n^2) 
bool Can_Jump_Helper(vector<int>& arr, int idx, vector<int>&dp)
{
    if(idx == arr.size() - 1)
    {
        return true;
    }
    if(idx >= arr.size() || arr[idx] == 0)
    {
        return false;
    }
    if(dp[idx] != -1)
    {
        return dp[idx];
    }

    for(int i=1; i<=arr[idx]; i++)
    {
        if(Can_Jump_Helper(arr, idx + i, dp) == true)
        {
            dp[idx] = true;
            return true;
        }
    }
    return dp[idx] = false;
}

/// Space Complexity - O(1)
/// Time Complexity - O(n) 
bool canJump(vector<int>& arr)
{
    int reach_max = 0;
    for(int i=0; i<arr.size(); i++)
    {
        if(reach_max < i)
        {
            return false;
        }
        reach_max = max(reach_max, arr[i] + i);
    }
    return true;
}

/// Jump Game II

/// Space Complexity - O(1)
/// Time Complexity - O(n^2) 
int Get_Minimum_Steps(int n, int* arr)
{
    vector<int> dp(n, INT_MAX);

    dp[0] = 0;
    for(int i=1; i<n; i++)
    {
        int steps = INT_MAX;
        for(int j=0; j<i; j++)
        {
            if(dp[j] != INT_MAX && (arr[j] >= (i - j)))
            {
                steps = min(steps, dp[j] + 1);
            }
        }
        dp[i] = min(dp[i], steps);
    }
    return dp[n - 1];
}

/// Space Complexity - O(1)
/// Time Complexity - O(n) 
int jump(vector<int>& arr)
{
    int n = arr.size();
    int farthest = 0;
    int curr = 0;
    int jumps = 0;
    for(int i=0; i<n-1; i++)
    {
        farthest = max(farthest, arr[i] + i);
        if(curr == i)
        {
            jumps++;
            curr = farthest;
        }
    }
    return jumps;
}

/// Jump Game III

/// Space Complexity - O(n)
/// Time Complexity - O(n) 
bool canReach(vector<int>& arr, int si)
{
    int n = arr.size();
    vector<bool> visit(n, false);
    queue<int> q;
    q.push(si);
    visit[si] = true;

    while(q.size() != 0)
    {
        int idx = q.front();
        q.pop();
        if(arr[idx] == 0)
        {
            return true;
        }
        int L_idx = idx - arr[idx];
        int R_idx = idx + arr[idx];
        if(L_idx >= 0 && visit[L_idx] == false)
        {
            visit[L_idx] = true;
            q.push(L_idx);
        }
        if(R_idx < n && visit[R_idx] == false)
        {
            visit[R_idx] = true;
            q.push(R_idx);
        }
    }
    return false;
}

/// Jump Game IV

/// Space Complexity - O(n)
/// Time Complexity - O(n) 
int minJumps(vector<int>& arr)
{
    int n = arr.size();
    unordered_map<int, vector<int>> mp;

    for(int i=0; i<n; i++)
    {
        mp[arr[i]].push_back(i);
    }
    vector<bool> visited(n, false);
    visited[0] = true;
    queue<int> q;
    q.push(0);
    int steps = 0;
    while(q.size() != 0)
    {
        int size = q.size();
        for(int i=0; i<size; i++)
        {
            int curr = q.front();
            q.pop();
            if (curr == n - 1)
            {
                return steps;
            }
            if(curr + 1 < n && visited[curr + 1] == false)
            {
                visited[curr + 1] = true;
                q.push(curr + 1);
            }
            if(curr - 1 >= 0 && visited[curr - 1] == false)
            {
                visited[curr - 1] = true;
                q.push(curr - 1);
            }
            for(auto next_idx : mp[arr[curr]])
            {
                if(visited[next_idx] == false)
                {
                    visited[next_idx] = true;
                    q.push(next_idx);
                }
            }
            mp[arr[curr]].clear();
        }
        steps++;
    }
    return -1;
}

/// Jump Game V

/// Space Complexity - O(n)
/// Time Complexity - O(n * d) 
int Max_Jump_Helper(int i, int n, vector<int>& arr, int d, vector<int>& dp) 
{
    if(dp[i] != -1)
    {
        return dp[i];
    }
    int left = 0;
    int right = 0;

    for(int l=i-1; l>=max(0,i-d); l--) 
    {
        if(arr[i] <= arr[l])
        { 
            break;
        }
        left = max(left, Max_Jump_Helper(l, n, arr, d, dp));
    }

    for(int r=i+1; r<min(n,i+d+1); r++)
    {
        if(arr[i] <= arr[r])
        { 
            break;
        }
        right = max(right, Max_Jump_Helper(r, n, arr, d, dp));
    }
    return dp[i] = 1 + max(left, right);
}

int maxJumps(vector<int>& arr, int d)
{
    int n = arr.size();
    int ans = 0;
    vector<int> dp(n, -1);

    for(int i=0; i<n; i++)
    {
        ans = max(ans, Max_Jump_Helper(i, n, arr, d, dp));
    }
    return ans;
}

/// Jump Game VI

/// Space Complexity - O(n)
/// Time Complexity - O(nlogk) 
int maxResult(vector<int>& arr, int k)
{
    vector<int> dp(arr.size(), INT_MIN);
    multiset<int> st;
    st.insert(arr[0]);
    dp[0] = arr[0];
    for(int i=1; i<arr.size(); i++)
    {
        if(i > k)
        {
            st.erase(st.find(dp[i - k - 1]));
        }
        auto it = st.rbegin();
        dp[i] = arr[i] + *it;
        st.insert(dp[i]);
    }
    return dp[arr.size() - 1];
}

/// Space Complexity - O(n)
/// Time Complexity - O(n) 
int maxResult(vector<int>& arr, int k)
{
    deque<int> dq;
    dq.push_back(0);

    for(int i=1; i<arr.size(); i++)
    {
        while(dq.size() != 0 && i - k > dq.front())
        {
            dq.pop_front();
        }

        arr[i] += arr[dq.front()];

        while(dq.size() != 0 && arr[dq.back()] <= arr[i])
        {
           dq.pop_back();
        }
        dq.push_back(i);

    }
    return arr[arr.size() - 1];
}

/// Jump Game VII

/// Space Complexity - O(n)
/// Time Complexity - O(n) 
bool canReach(string s, int minJump, int maxJump) {
    int n = s.size();
    if (s[n - 1] == '1') return false;

    queue<int> q;
    q.push(0);             // start from index 0
    int farthest = 0;      // track how far we've already explored

    while (!q.empty()) {
        int i = q.front();
        q.pop();

        // Explore from i to next possible range
        int start = max(i + minJump, farthest + 1);
        int end = min(i + maxJump, n - 1);

        for (int j = start; j <= end; j++) {
            if (s[j] == '0') {
                if (j == n - 1) return true; // reached last index
                q.push(j);
            }
        }

        farthest = end; // mark all indices ≤ end as processed
    }

    return false;
}  

bool canReach(string str, int minJump, int maxJump)
{
    vector<bool> dp(str.size(), false);
    dp[0] = true;
    int reachable = 0;
    for(int i=1; i<str.size(); i++)
    {
        if(i >= minJump)
        {
            reachable += (dp[i - minJump] == true ? 1 : 0);
        }
        if(i > maxJump)
        {
            reachable -= (dp[i - maxJump - 1] == true ? 1 : 0);
        }
        if(reachable > 0 && str[i] == '0')
        {
            dp[i] = true;
        }
    }
    return dp[str.size() - 1];
}

/// Flip String to Monotone Increasing

/// Space Complexity - O(1)
/// Time Complexity - O(n) 
int minFlipsMonoIncr(string str)
{
    int flip = 0;
    int ones = 0;
    int n = str.size();

    for(int i=0; i<n; i++)
    {
        if(str[i] == '1')
        {
            ones++;
        }
        else if(str[i] == '0')
        {
            flip++;
        }
        flip = min(ones,flip);
    }
    return flip;
}

/// Minimum Domino Rotations For Equal Row

/// Space Complexity - O(1)
/// Time Complexity - O(n) 
int Swapping_For_Top_Array(vector<int>& tops, vector<int>& bottoms, int target)
{
    int n = tops.size();
    int count = 0;
    for(int i=0; i<n; i++)
    {
        if(tops[i] == target)
        {
            continue;
        }
        else if(bottoms[i] == target)
        {
            count++;
        }
        else
        {
            count = INT_MAX;
            break;
        }
    }
    return count;
}

int Swapping_For_Bottom_Array(vector<int>& tops, vector<int>& bottoms, int target)
{
    int n = bottoms.size();
    int count = 0;
    for(int i=0; i<n; i++)
    {
        if(bottoms[i] == target)
        {
            continue;
        }
        else if(tops[i] == target)
        {
            count++;
        }
        else
        {
            count = INT_MAX;
            break;
        }
    }
    return count;
}

int minDominoRotations(vector<int>& tops, vector<int>& bottoms)
{
    int res = INT_MAX;
    res = min(res, Swapping_For_Top_Array(tops, bottoms, tops[0]));
    res = min(res, Swapping_For_Bottom_Array(tops, bottoms, bottoms[0]));

    res = min(res, Swapping_For_Top_Array(tops, bottoms, bottoms[0]));
    res = min(res, Swapping_For_Bottom_Array(tops, bottoms, tops[0]));

    if(res == INT_MAX)
    {
        return -1;
    }
    return res;
}

/// Time Based Key-Value Store

/// Space Complexity - O(Q)
/// Time Complexity - O(QlogQ) where Q = Number of queries
class TimeMap
{
    public:
    unordered_map<string, vector<pair<string, int>>> mp;

    TimeMap()
    {
        mp.clear();
    }

    void set(string key, string value, int timestamp)
    {
       mp[key].push_back({value, timestamp});
    }

    string get(string key, int timestamp)
    {
        int low = 0;
        int high = mp[key].size() - 1;
        string res = "";

        while(low <= high)
        {
            int mid = (low + high) / 2;

            if(mp[key][mid].second <= timestamp)
            {
                res = mp[key][mid].first;
                low = mid + 1;
            }
            else if(mp[key][mid].second > timestamp)
            {
                high = mid - 1;
            }
        }
        return res;
    }
};

/// Implement Router
class Router 
{
    public: 
    
    unordered_map<int, vector<int>> timestamps; 
    map<vector<int>, int> uniquePackets; 
    queue<vector<int>> packetQueue; 
    unordered_map<int, int> processedCount;
    int maxSize = 0;

    Router(int memoryLimit) 
    { 
        maxSize = memoryLimit; 
    }

    bool addPacket(int source, int destination, int timestamp) 
    {
        vector<int> packet = {source, destination, timestamp};
        
        if (uniquePackets.count(packet))
        {
            return false;
        }
            
        if (packetQueue.size() == maxSize) 
        {
            forwardPacket();  
        }

        packetQueue.push(packet);
        uniquePackets[packet]++;
        timestamps[destination].push_back(timestamp);

        return true;
    }

    vector<int> forwardPacket() 
    {
        if(packetQueue.empty()) return {};

        vector<int> res = packetQueue.front();
        packetQueue.pop();

        uniquePackets.erase(res);

        int destination = res[1];
        processedCount[destination] += 1;

        return res;
    }

    int getCount(int destination, int startTime, int endTime) 
    {
        auto it = timestamps.find(destination);
        if (it == timestamps.end()) {
            return 0;
        }
        const vector<int>& destTimestamps = it->second;

        int alreadyForwarded = 0;
        auto itProcessed = processedCount.find(destination);
        if (itProcessed != processedCount.end()) {
            alreadyForwarded = itProcessed->second;
        }

        auto right = lower_bound(destTimestamps.begin() + alreadyForwarded, destTimestamps.end(), startTime);
        auto left = upper_bound(destTimestamps.begin() + alreadyForwarded, destTimestamps.end(), endTime);
        return int(left - right);
    }
};

/// My Calender 1

/// Space Complexity - O(Q * 2) Q = number of queries
/// Time Complexity - O(Qlogn) 
class MyCalendar
{
    public:
    map<int,int> mp;

    MyCalendar()
    {
        mp.clear();
    }

    bool book(int start, int end)
    {
        mp[start]++;
        mp[end]--;
        int sum = 0;
        for(auto it = mp.begin(); it != mp.end(); it++)
        {
            sum += it->second;
            if(sum >= 2)
            {
                mp[start]--;
                mp[end]++;
                return false;
            }
        }
        return true;
    }
};

/// My Calendar II

/// Space Complexity - O(Q) Q = number of queries
/// Time Complexity - O(Q * Q) 
class MyCalendarTwo
{
    public:
    vector<pair<int,int>> event;
    vector<pair<int,int>> double_book;

    MyCalendarTwo()
    {
        event.clear();
        double_book.clear();
    }

    bool book(int start, int end)
    {
        for(pair<int,int> obj : double_book)
        {
            if(max(start, obj.first) < min(end, obj.second))
            {
                return false;
            }
        }

        for(pair<int,int> obj : event)
        {
            if(max(start, obj.first) < min(end, obj.second))
            {
                double_book.push_back(make_pair(max(start, obj.first), min(end, obj.second)));
            }
        }
        event.push_back(make_pair(start, end));
        return true;
    }
};

/// Design Twitter

/// Space Complexity - O(n)
/// Time Complexity - O(n) 
class Twitter
{
    public:
    unordered_map<int, unordered_set<int>> mp;
    vector<pair<int,int>> post;

    Twitter()
    {
        mp.clear();
    }

    void postTweet(int userId, int tweetId)
    {
        post.push_back(make_pair(userId, tweetId));
    }

    vector<int> getNewsFeed(int userId)
    {
        vector<int> ans;
        int n = post.size();
        for(int i=n-1; i>=0 && ans.size()<10; i--)
        {
            if(userId == post[i].first || mp[userId].find(post[i].first) != mp[userId].end())
            {
                ans.push_back(post[i].second);
            }
        }
        return ans;
    }

    void follow(int user_Id, int followee_Id)
    {
        mp[user_Id].insert(followee_Id);
    }

    void unfollow(int user_Id, int followee_Id)
    {
        mp[user_Id].erase(followee_Id);
    }
};

/// Design a Number Container System

/// Space Complexity - O(n) 
/// Time Complexity - O(n) 
class NumberContainers
{
    public:
    unordered_map<int, int> indexToNumber;
    unordered_map<int, set<int>> numberToIndex;

    NumberContainers()
    {
        indexToNumber.clear();
        numberToIndex.clear();
    }

    void change(int index, int number)
    {

        if (indexToNumber.find(index) == indexToNumber.end())
        {
            numberToIndex[number].insert(index);
            indexToNumber[index] = number;
        }
        else
        {
            int num = indexToNumber[index];
            numberToIndex[num].erase(index);

            if (numberToIndex[num].size() == 0)
            {
                numberToIndex.erase(num);
            }

            numberToIndex[number].insert(index);
            indexToNumber[index] = number;
        }
    }

    int find(int number)
    {
        if(numberToIndex.find(number) == numberToIndex.end())
        {
            return -1;
        }
        return *numberToIndex[number].begin();
    }
};

/// Online Election

/// Space Complexity - O(n)
/// Time Complexity - O(nlogn) 
class TopVotedCandidate
{
    public:
    vector<int> candidate;
    vector<int> time_interval;

    TopVotedCandidate(vector<int>& persons, vector<int>& times)
    {
        int n = times.size();
        candidate = vector<int>(n);
        time_interval = times;

        unordered_map<int,int> mp;
        int max_votes = INT_MIN;

        for(int i=0; i<n; i++)
        {
            mp[persons[i]]++;

            if(mp[persons[i]] >= max_votes)
            {
                max_votes = mp[persons[i]];
                candidate[i] = persons[i];
            }
            else
            {
                candidate[i] = candidate[i - 1];
            }
        }
    }

    int q(int t)
    {
        int idx = upper_bound(time_interval.begin(), time_interval.end(), t) - time_interval.begin();
        if(idx >= 1)
        {
            idx --;
        }
        return candidate[idx];
    }
};

/// All O`one Data Structure

/// Space Complexity - O(n) 
/// Time Complexity - O(n)
class AllOne
{
    public:
    unordered_map<string, int> mp;
    set<pair<int, string>> st;

    AllOne()
    {
        mp.clear();
        st.clear();
    }

    void inc(string key)
    {
        if(mp.find(key) == mp.end())
        {
            mp[key]++;
            st.insert(make_pair(1, key));
        }
        else
        {
            st.erase(make_pair(mp[key], key));
            mp[key]++;
            st.insert(make_pair(mp[key], key));
        }
    }

    void dec(string key)
    {
        if(mp[key] == 1)
        {
            mp.erase(key);
            st.erase(make_pair(1, key));
        }
        else
        {
            st.erase(make_pair(mp[key], key));
            mp[key]--;
            st.insert(make_pair(mp[key], key));
        }
    }

    string getMaxKey()
    {
        return st.size() == 0 ? "" : st.rbegin()->second;
    }

    string getMinKey()
    {
        return st.size() == 0 ? "" : st.begin()->second;
    }
};

/// Insert Delete GetRandom O(1) - Duplicates allowed

/// Space Complexity - O(n) 
/// Time Complexity - O(1)
class RandomizedCollection
{
    public:
    unordered_map<int, unordered_set<int>> mp;
    vector<int> arr;

    RandomizedCollection()
    {
        mp.clear();
    }

    bool insert(int val)
    {
        arr.push_back(val);
        mp[val].insert(arr.size() - 1);
        return mp[val].size() == 1;
    }

    bool remove(int val)
    {
        if(mp.find(val) != mp.end())
        {
            int idx = *(mp[val].begin());
            mp[val].erase(mp[val].begin());

            int last_val = arr.back();
            arr[idx] = last_val;

            mp[last_val].insert(idx);
            mp[last_val].erase(arr.size() - 1);
            arr.pop_back();
            if(mp[val].size() == 0)
            {
                mp.erase(val);
            }
            return true;
        }
        return false;
    }

    int getRandom()
    {
        int rand_idx = rand() % arr.size();
        return arr[rand_idx];
    }
};

/// Design Underground System

/// Space Complexity - O(n)
/// Time Complexity - O(n) 
class UndergroundSystem
{
    public:
    unordered_map<int, pair<string, int>> mp;
    unordered_map<string, vector<int>> time;

    UndergroundSystem()
    {
        mp.clear();
        time.clear();
    }

    void checkIn(int id, string stationName, int t)
    {
        mp[id] = {stationName, t};
    }

    void checkOut(int id, string stationName, int t)
    {
        string temp = mp[id].first + "#" + stationName;
        time[temp].push_back(t - mp[id].second);
        mp.erase(id);
    }

    double getAverageTime(string startStation, string endStation)
    {
        string temp = startStation + "#" + endStation;
        int num_cust = time[temp].size();

        double sum = 0;
        if(num_cust == 0)
        {
            return sum;
        }
        for(int i=0; i<num_cust; i++)
        {
            sum += time[temp][i];
        }

        sum = (sum * 1.0) / num_cust;
        return sum;
    }
};

/// Range Sum Query - Mutable (Segment Tree)

/// Space Complexity - O(2 * n - 1) 
/// Time Complexity - O(n)
class SegmentTree
{
    private:
    vector<int> tree;
    int n;

    void buildTree(const vector<int>& nums, int treeIndex, int start, int end) 
    {
        if (start == end) 
        {
            tree[treeIndex] = nums[start];
            return;
        }
        int mid = start + (end - start) / 2;
        buildTree(nums, 2 * treeIndex + 1, start, mid);
        buildTree(nums, 2 * treeIndex + 2, mid + 1, end);
        tree[treeIndex] = tree[2 * treeIndex + 1] + tree[2 * treeIndex + 2];
    }

    void updateTree(int treeIndex, int start, int end, int arrIndex, int val) 
    {
        if (start == end) 
        {
            tree[treeIndex] = val;
            return;
        }

        int mid = (start + end) / 2;

        if (arrIndex <= mid) updateTree(2 * treeIndex + 1, start, mid, arrIndex, val);
        else updateTree(2 * treeIndex + 2, mid + 1, end, arrIndex, val);

        tree[treeIndex] = tree[2 * treeIndex + 1] + tree[2 * treeIndex + 2];
    }

    int queryTree(int treeIndex, int start, int end, int queryLeft, int queryRight) 
    {
        if (end < queryLeft || start > queryRight) return 0;
        if (queryLeft <= start && end <= queryRight) return tree[treeIndex];
        
        int mid = start + (end - start) / 2;
        int leftSum = queryTree(2 * treeIndex + 1, start, mid, queryLeft, queryRight);
        int rightSum = queryTree(2 * treeIndex + 2, mid + 1, end, queryLeft, queryRight);
        return leftSum + rightSum;
    }
};

/// Range Minimum Query

/// Space Complexity - O(2 * n - 1) 
/// Time Complexity - O(nlogn)
class SegmentTree_MinimumQuery 
{
    vector<int> tree;  
    int n;

    public:
    SegmentTree_MinimumQuery(vector<int>& arr) 
    {

        n = arr.size();
        tree.resize(4 * n);  // enough space
        buildTree(arr, 0, n - 1, 0);
    }

    void buildTree(vector<int>& arr, int start, int end, int treeIndex) 
    {
        if (start == end) 
        {
            tree[treeIndex] = arr[start];
            return;
        }
        int mid = (start + end) / 2;
        buildTree(arr, start, mid, 2 * treeIndex + 1);
        buildTree(arr, mid + 1, end, 2 * treeIndex + 2);

        // Node stores minimum of both children
        tree[treeIndex] = min(tree[2 * treeIndex + 1], tree[2 * treeIndex + 2]);
    }

    int queryTree(int treeIndex, int start, int end, int L, int R) 
    {
        // 1️⃣ No overlap
        if (end < L || start > R)
            return INT_MAX;

        // 2️⃣ Complete overlap
        if (L <= start && end <= R)
            return tree[treeIndex];

        // 3️⃣ Partial overlap
        int mid = (start + end) / 2;
        int leftMin = queryTree(2 * treeIndex + 1, start, mid, L, R);
        int rightMin = queryTree(2 * treeIndex + 2, mid + 1, end, L, R);
        return min(leftMin, rightMin);
    }

    void updateTree(int treeIndex, int start, int end, int idx, int val) 
    {
        if (start == end) {
            tree[treeIndex] = val;
            return;
        }
        int mid = (start + end) / 2;
        if (idx <= mid)
            updateTree(2 * treeIndex + 1, start, mid, idx, val);
        else
            updateTree(2 * treeIndex + 2, mid + 1, end, idx, val);

        tree[treeIndex] = min(tree[2 * treeIndex + 1], tree[2 * treeIndex + 2]);
    }
};

/// Fenwick Tree or Binary Indexed Tree (Prefix sum)

/// Space Complexity - O(2 * n - 1) 
/// Time Complexity - O(nlogn)
class FenwickTree 
{
    vector<int> CreateTree(vector<int>& arr)
    {
        int n = arr.size();
        vector<int> IndexTree(n + 1, 0);

        for(int i=1; i<=n; i++)
        {
            updateBinaryIndexedTree(IndexTree, arr[i - 1], i);
        }
        return IndexTree;
    }

    void updateBinaryIndexedTree(vector<int>& IndexTree, int val, int idx) 
    {
        while(idx < IndexTree.size())
        {
            IndexTree[idx] += val;
            idx = getNext(idx);
        }
    }

    int getSum(vector<int>& IndexTree, int idx) 
    {
        idx = idx + 1;
        int sum = 0;
        while(idx > 0)
        {
            sum += IndexTree[idx];
            idx = GetParent(idx);
        }
        return sum;
    }

    int GetParent(int idx) 
    {
        return (idx - (idx & -idx));
    }

    int getNext(int idx) 
    {
        return (idx + (idx & -idx));
    }
};

/// Delete Duplicate Folders in System

/// Space Complexity - O(n) 
/// Time Complexity - O(n)
struct TrieNode 
{
    string folder;
    bool remove;
    unordered_map<string, TrieNode*> child;

    TrieNode(string folder) {
        this->folder = folder;
        this->remove = false;
    }
};

void insertIntoTrie(TrieNode* root, vector<string>& paths) 
{
    for (string& path : paths) 
    {
        if (root->child.find(path) == root->child.end())
        {
            root->child[path] = new TrieNode(path);
        }
        root = root->child[path];
    }
}
  
string markRepeating(TrieNode* node, unordered_map<string, TrieNode*>& visited) 
{
    if (node->child.empty()) 
    {
        return "";
    }

    vector<string> serialized;

    for (auto& [name, childNode] : node->child) 
    {
        string sub = markRepeating(childNode, visited);
        serialized.push_back("[" + name + sub + "]");
    }

    sort(serialized.begin(), serialized.end()); // canonical form

    string key;
    for (string& s : serialized) 
    {
        key += s;
    }

    if (!key.empty()) 
    {
        if (visited.count(key)) 
        {
            node->remove = true;
            visited[key]->remove = true;
        } 
        else 
        {
            visited[key] = node;
        }
    }

    return key;
}

void saveValidFoldersPath(TrieNode* node, vector<string>& curr, vector<vector<string>>& res) 
{
    if (node->remove) return;

    curr.push_back(node->folder);
    res.push_back(curr);

    for (auto& [_, childNode] : node->child) {
        saveValidFoldersPath(childNode, curr, res);
    }

    curr.pop_back();
}

vector<vector<string>> deleteDuplicateFolder(vector<vector<string>>& paths) 
{
    // Step-1: Build Trie
    TrieNode* root = new TrieNode("");

    for (auto& path : paths) 
    {
        insertIntoTrie(root, path);
    }

    // Step-2: Mark duplicate subtrees
    unordered_map<string, TrieNode*> visited;
    markRepeating(root, visited);

    // Step-3: Collect valid paths
    vector<vector<string>> res;
    vector<string> currPath;

    for (auto& [_, childNode] : root->child) 
    {
        saveValidFoldersPath(childNode, currPath, res);
    }

    return res;
}

/// Count the Hidden Sequences

/// Space Complexity - O(1)
/// Time Complexity - O(n)
int numberOfArrays(vector<int>& differences, int lower, int upper) 
{
    int curr = 0;
    int minVal = 0;
    int maxVal = 0;

    for(int &d : differences) 
    {
        curr = curr + d;

        minVal = min(minVal, curr);
        maxVal = max(maxVal, curr);

        if((upper - maxVal) - (lower - minVal) + 1 <= 0) 
        {
            return 0;
        }
    }
    return (upper - maxVal) - (lower - minVal) + 1;
}

/// Meeting Rooms III

/// Space Complexity - O(n) 
/// Time Complexity - O(n * meetings.length)
int mostBooked(int n, vector<vector<int>>& meetings) {
    
    // Sort meetings by start time
    sort(meetings.begin(), meetings.end(),
        [](const vector<int>& a, const vector<int>& b) {
            return a[0] < b[0];
        });

    vector<long long> roomNextFreeTime(n, 0);
    vector<int> roomMeetingCount(n, 0);

    for (auto& meeting : meetings)
    {
        long long start = meeting[0];
        long long end = meeting[1];

        bool assigned = false;

        long long earliestFreeTime = LLONG_MAX;
        int earliestFreeRoom = 0;

        for (int room = 0; room < n; room++) 
        {
            // Room is free
            if (roomNextFreeTime[room] <= start) 
            {
                roomNextFreeTime[room] = end;
                roomMeetingCount[room]++;
                assigned = true;
                break;
            }

            // Track earliest available room
            if (roomNextFreeTime[room] < earliestFreeTime) 
            {
                earliestFreeTime = roomNextFreeTime[room];
                earliestFreeRoom = room;
            }
        }

        // No room was free → delay meeting
        if (!assigned) 
        {
            long long delay = roomNextFreeTime[earliestFreeRoom] - start;
            roomNextFreeTime[earliestFreeRoom] = end + delay;
            roomMeetingCount[earliestFreeRoom]++;
        }
    }

    // Find room with maximum meetings
    int maxMeetings = 0;
    int mostUsedRoom = 0;

    for (int i = 0; i < n; i++) 
    {
        if (roomMeetingCount[i] > maxMeetings) 
        {
            maxMeetings = roomMeetingCount[i];
            mostUsedRoom = i;
        }
    }

return mostUsedRoom;
}

/// Reschedule Meetings for Maximum Free Time I

/// Space Complexity - O(n) 
/// Time Complexity - O(n) 
int maxFreeTime(int eventTime, int k, const vector<int>& startTime, const vector<int>& endTime)
{
    int n = startTime.size();

    // Step 1: Calculate all free time gaps
    vector<int> freeGaps(n + 1);

    // Gap before the first event
    freeGaps[0] = startTime[0];

    // Gaps between consecutive events
    for (int i = 1; i < n; i++)
    {
        freeGaps[i] = startTime[i] - endTime[i - 1];
    }

    // Gap after the last event
    freeGaps[n] = eventTime - endTime[n - 1];

    // Step 2: Initialize sliding window of size k + 1
    int left = 0, right = k;
    int windowSum = 0, maxFree = 0;

    // Initial window sum
    for (int i = left; i <= right && i <= n; i++)
    {
        windowSum += freeGaps[i];
    }
    maxFree = windowSum;

    // Step 3: Slide the window across freeGaps[]
    while (right < n)
    {
        windowSum -= freeGaps[left++];
        windowSum += freeGaps[++right];
        maxFree = max(maxFree, windowSum);
    }

    return maxFree;
}

/// Reschedule Meetings for Maximum Free Time II

/// Space Complexity - O(n) 
/// Time Complexity - O(n) 
int maxFreeTime(int eventTime, const vector<int>& startTime, const vector<int>& endTime)
{
    int n = startTime.size();
    int lastEnd = 0;
    int result = 0;

    vector<int> gaps(n + 1);

    // Step 1: Calculate all gaps
    for (int i = 0; i < n; i++)
    {
        gaps[i] = startTime[i] - lastEnd;
        lastEnd = endTime[i];
    }

    gaps[n] = eventTime - lastEnd;

    int m = gaps.size();

    // Step 2: Build prefix & suffix max arrays
    vector<int> maxRightFree(m, 0);
    vector<int> maxLeftFree(m, 0);

    for (int i = m - 2; i >= 0; i--)
    {
        maxRightFree[i] = max(maxRightFree[i + 1], gaps[i + 1]);
    }

    for (int i = 1; i < m; i++)
    {
        maxLeftFree[i] = max(maxLeftFree[i - 1], gaps[i - 1]);
    }

    // Step 3: Evaluate maximum free time
    for (int i = 1; i < m; i++)
    {
        int currEventTime = endTime[i - 1] - startTime[i - 1];

        // Case 1: Move event completely out
        if (currEventTime <= max(maxLeftFree[i - 1], maxRightFree[i]))
        {
            result = max(result, gaps[i - 1] + currEventTime + gaps[i]);
        }

        // Case 2: Shift partially
        result = max(result, gaps[i - 1] + gaps[i]);
    }

    return result;
}

/// Number of sub arrays with maximum values in given range

/// Space Complexity - O(1)
/// Time Complexity - O(n)
long countSubarrays(int arr[], int n, int L, int R)
{
    int count = 0;
    int si = 0;
    int previous = 0;
    for(int ei=0; ei<n; ei++)
    {
        if(arr[ei] > R)
        {
            si = ei + 1;
            previous = 0;
        }
        else if(arr[ei] < L)
        {
            count = count + previous;
        }
        else if(arr[ei] >= L && arr[ei] <= R)
        {
            previous = ei - si + 1;
            count = count + previous;
        }
    }
    return count;
}

/// Plates Between Candles

/// Space Complexity - O(N + Q)
/// Time Complexity - O(N + QlogN) 
vector<int> platesBetweenCandles(string str, vector<vector<int>>& queries)
{
    vector<int> ans;
    vector<int> pre;
    for(int i=0; i<str.size(); i++)
    {
        if(str[i]=='|')
        {
            pre.push_back(i);
        }
    }

    for(int i=0; i<queries.size(); i++) 
    {
        int si = queries[i][0];
        int ei = queries[i][1];
            
        int st_idx = lower_bound(pre.begin(), pre.end(), si) - pre.begin();
        int end_idx = upper_bound(pre.begin(), pre.end(), ei) - pre.begin() - 1;
        
        ans.push_back(st_idx < end_idx ? (pre[end_idx] - pre[st_idx] ) - (end_idx - st_idx ) : 0);
    }
    return ans;
}

/// Minimum operations to convert array A to B

/// Minimum students to be removed from row to get proper view of assembly

/// Space Complexity - O(n)
/// Time Complexity - O(nlogn)
int longestIncreasingSubsequence(vector<int> arr)    /// time complexity  0(nlogn)  rather than 0(n^2)
{
    int n = arr.size();
    vector<int> v;
    v.push_back(arr[0]);

    for (int i=1; i<n; i++)
    {
        int size = v.size();
        if(v[size - 1] < arr[i])
        {
            v.push_back(arr[i]);
        }
        else
        {
            int j = lower_bound(v.begin(), v.end(), arr[i]) - v.begin();
            v[j] = arr[i];
        }
    }
    return v.size() - 1;
}

int minInsAndDel(int A[], int B[], int n, int m)
{
    vector<int> arr;
    for(int i=0; i<n; i++)
    {
        if(binary_search(B, B + m, A[i]) == 1)
        {
            arr.push_back(A[i]);
        }
    }
    int LIS = longestIncreasingSubsequence(arr);
    return ((n - LIS) + (m - LIS));
}

/// Minimum Number of Increments on Subarrays to Form a Target Array

/// Space Complexity - O(1)
/// Time Complexity - O(n)
int minNumberOperations(vector<int>& target) 
{
    int n=target.size(), ans=target[0];
    for(int i=1; i<n; i++)
    {
        ans+=max(target[i]-target[i-1], 0);
    }
    return ans;
}

/// Moore voting algorithm
/// Majority Element (element that appears more than N/2 times in the array)

/// Space Complexity - O(1)
/// Time Complexity - O(n) 
int majorityElement(int arr[], int n)
{
    int count = 0;
    int ele = 0;
    for(int i=0; i<n; i++)
    {
        if(count == 0)
        {
            ele = arr[i];
            count = 1;
        }
        else if(ele == arr[i])
        {
            count++;
        }
        else
        {
            count--;
        }
    }
    return ele;
}

/// Majority Element (element that appears more than N/3 times in the array)

/// Space Complexity - O(1)
/// Time Complexity - O(n) 
int majority_Element_N_By_3(int arr[], int n)
{
    int count1 = 0;
    int count2 = 0;

    int ele1 = 0;
    int ele2 = 0;

    for(int i=0; i<n; i++)
    {
        if(count1 == 0)
        {
            ele1 = arr[i];
            count1 = 1;
        }
        else if(count2 == 0)
        {
            ele2 = arr[i];
            count2 = 1;
        }
        else if(ele1 == arr[i])
        {
            count1++;
        }
        else if(ele2 == arr[i])
        {
            count2++;
        }
        else
        {
            count1--;
            count2--;
        }
    }
    int ele1_c = 0;
    int ele2_c = 0;
    for(int i=0; i<n; i++)
    {
        if(arr[i] == ele1)
        {
            ele1_c++;
        }
        if(arr[i] == ele2)
        {
            ele2_c++;
        }
    }
    if(ele1_c > n / 3)
    {
        return ele1;
    }
    return ele2;
}

/// Minimum Index Of A Valid Split

/// Space Complexity - O(1)
/// Time Complexity - O(n)
int minimumIndex(vector<int>& arr) 
{
    int currEle = -1;
    int count = 0;

    for (auto ele : arr) 
    {
        if (count == 0) 
        {
            currEle = ele;
            count = 1;
        } 
        else if (ele == currEle) 
        {
            count++;
        } 
        else 
        {
            count--;
        }
    }

    int totalEleCount = std::count(arr.begin(), arr.end(), currEle);
    int leftCount = 0;

    for (int i = 0; i < arr.size(); i++) 
    {
        if (arr[i] == currEle) 
        {
            leftCount++;
        }

        int leftSubarrayCount = leftCount;
        int rightSubarrayCount = totalEleCount - leftCount;

        if (leftSubarrayCount > (i + 1) / 2 && rightSubarrayCount > (arr.size() - i - 1) / 2) 
        {
            return i;
        }
    }
    return -1;
}

/// Grumpy Bookstore Owner

/// Space Complexity - O(1)
/// Time Complexity - O(n) 
int maxSatisfied(vector<int>& customers, vector<int>& grumpy, int minutes)
{
    int grumpy_window = 0;
    int satisfied_cx = 0;
    int curr = 0;

    while(curr < minutes)
    {
        satisfied_cx += (!grumpy[curr] ? customers[curr] : 0);
        grumpy_window += (grumpy[curr] ? customers[curr] : 0);
        curr++;
    }

    int max_grumpy_window = grumpy_window;

    while(curr < customers.size())
    {
        grumpy_window -= (grumpy[curr - minutes] ? customers[curr - minutes] : 0);
        grumpy_window += (grumpy[curr] ? customers[curr] : 0);

        max_grumpy_window = max(max_grumpy_window, grumpy_window);

        satisfied_cx += (!grumpy[curr] ? customers[curr] : 0);
        curr++;
    }
    return (satisfied_cx + max_grumpy_window);
}

/// The Skyline Problem

/// Space Complexity - O(2 * n) 
/// Time Complexity - O(nlogn)
vector<vector<int>> getSkyline(vector<vector<int>>& buildings)
{
    vector<pair<int,int>> points;
    vector<vector<int>> ans;

    for(int i=0; i<buildings.size(); i++)
    {
        points.push_back({buildings[i][0], -buildings[i][2]});
        points.push_back({buildings[i][1], buildings[i][2]});
    }
    sort(points.begin(), points.end());

    multiset<int> st;
    st.insert(0);

    int currheight = 0;

    for(int i=0; i<points.size(); i++)
    {
        if(points[i].second > 0)
        {
            st.erase(st.find(points[i].second));
        }
        else
        {
            st.insert(-points[i].second);
        }
        int mxheight = *st.rbegin();
        if(mxheight != currheight)
        {
            currheight = mxheight;
            ans.push_back({points[i].first, currheight});
        }
    }
    return ans;
}

/// Maximum trains for which stoppage can be provided

/// Space Complexity - O(n) 
/// Time Complexity - O(n)
int Maximum_Train_Stoppage(vector<vector<int>> arr, int n)
{
    vector<pair<int,int>> vect[n + 1];

    for (int i=0; i<arr.size(); i++)
    {
        vect[arr[i][2]].push_back({arr[i][1], arr[i][0]});
    }

    for(int i=0; i<=n; i++)
    {
        sort(vect[i].begin(), vect[i].end());
    }

    int count = 0;
    for(int i=0; i<=n; i++)
    {
        if(vect[i].size() != 0)
        {
            count++;
            int prev = 0;
            for(int j=1; j<vect[i].size(); j++)
            {
                if(vect[i][j].second >= vect[i][prev].first)
                {
                    prev = j;
                    count++;
                }
            }

        }
    }
    return count;
}

/// Rank Teams by Votes

/// Space Complexity - O(26 * n) 
/// Time Complexity - O(26 * n + nlogn)
string rankTeams(vector<string>& votes)
{
    int size = votes[0].size();
    vector<vector<int>> vec(26, vector<int>(size, 0));

    for(int i=0; i<votes.size(); i++)
    {
        for(int j=0; j<votes[i].size(); j++)
        {
            vec[votes[i][j] - 'A'][j]++;
        }
    }

    string res = votes[0];

    sort(res.begin(), res.end(), [&](char A, char B)
    {
        for(int i=0; i<size; i++)
        {
            if(vec[A - 'A'][i] != vec[B - 'A'][i])
            {
                return vec[A - 'A'][i] > vec[B - 'A'][i];
            }
        }
        return A < B;
    });
    return res;
}

/// Find the Minimum Number of Fibonacci Numbers Whose Sum Is K

/// Space Complexity - O(k)
/// Time Complexity - O(k) 
int findMinFibonacciNumbers(int k)
{
    vector<int> arr;
    int a = 1;
    int b = 1;
    arr.push_back(1);
    arr.push_back(1);
    int next = 2;

    while(next <= k)
    {
        arr.push_back(next);
        a = b;
        b = next;
        next = a + b;
    }

    int res = 0;
    int j = arr.size() - 1;
    while(j >= 0 && k > 0)
    {
        if(arr[j] <= k)
        {
            k -= arr[j];
            res++;
        }
        j--;
    }
    return res;
}

/// Car Pooling Problem

/// Space Complexity - O(M) M = maximum element 
/// Time Complexity - O(n) 
bool carPooling(vector<vector<int>>& trips, int capacity)
{
    int n = trips.size();
    int x = -1;
    for(int i=0; i<n; i++)
    {
        x = max(x, trips[i][2]);
    }
    vector<int> arr(x + 1, 0);

    for(int i=0; i<n; i++)
    {
        arr[trips[i][1]] += trips[i][0];
        arr[trips[i][2]] -= trips[i][0];
    }

    if(arr[0] > capacity)
    {
        return false;
    }

    for(int i=1; i<arr.size(); i++)
    {
        arr[i] = arr[i] + arr[i - 1];
        if(arr[i] > capacity)
        {
            return false;
        }
    }
    return true;
}

/// Reducing Dishes

/// Space Complexity - O(1)
/// Time Complexity - O(nlogn)
int maxSatisfaction(vector<int>& satisfaction)
{
    sort(satisfaction.rbegin(),satisfaction.rend());
    int total = 0;
    int result = 0;
    for(int i=0; i<satisfaction.size(); i++)
    {
        total += satisfaction[i];
        if (result + total > result) 
        {
            result += total;
        } 
        else 
        {
            break;
        }
    }
    return result;
}

/// Minimum steps to make product equal to one

/// Space Complexity - O(1)
/// Time Complexity - O(n)
int makeProductOne(int arr[], int n)
{
    int minus = 0;
    int plus = 0;
    int zeros = 0;
    int count = 0;
    for(int i=0; i<n; i++)
    {
        if(arr[i] < 0)
        {
            count = count + (-arr[i] - 1);
            minus++;
        }
        else if(arr[i] > 0)
        {
            count = count + (arr[i] - 1);
            plus++;
        }
        else if(arr[i] == 0)
        {
            zeros++;
        }
    }
    if(minus % 2 == 0)
    {
        count = count + zeros;
    }
    else
    {
        if(zeros != 0)
        {
            count = count + zeros;
        }
        else
        {
            count = count + 2;
        }
    }
    return count;
}

/// Seperate Black and White Balls

/// Space Complexity - O(1)
/// Time Complexity - O(n)
long long minimumSteps(string str) 
{
    int res = 0;
    int count = 0;
    for(auto ele : str)  
    {
        if(ele == '1')
        {
            count++;
        }
        else
        {
            res += count;
        }
    }
    return res;
}

/// Bag Of Tokens

/// Space Complexity - O(1)
/// Time Complexity - O(n)
int bagOfTokensScore(vector<int>& tokens, int power) 
{
    int score = 0;
    sort(tokens.begin(), tokens.end());
    int maxScore = 0;
    
    int si = 0;
    int ei = tokens.size() - 1;

    while(si <= ei)
    {
        if(power >= tokens[si])
        {
            score++;
            power -= tokens[si];
            maxScore = max(maxScore, score);
            si++;
        }
        else if(score != 0)
        {
            score--;
            power += tokens[ei];
            ei--;
        }
        else
        {
            break;
        }
    }
    return maxScore;   
}

/// Binary Searchable Elements

/// Space Complexity - O(n)
/// Time Complexity - O(n) 
int binarySearchable(int arr[], int n)
{
    vector<int> maxleft(n, 0);
    vector<int> minright(n, 0);

    maxleft[0] = arr[0];
    for(int i=1; i<n; i++)
    {
        maxleft[i] = max(maxleft[i - 1], arr[i]);
    }

    minright[n - 1] = arr[n - 1];
    for(int i=n-1; i>=0; i--)
    {
        minright[i] = min(minright[i + 1], arr[i]);
    }

    int count = 0;
    for(int i=0; i<n; i++)
    {
        bool flag = true;
        if(i > 0 && maxleft[i - 1] > arr[i])
        {
            flag = false;
        }
        if(i < n - 1 && minright[i + 1] < arr[i])
        {
            flag = false;
        }
        if(flag == true)
        {
            count++;
        }
    }
    return count;
}

/// Split Array into Consecutive Subsequences

/// Space Complexity - O(n)
/// Time Complexity - O(n) 
bool isPossible(vector<int>& arr)
{
    unordered_map<int,int> mp;
    unordered_map<int,int> end;
    for(int i=0; i<arr.size(); i++)
    {
        mp[arr[i]]++;
    }

    for(auto ele : arr)
    {
        if(mp[ele] == 0)
        {
            continue;
        }
        if(mp[ele + 1] != 0 && mp[ele + 2] != 0)
        {
            mp[ele]--;
            mp[ele + 1]--;
            mp[ele + 2]--;
            end[ele + 2]++;
        }
        else if(end[ele - 1] != 0)
        {
            mp[ele]--;
            end[ele - 1]--;
            end[ele]++;
        }
        else
        {
            return false;
        }
        return true;
    }
}

/// Reach end of array with maximum score

/// Space Complexity - O(1)
/// Time Complexity - O(n) 
long long findMaximumScore(vector<int>& arr) 
{
    long long ans = 0;
    int j = 0;

    for(int i=1; i<arr.size(); i++)
    {
        if(arr[i] >= arr[j])
        {
            ans += 1ll * (i - j) * arr[j];
            j = i;
        }
        else if(i == arr.size() - 1)
        {
            ans += 1ll * (i - j) * arr[j];
        }
    }
    return ans;
}

/// Brick Wall

/// Space Complexity - O(n)
/// Time Complexity - O(n) 
int leastBricks(vector<vector<int>>& wall)
{
    unordered_map<int,int> mp;
    int n = wall.size();
    int ans = 0;

    for(int i=0; i<n; i++)
    {
        int sum = 0;
        for(int j=0; j<wall[i].size()-1; j++)
        {
            sum += wall[i][j];
            mp[sum]++;
            ans = max(ans, mp[sum]);
        }
    }
    return (n - ans);
}

/// Max Chunks To Make Sorted

/// Space Complexity - O(n)
/// Time Complexity - O(n) 
int maxChunksToSorted(vector<int>& arr) 
{
    vector<int> temp(arr.size(), 0);
    temp[0] = arr[0];
    int count = 0;
        
    for(int i=1; i<arr.size(); i++)
    {
        temp[i] = max(arr[i], temp[i - 1]);
    }

    for(int i=0; i<arr.size(); i++)
    {
        if(temp[i] == i)
        {
            count++;
        }
    }
        
    return count;
}


/// Queue Reconstruction by Height

/// Space Complexity - O(n)
/// Time Complexity - O(nlogn) 
bool compare_heights(vector<int>& obj1, vector<int>& obj2)
{
    if(obj1[0] == obj2[0])
    {
        return (obj1[1] < obj2[1]);
    }
    return (obj1[0] > obj2[0]);
}

vector<vector<int>> reconstructQueue(vector<vector<int>>& people) 
{
    sort(people.begin(), people.end(), compare_heights);
    int n = people.size();
    vector<vector<int>> ans;
        
    for(int i=0; i<n; i++)
    {
        ans.insert(ans.begin() + people[i][1], people[i]);
    }
    return ans;
}

/// Minimum Swaps to Sort

/// Space Complexity - O(n) 
/// Time Complexity - O(nlogn)
bool compare(pair<int,int> obj1, pair<int,int> obj2)
{
    return obj1.first < obj2.first;
}

int minSwaps(vector<int>&nums)
{
    vector<pair<int,int>> input;
    for(int i=0; i<nums.size(); i++)
    {
        input.push_back({nums[i], i});
    }
    sort(input.begin(), input.end(), compare);
    int count = 0;
    for(int i=0; i<nums.size(); i++)
    {
        while(input[i].second != i)
        {
            int index = input[i].second;
            swap(input[i], input[index]);
            count++;
        }
    }
    return count;
}

/// GERGOVIA - Wine trading in Gergovia

/// Space Complexity - O(n) 
/// Time Complexity - O(max(n1,n2))
int Get_Wine_Cost(vector<int> arr)
{
    vector<pair<int,int>> buy;
    vector<pair<int,int>> sell;
    for(int i=0; i<arr.size(); i++)
    {
        if(arr[i] > 0)
        {
            buy.push_back({arr[i], i});
        }
        else
        {
            sell.push_back({arr[i], i});
        }
    }

    int ans = 0;
    int i = 0;
    int j = 0;
    while(i < buy.size() && j < sell.size())
    {
        int x = min(buy[i].first, -sell[j].first);
        buy[i].first -= x;
        sell[j].first += x;

        int steps = abs(buy[i].second - sell[j].second);
        ans += (x * steps);

        if(buy[i].first == 0)
        {
            i++;
        }
        if(sell[j].first == 0)
        {
            j++;
        }
    }
    return ans;
}

/// Largest Combination With Bitwise AND Greater Than Zero

/// Space Complexity - O(1)
/// Time Complexity - O(n * 30) 
int largestCombination(vector<int>& arr)
{
    int ans = 0;
    for(int i=0; i<31; i++) 
    {        
        int count = 0;                      
        for(auto ele : arr)
        {                
            if( ele & (1 << i)  == 1) 
            {
                count++;   
            }
        }
        ans = max(ans, count);            
    }
    return ans;
}

/// Queries on Number of Points Inside a Circle

/// Space Complexity - O(n)
/// Time Complexity - O(q * p) 
vector<int> countPoints(vector<vector<int>>& points, vector<vector<int>>& queries)
{
    vector<int>ans;
    for(int i=0; i<queries.size(); i++)
    {
        int x = queries[i][0];
        int y = queries[i][1];
        int r = queries[i][2];
        int count = 0;
        for(int j=0; j<points.size(); j++)
        {
            int px = points[j][0];
            int py = points[j][1];
            float dist = sqrt(pow(px - x, 2) + pow(py - y, 2));
            if(dist <= r)
            {
                count++;
            }
        }
        ans.push_back(count);
    }
    return ans;
}

/// Minimum Absolute Sum Difference

/// Space Complexity - O(n)
/// Time Complexity - O(nlogn) 
int minAbsoluteSumDiff(vector<int>& arr1, vector<int>& arr2)
{
    int n = arr1.size();
    int diff = 0;
    vector<int> dp(n, 0);
    for(int i=0; i<n; i++)
    {
        dp[i] = abs(arr1[i] - arr2[i]);
        diff = (diff + dp[i]);
    }

    sort(arr1.begin(), arr1.end());
    vector<int> temp(n, 0);

    for(int i=0; i<n; i++)
    {
        int j = lower_bound(arr1.begin(), arr1.end(), arr2[i]) - arr1.begin();
        if(j == 0)
        {
            temp[i] = abs(arr1[j] - arr2[i]);
        }
        else if(j == n)
        {
            temp[i] = abs(arr1[j - 1] - arr2[i]);
        }
        else
        {
            temp[i] = min(abs(arr1[j] - arr2[i]), abs(arr1[j - 1] - arr2[i]));
        }
    }
    int save = 0;
    for(int i=0; i<n; i++)
    {
        save = max(dp[i] - temp[i], save);
    }
    return (diff - save);
}

/// Count Sub arrays With Median K

/// Space Complexity - O(n) 
/// Time Complexity - O(n)
int countSubarrays(vector<int>& arr, int k)
{
    int ptr = -1;
    for(int i=0; i<arr.size(); i++)
    {
        if(arr[i] == k)
        {
            ptr = i;
            break;
        }
    }
    if(ptr == -1)
    {
        return 0;
    }

    int ans = 1;
    unordered_map<int,int> mp;

    int sum = 0;
    for(int i=ptr-1; i>=0; i--)
    {
        sum += (arr[i] < k) ? -1 : 1;
        if(sum == 0 || sum == 1)
        {
            ans++;
        }
        mp[sum]++;
    }

    sum = 0;
    for(int i=ptr+1; i<arr.size(); i++)
    {
        sum += (arr[i] < k) ? -1 : 1;
        if(sum == 0 || sum == 1)
        {
            ans++;
        }
        ans += mp[-sum] + mp[1 - sum];
    }
    return ans;
}

/// Minimum Deletions to Make Array Beautiful

/// Space Complexity - O(1) 
/// Time Complexity - O(n) 
int minDeletion(vector<int>& arr)
{
    int deletion = 0;

    for(int i=0; i<arr.size()-1; i++)
    {
        if((i - deletion) % 2 == 0)
        {
            if(arr[i] == arr[i + 1])
            {
                int k = i + 1;
                int count = 0;
                while(k < arr.size() && arr[i] == arr[k])
                {
                    count++;
                    k++;
                }
                i = k - 1;
                deletion += count;
            }
        }
    }
    if((arr.size() - deletion) % 2 != 0)
    {
        deletion++;
    }
    return deletion;
}

/// Intervals Between Identical Elements

/// Space Complexity - O(n) 
/// Time Complexity - O(n) 
vector<long long> getDistances(vector<int>& arr)
{
    int n = arr.size();
    vector<long long> left(n, 0);
    vector<long long> right(n, 0);
    vector<long long> ans(n, 0);

    unordered_map<int, pair<long long, long long>> mp;

    for(int i=0; i<n; i++)
    {
        if(mp.find(arr[i]) != mp.end())
        {
            left[i] = (mp[arr[i]].second * i) - mp[arr[i]].first;
        }
        mp[arr[i]].first += i;
        mp[arr[i]].second++;
    }

    mp.clear();

    for(int i=n-1; i>=0; i--)
    {
        if(mp.find(arr[i]) != mp.end())
        {
            right[i] = mp[arr[i]].first - (mp[arr[i]].second * i);
        }
        mp[arr[i]].first += i;
        mp[arr[i]].second++;
    }

    for(int i=0; i<n; i++)
    {
        ans[i] = left[i] + right[i];
    }

    return ans;
}

/// Divide Array in Sets of K Consecutive Numbers

/// Space Complexity - O(n)
/// Time Complexity - O(Klogn) 
bool isPossibleDivide(vector<int>& arr, int k)
{
    if(arr.size() % k != 0)
    {
        return false;
    }
    map<int, int> mp;
    for(int x : arr)
    {
        mp[x]++;
    }

    int n = arr.size();

    while(n != 0)
    {
        auto it = mp.begin();
        int j = it->first;

        for(int i=0; i<k; i++)
        {
            if(mp.find(j + i) == mp.end())
            {
                return false;
            }
            mp[j + i]--;
            if(mp[j + i] == 0)
            {
                mp.erase(j + i);
            }
            n = n - 1;
        }
    }
    return true;
}

/// Count Number of Teams

/// Space Complexity - O(1)
/// Time Complexity - O(n^2) 
int numTeams(vector<int>& arr)
{
    int ans = 0;
    int n = arr.size();

    for(int i=0; i<n; i++)
    {
        int L_small = 0;
        int R_small = 0;
        int L_big = 0;
        int R_big = 0;

        for(int j=0; j<i; j++)
        {
            if(arr[j] > arr[i])
            {
                L_big++;
            }
            else
            {
                L_small++;
            }
        }

        for(int j=i+1; j<n; j++)
        {
            if(arr[j] > arr[i])
            {
                R_big++;
            }
            else
            {
                R_small++;
            }
        }
        ans += (L_small * R_big) + (L_big * R_small);
    }

    return ans;
}

/// Convex Hull (Jarvis March Algo) Erect the Fence

/// Space Complexity - O(n)
/// Time Complexity - O(n^2) 
class Point
{
    public:
    int x;
    int y;

    Point(int x, int y)
    {
        this->x = x;
        this->y = y;
    }
};

int Check_Orientation(Point a, Point b, Point c)
{
    int y1 = a.y - b.y;
    int y2 = a.y - c.y;
    int x1 = a.x - b.x;
    int x2 = a.x - c.x;
    int val = (y2 * x1 - y1 * x2);

    if(val == 0)
    {
        return 0;
    }
    if(val > 0)
    {
        return 2;
    }
    return 1;
}

double Get_Distance(Point p, Point q)
{
    return ((p.x - q.x) * (p.x - q.x)) + ((p.y - q.y) * (p.y - q.y));
}

vector<vector<int>> outerTrees(vector<vector<int>>& trees)
{
    int n = trees.size();
    if(n < 4)
    {
        return trees;
    }

    vector<Point> points;
    for(int i=0; i<n; i++)
    {
        Point obj(trees[i][0], trees[i][1]);
        points.push_back(obj);
    }

    int si = 0;
    for(int i=0; i<n; i++)
    {
        if(points[i].x < points[si].x || (points[i].x == points[si].x && points[i].y < points[si].y))
        {
            si = i;
        }
    }

    vector<int> ans_idx;
    ans_idx.push_back(si);

    int p = si;
    vector<bool> visit(n, false);
    visit[p] = true;

    do
    {
        int q = (p + 1) % n;

        for(int i=0; i<n; i++)
        {
            if(Check_Orientation(points[p], points[q], points[i]) == 2)
            {
                q = i;
            }
        }

        int farthest_Colinear = q;

        for(int i=0; i<n; i++)
        {
            if(Check_Orientation(points[p], points[q], points[i]) == 0)
            {
                if(visit[i] == false)
                {
                    visit[i] = true;
                    ans_idx.push_back(i);
                }

                if(Get_Distance(points[p], points[farthest_Colinear]) < Get_Distance(points[p], points[i]))
                {
                    farthest_Colinear = i;
                }
            }
        }
        p = farthest_Colinear;

    } while(p != si);

    vector<vector<int>> ans;
    for(int i=0; i<ans_idx.size(); i++)
    {
        ans.push_back(trees[ans_idx[i]]);
    }
    return ans;
}

/// Minimum Operations to Reduce X to Zero

/// Space Complexity - O(n)
/// Time Complexity - O(n) 
int minOperations(vector<int>& arr, int x)
{
    int n = arr.size();
    long long temp_sum = 0;

    for(int i=0; i<n; i++)
    {
        temp_sum = temp_sum + arr[i];
    }

    long long sum = temp_sum - x;

    if(sum == 0)
    {
        return n;
    }

    int len = INT_MIN;
    unordered_map<long long int, int> mp;
    mp[0] = -1;
    long long temp = 0;
    for(int i=0; i<n; i++)
    {
        temp += arr[i];
        if(mp.find(temp - sum) != mp.end())
        {
            len = max(len, i - mp[temp - sum]);
        }
        if(mp.find(temp) == mp.end())
        {
            mp[temp] = i;
        }
    }
    if(len == INT_MIN)
    {
        return -1;
    }
    return n - len;
}

/// Non-decreasing Array

/// Space Complexity - O(1)
/// Time Complexity - O(n) 
bool checkPossibility(vector<int>& arr)
{
    int count = 0;
    for(int i=1; i<arr.size(); i++)
    {
        if(arr[i - 1] > arr[i])
        {
            count++;
            if(count > 1)
            {
                return false;
            }
            else if(i == 1 || arr[i - 2] <= arr[i])
            {
                arr[i - 1] = arr[i];
            }
            else
            {
                arr[i] = arr[i - 1];
            }
        }
    }
    return true;
}

/// Number of Sub-arrays With Odd Sum

/// Space Complexity - O(1)
/// Time Complexity - O(n) 
int numOfSubarrays(vector<int>& arr)
{
    int odd = 0;
    int even = 0;
    int count = 0;
    int sum = 0;

    for(int i=0; i<arr.size(); i++)
    {
        sum += arr[i];
        if(sum % 2 == 0)
        {
            even++;
            count += odd;
        }
        else
        {
            odd++;
            count += (even + 1);
        }
    }
    return count;
}

/// Number of Subsequences That Satisfy the Given Sum Condition

/// Space Complexity - O(n)
/// Time Complexity - O(nlogn) 
int numSubseq(vector<int>& arr, int target)
{
    int n = arr.size();
    sort(arr.begin(), arr.end());
    vector<int> power_set(n, 1);
    for(int i=1; i<n; i++)
    {
        power_set[i] = (2 * power_set[i - 1]);
    }

    int si = 0;
    int ei = n - 1;
    int count = 0;
    while(si <= ei)
    {
        if(arr[si] + arr[ei] <= target)
        {
            int size = ei - si;
            count += power_set[size];
            si++;
        }
        else
        {
            ei--;
        }
    }
    return count;
}

/// Find the Count of Good Integers

/// Space Complexity - O(10^d * n) where d = number of digits
/// Time Complexity - O(10^d * nlogn) 
long long countGoodIntegers(int n, int k) 
{
    unordered_set<string> st;

    int d = (n + 1) / 2;
    int start = pow(10, d - 1);
    int end   = pow(10, d) - 1;

    for(int num = start; num <= end; num++) 
    {
        string leftHalf = to_string(num);
        string rightHalf = (n % 2 == 0) ? leftHalf : leftHalf.substr(0, d - 1);

        reverse(rightHalf.begin(), rightHalf.end());
        string full = leftHalf + rightHalf;

        long long number = stoll(full);
        if(number % k == 0)
        {
            sort(full.begin(), full.end());
            st.insert(full);
        }
    }

    vector<long long> factorial(11, 1);
    for(int i = 1; i < 11; i++)
    {
        factorial[i] = factorial[i - 1] * i;
    }
        
    long long result = 0;
    for(const string &s : st) 
    {
        vector<int> count(10, 0);
        for(const char &ch : s) 
        {
            count[ch - '0']++; 
        }

        int totalDigits = s.length();
        int zeroDigits = count[0];
        int nonZeroDigits = totalDigits - zeroDigits;

        long long perm = (nonZeroDigits * factorial[totalDigits - 1]);

        for(int i = 0; i < 10; i++)
        {
            perm /= factorial[count[i]];
        }

        result += perm;
    }

    return result;
}

/// Partition Array into Disjoint Intervals

/// Space Complexity - O(n)
/// Time Complexity - O(n) 
int partitionDisjoint(vector<int>& arr)
{
    int n = arr.size();

    vector<int> Lmax(n);
    Lmax[0] = arr[0];
    for(int i=1; i<n; i++)
    {
        Lmax[i] = max(Lmax[i - 1], arr[i]);
    }

    vector<int> Rmin(n);
    Rmin[n - 1] = arr[n - 1];
    for(int i=n-2; i>=0; i--)
    {
        Rmin[i] = min(Rmin[i + 1], arr[i]);
    }

    for(int i=1; i<n; i++)
    {
        if(Lmax[i - 1] <= Rmin[i])
        {
            return i;
        }
    }
    return -1;
}


/// Interval List Intersections

/// Space Complexity - O(max(n, m))
/// Time Complexity - O(max(n, m)) 
vector<vector<int>> intervalIntersection(vector<vector<int>>& list1, vector<vector<int>>& list2)
{
    int i = 0;
    int j = 0;
    vector<vector<int>> res;

    while(i < list1.size() && j < list2.size())
    {
        if(max(list1[i][0], list2[j][0]) <= min(list2[j][1], list1[i][1]))
        {
            res.push_back({max(list1[i][0], list2[j][0]), min(list1[i][1], list2[j][1])});
        }

        if(list1[i][1] < list2[j][1])
        {
            i++;
        }
        else
        {
            j++;
        }
    }
    return res;
}


/// Maximize Distance to Closest Person

/// Space Complexity - O(1)
/// Time Complexity - O(n) 
int maxDistToClosest(vector<int>& seats)
{
    int n = seats.size();
    int idx1 = -1;
    int idx2 = -1;
    int res = 0;
    int empty = 0;

    for(int i=0; i<n; i++)
    {
        if(seats[i] == 0)
        {
            empty++;
            res = max(res, (empty + 1) / 2);
        }
        else
        {
            empty = 0;
            if(idx1 == -1)
            {
                idx1 = i;
            }
            idx2 = i;
        }
    }
    res = max(res, max(idx1, n - 1 - idx2));
    return res;
}

/// Binary Trees With Factors

/// Space Complexity - O(n)
/// Time Complexity - O(n^2) 
int numFactoredBinaryTrees(vector<int>& arr)
{
    sort(arr.begin(), arr.end());
    unordered_map<int, int> mp;
    long long int ans = 0;

    int n = arr.size();
    for(int i=0;i<n;i++)
    {
        mp[arr[i]] = 1;
    }

    for(int i=0; i<n; i++)
    {
        for(int j=0; j<i; j++)
        {
            if(arr[i] % arr[j] == 0)
            {
                mp[arr[i]] = (mp[arr[i]] % mod + mp[arr[j]] * mp[arr[i] / arr[j]] % mod) % mod;
            }
        }
        ans += mp[arr[i]];
    }
    return ans;
}


/// Best Sightseeing Pair

/// Space Complexity - O(1)
/// Time Complexity - O(n) 
int maxScoreSightseeingPair(vector<int>& values) 
{
    int n = values.size();
    vector<int> prefix(n);

    // prefix[i] = max(values[j] + j), for 0 <= j < i
    prefix[0] = values[0] + 0;
    for (int i = 1; i < n; i++) {
        prefix[i] = max(prefix[i - 1], values[i] + i);
    }

    int ans = INT_MIN;
    for (int i = 1; i < n; i++) {
        ans = max(ans, values[i] - i + prefix[i - 1]);
    }

    return ans;
}

/// The Number of Weak Characters in the Game

/// Space Complexity - O(n)
/// Time Complexity - O(nlogn) 
bool Compare_Power(vector<int>& obj1, vector<int>& obj2)
{
    if(obj1[0] == obj2[0])
    {
        return (obj1[1] < obj2[1]);
    }
    return (obj1[0] > obj2[0]);
}

int numberOfWeakCharacters(vector<vector<int>>& arr)
{
    sort(arr.begin(), arr.end(), Compare_Power);

    int max_defence = 0;
    int count = 0;
    for(auto& x : arr)
    {
        if(x[1] < max_defence)
        {
            count++;
        }
        max_defence = max(max_defence, x[1]);
    }
    return count;
}

/// Array of Doubled Pairs

/// Space Complexity - O(n)
/// Time Complexity - O(nlogn) 
bool canReorderDoubled(vector<int>& arr)
{
    unordered_map<int,int> mp;
    int count = 0;
    for(int val : arr)
    {
        if(val == 0)
        {
            count++;
        }
        else
        {
            mp[val]++;
        }
    }
    if(count % 2 != 0)
    {
        return false;
    }
    sort(arr.begin(), arr.end());

    for(int val : arr)
    {
        if(val != 0 && mp.find(val) != mp.end() && mp.find(2 * val) != mp.end())
        {
            int count = min(mp[val], mp[2 * val]);
            mp[val] -= count;
            if(mp[val] == 0)
            {
                mp.erase(val);
            }
            mp[2 * val] -= count;
            if(mp[2 * val] == 0)
            {
                mp.erase(2 * val);
            }
        }
        if(mp.size() == 0)
        {
            return true;
        }
    }
    return mp.size() == 0 ? true : false;
}

/// Longest Subsequence With Limited Sum

/// Space Complexity - O(n) 
/// Time Complexity - O(nlogn)
vector<int> answerQueries(vector<int>& nums, vector<int>& queries)
{
    int n = nums.size();
    int m = queries.size();
    sort(nums.begin(),nums.end());
    int sum = 0;
    vector<int> pre_sum;

    for(int i=0;i<n;i++)
    {
        sum += nums[i];
        pre_sum.push_back(sum);
    }

    vector<int> ans(m, 0);

    for(int i=0;i<m;i++)
    {
        for(int j=0; j<n; j++)
        {
            if(pre_sum[j] <= queries[i])
            {
                ans[i] = j + 1;
            }
            else
            {
                break;
            }
        }
    }
    return ans;
}

/// Find Two Non-overlapping Sub-arrays Each With Target Sum

/// Space Complexity - O(n)
/// Time Complexity - O(n) 
int minSumOfLengths(vector<int>& arr, int target)
{
    int n = arr.size();
    vector<int> prefix;
    vector<int> suffix;

    int sum = 0;
    int min_len = INT_MAX;
    int i = 0;
    int j = 0;

    while(j < n)
    {
        sum += arr[j];
        while(sum > target)
        {
            sum -= arr[i];
            i++;
        }
        if(sum == target)
        {
            min_len = min(min_len, j - i + 1);
        }
        prefix.push_back(min_len);
        j++;
    }

    i = n - 1;
    j = n - 1;
    min_len = INT_MAX;
    sum = 0;

    while(j >= 0)
    {
        sum += arr[j];
        while(sum > target)
        {
            sum -= arr[i];
            i--;
        }
        if(sum == target)
        {
            min_len = min(min_len, i - j + 1);
        }
        suffix.push_back(min_len);
        j--;
    }

    reverse(suffix.begin(),suffix.end());
    int ans = INT_MAX;
    for(int i=0; i<n-1; i++)
    {
        if(prefix[i] != INT_MAX && suffix[i + 1] != INT_MAX)
        {
            ans = min(ans, (prefix[i] + suffix[i + 1]));
        }
    }

    if(ans == INT_MAX)
    {
        return -1;
    }
    return ans;
}

/// Maximum Sum of Two Non-Overlapping Sub Arrays

/// Space Complexity - O(n)
/// Time Complexity - O(n) 
int Find_Max_Sub_Array_Sum(vector<int>& arr, int len1, int len2)
{
    int n = arr.size();
    vector<int> left(n);
    vector<int> right(n);
    int sum = 0;

    for(int i=0; i<n; i++)
    {
        if(i < len1)
        {
            sum += arr[i];
            left[i] = sum;
        }
        else
        {
            sum += arr[i] - arr[i - len1];
            left[i] = max(left[i - 1], sum);
        }
    }

    sum = 0;
    for(int j=n-1; j>=0; j--)
    {
        if(j + len2 >= n)
        {
            sum += arr[j];
            right[j] = sum;
        }
        else
        {
            sum += arr[j] - arr[j + len2];
            right[j] = max(right[j + 1], sum);
        }
    }

    int ans = 0;
    for(int i=len1-1; i<n-len2; i++)
    {
        ans = max(ans, left[i] + right[i + 1]);
    }
    return ans;
}

int maxSumTwoNoOverlap(vector<int>& arr, int len1, int len2)
{
    int temp1 = Find_Max_Sub_Array_Sum(arr, len1, len2);
    int temp2 = Find_Max_Sub_Array_Sum(arr, len2, len1);
    return max(temp1, temp2);
}

/// Decrease Elements To Make Array Zigzag

/// Space Complexity - O(n)
/// Time Complexity - O(n) 
int Calculate_Cost(vector<int>& arr, int si)
{
    vector<int> temp = arr;
    int n = temp.size();
    int cost = 0;
    for(int i=si; i<n; i+=2)
    {
        int prev = (i == 0) ? INT_MIN : temp[i - 1];
        int curr = temp[i];
        int next = (i == n - 1) ? INT_MIN : arr[i + 1];

        if(prev < curr && curr > next)
        {
            continue;
        }

        if(prev >= curr)
        {
            cost += prev - curr + 1;
            temp[i - 1] = curr - 1;
        }
        if(next >= curr)
        {
            cost += next - curr + 1;
            temp[i + 1] = curr - 1;
        }
    }
    return cost;
}

int movesToMakeZigzag(vector<int>& arr)
{
    return min(Calculate_Cost(arr, 0), Calculate_Cost(arr, 1));
}

/// Find X-Sum of All K-Long Subarrays II

/// Space Complexity - O(n)
/// Time Complexity - O(nlogn) 
unordered_map<int, int> frequency;     // number → frequency
set<pair<int, int>, greater<pair<int, int>>> topSet;   // top X (freq, num)
set<pair<int, int>, greater<pair<int, int>>> restSet;  // remaining elements
long long currentSum = 0;              // sum of freq*num for top X elements

// Add a number into the current window
void insertValue(int num, int x) 
{
    int freq = frequency[num];

    // If number already exists, remove its old (freq, num)
    if (freq > 0)
    {
        pair<int, int> oldPair = {freq, num};

        // Remove from topSet or restSet
        auto itTop = topSet.find(oldPair);
        if (itTop != topSet.end()) 
        {
            currentSum -= 1LL * itTop->first * itTop->second;
            topSet.erase(itTop);
        } 
        else 
        {
            restSet.erase(oldPair);
        }
    }

    // Increase its frequency
    frequency[num]++;
    freq++;

    // Add updated pair to topSet (temporarily)
    topSet.insert({freq, num});
    currentSum += 1LL * freq * num;

    // If we now have more than x elements in topSet, move the smallest one to restSet
    if ((int)topSet.size() > x) 
    {
        auto smallest = prev(topSet.end()); // smallest in topSet because of 'greater' comparator
        currentSum -= 1LL * smallest->first * smallest->second;
        restSet.insert(*smallest);
        topSet.erase(smallest);
    }
}

// Remove a number from the current window
void removeValue(int num, int x) 
{
    int freq = frequency[num];
    if (freq == 0) return;

    pair<int, int> currentPair = {freq, num};

    // Remove from topSet or restSet
    auto itTop = topSet.find(currentPair);
    if (itTop != topSet.end()) 
    {
        currentSum -= 1LL * itTop->first * itTop->second;
        topSet.erase(itTop);
    } 
    else 
    {
        restSet.erase(currentPair);
    }

    // Decrease its frequency
    frequency[num]--;
    freq--;

    if (freq == 0) 
    {
        frequency.erase(num);
    } 
    else 
    {
        restSet.insert({freq, num});
    }

    // If topSet has fewer than x elements, move the largest from restSet to topSet
    if ((int)topSet.size() < x && !restSet.empty()) 
    {
        auto largestRest = restSet.begin();
        currentSum += 1LL * largestRest->first * largestRest->second;
        topSet.insert(*largestRest);
        restSet.erase(largestRest);
    }
}

// Main function
vector<long long> findXSum(vector<int>& nums, int k, int x) 
{
    int n = nums.size();
    vector<long long> result(n - k + 1);
    frequency.reserve(n);

    // Process first window
    for (int i = 0; i < k; i++) 
    {
        insertValue(nums[i], x);
    }
    result[0] = currentSum;

    // Slide the window
    for (int left = 1, right = k; right < n; left++, right++) 
    {
        removeValue(nums[left - 1], x); // remove leftmost element
        insertValue(nums[right], x);    // add new element
        result[left] = currentSum;
    }

    return result;
}

/// Maximum Points You Can Obtain from Cards

/// Space Complexity - O(1)
/// Time Complexity - O(n) 
int maxScore(vector<int>& arr, int k)
{
    int res = 0;

    for(int i=0; i<k; i++)
    {
        res += arr[i];
    }

    int curr = res;
    int left_idx = k - 1;
    int right_idx = arr.size() - 1;
    while(left_idx >= 0)
    {
        curr = curr + arr[right_idx] - arr[left_idx];
        right_idx--;
        left_idx--;
        res = max(res, curr);
    }
    return res;
}

/// Find minimum number of merge operations to make an array palindrome

/// Space Complexity - O(1)
/// Time Complexity - O(n) 
int findMinOps(int* arr, int n)
{
    int ans = 0;
    int i = 0;
    int j = n - 1;
    while(i <= j)
    {
        if(arr[i] == arr[j])
        {
            i++;
            j--;
        }
        else if(arr[i] > arr[j])
        {
            j--;
            arr[j] += arr[j + 1];
            ans++;
        }
        else
        {
            i++;
            arr[i] += arr[i - 1];
            ans++;
        }
    }
    return ans;
}

/// Minimum Time to Make Rope Colorful

/// Space Complexity - O(1)
/// Time Complexity - O(n) 
int minCost(string colors, vector<int>& neededTime) 
{
    int n = colors.size(), sum = 0;
    
    for (int i = 1; i < n; i++) 
    {
        int maxi = 0; // largest value balloon in substring
        while (i < n and colors[i] == colors[i - 1]) 
        {
            sum += neededTime[i - 1];
            maxi = max(maxi, neededTime[i - 1]);
            ++i;
        }
        sum += neededTime[i - 1];
        maxi = max(maxi, neededTime[i - 1]);
        if (maxi != 0) sum -= maxi;
    }
    return sum;
}

/// Maximum Erasure Value

/// Space Complexity - O(n)
/// Time Complexity - O(n) 
int maximumUniqueSubarray(vector<int>& nums) 
{
    int result = 0, currentSum = 0, start = 0;
    unordered_set<int> seen;

    for (int end = 0; end < nums.size(); end++) 
    {
        while (seen.find(nums[end]) != seen.end()) 
        {
            seen.erase(nums[start]);
            currentSum -= nums[start];
            start++;
        }

        currentSum += nums[end];
        seen.insert(nums[end]);

        result = max(result, currentSum);
    }

    return result;
}

/// Invalid Transactions

/// Space Complexity - O(n)
/// Time Complexity - O(n) 
vector<string> Get_Transaction_Helper(string str)
{
    vector<string> output;
    string token;
    stringstream ss(str);

    while(getline(ss, token, ','))
    {
        output.push_back(token);
    }
    return output;
}

vector<string> invalidTransactions(vector<string>& arr) 
{
    vector<bool> res(arr.size(), true);
    unordered_map<string, vector<vector<string>>> mp;

    for(int i=0; i<arr.size(); i++)
    {
        vector<string> temp_tx = Get_Transaction_Helper(arr[i]);
        if(stoi(temp_tx[2]) > 1000)
        {
            res[i] = false;
        }

        vector<vector<string>> curr_tx = mp[temp_tx[0]];
        for(auto tx : curr_tx)
        {
            if(tx[1] != temp_tx[3])
            {
                int prev_time = stoi(tx[0]);
                int curr_time = stoi(temp_tx[1]);
                if(abs(prev_time - curr_time) <= 60)
                {
                    int idx = stoi(tx[2]);
                    res[idx] = false;
                    res[i] = false;
                }
            }
        }
        mp[temp_tx[0]].push_back({temp_tx[1], temp_tx[3], to_string(i)});
    } 

    vector<string> output;
    for(int i=0; i<arr.size(); i++)
    {
        if(res[i] == false)
        {
            output.push_back(arr[i]);
        }
    }
    return output;
}

/// Minimum Number of Operations to Move All Balls to Each Box

/// Space Complexity - O(n)
/// Time Complexity - O(n) 
vector<int> minOperations(string boxes)
{
    int n = boxes.size();
    vector<int> res(n, 0);
    int ahead_balls = 0;
    int behind_balls = 0;
    for(int i=0; i<n; i++)
    {
        if(boxes[i] == '1')
        {
            ahead_balls++;
            res[0] += i;
        }
    }
    if(boxes[0] == '1')
    {
        behind_balls++;
        ahead_balls--;
    }
    for(int i=1; i<n; i++)
    {
        res[i] = res[i - 1] - ahead_balls + behind_balls;
        if(boxes[i] == '1')
        {
            behind_balls++;
            ahead_balls--;
        }
    }
    return res;
}

/// Count Number of Trapezoids I

/// Space Complexity - O(n)
/// Time Complexity - O(n) 
int countTrapezoids(vector<vector<int>>& points) 
{

    // Step 1: Count how many points lie on each y-coordinate
    unordered_map<long long, long long> countByY;

    for (auto &p : points) {
        long long y = p[1];
        countByY[y]++;
    }

    // Step 2: For each horizontal line, compute number of segments = C(v,2)
    vector<long long> segmentCounts;

    for (auto &entry : countByY) {
        long long v = entry.second;
        if (v >= 2) {
            long long segments = (v * (v - 1) / 2) % MOD;
            segmentCounts.push_back(segments);
        }
    }

    // If less than two horizontal lines have ≥2 points → no trapezoid
    if (segmentCounts.size() < 2) return 0;


    // Step 3: Compute sum of c[i] * c[j] for all i < j
    long long result = 0;
    long long prefixSum = 0;

    for (long long c : segmentCounts) {
        result = (result + (prefixSum * c) % MOD) % MOD;
        prefixSum = (prefixSum + c) % MOD;
    }

    return result % MOD;
}

/// Best Time to Buy and Sell Stock using Strategy

/// Space Complexity - O(n)
/// Time Complexity - O(n) 
long long maxProfit(vector<int>& prices, vector<int>& strategy, int k) 
{
    int n = prices.size();

    vector<long long> profitSum(n);
    vector<long long> priceSum(n);

    // Build 0-based prefix sums
    profitSum[0] = prices[0] * strategy[0];
    priceSum[0]  = prices[0];

    for (int i = 1; i < n; i++) 
    {
        profitSum[i] = profitSum[i - 1] + prices[i] * strategy[i];
        priceSum[i]  = priceSum[i - 1] + prices[i];
    }

    long long res = profitSum[n - 1];

    for (int i = k - 1; i < n; i++) 
    {
        // left part: [0 ... i-k]
        long long leftProfit = (i - k >= 0) ? profitSum[i - k] : 0;

        // right part: [i+1 ... n-1]
        long long rightProfit = profitSum[n - 1] - profitSum[i];

        // middle changed segment
        int L = i - k / 2 + 1;
        long long changeProfit = priceSum[i] - (L > 0 ? priceSum[L - 1] : 0);

        res = max(res, leftProfit + changeProfit + rightProfit);
    }

    return res;
}

/// Rearranging Fruits

/// Space Complexity - O(nlogn) 
/// Time Complexity - O(nlogn)
long long minCost(vector<int>& basket1, vector<int>& basket2) 
{
    unordered_map<int, int> totalCounts;

    // Count all fruits from both baskets
    for (int fruit : basket1) totalCounts[fruit]++;
    for (int fruit : basket2) totalCounts[fruit]++;

    // Find the smallest fruit value (used in swap cost calculation)
    int minGlobalFruit = INT_MAX;
    auto it = totalCounts.begin();

    while(it != totalCounts.end())
    {
        int fruit = it->first;
        int count = it->second;
        if(count % 2 != 0)
        {
            return -1;
        }
        minGlobalFruit = min(minGlobalFruit, fruit);
        it++;
    }

    vector<long long> fruitsToSwap;
    unordered_map<int, int> count1;

    // Count fruits in basket1
    for (int fruit : basket1) count1[fruit]++;

    it = totalCounts.begin();

    while(it != totalCounts.end())
    {
        int fruit = it->first;
        int count = it->second;
        int surplus = count1[fruit] - count / 2;
        for (int i = 0; i < abs(surplus); i++)
        {
            fruitsToSwap.push_back(fruit);
        }
        it++;
    }

    sort(fruitsToSwap.begin(), fruitsToSwap.end());

    long long totalCost = 0;
    int swapsNeeded = fruitsToSwap.size() / 2;

    // Calculate minimum total cost
    for (int i = 0; i < swapsNeeded; ++i) 
    {
        totalCost += min(fruitsToSwap[i], 2LL * minGlobalFruit);
    }

    return totalCost;
}

/// The Latest Time to Catch a Bus (Maximum Valid Time)

/// Space Complexity - O(n)
/// Time Complexity - O(nlogn)
int latestTimeCatchTheBus(vector<int>& buses, vector<int>& passengers, int capacity) 
{
    // Sort buses and passengers
    sort(buses.begin(), buses.end());
    sort(passengers.begin(), passengers.end());

    int passengerIndex = 0;
    int lastBusTime = 0;
    int capLeft = 0;

    // Step 1: Simulate boarding for each bus
    for (int time : buses) 
    {
        int cap = capacity;

        while (passengerIndex < passengers.size() && passengers[passengerIndex] <= time && cap > 0) 
        {
            passengerIndex++;
            cap--;
        }

        lastBusTime = time;
        capLeft = cap;
    }

    // Step 2: Determine candidate time
    int candidateTime;
    if (capLeft > 0) 
    {
        candidateTime = lastBusTime;
    } 
    else 
    {
        candidateTime = passengers[passengerIndex - 1];
    }

    // Step 3: Store passenger times in a set
    unordered_set<int> passengerSet(passengers.begin(), passengers.end());

    // Step 4: Adjust candidate time to avoid conflict
    while (passengerSet.count(candidateTime)) 
    {
        candidateTime--;
    }

    return candidateTime;
}

/// Contain Duplicates III

/// Space Complexity - O(n) 
/// Time Complexity - O(n)      
bool containsNearbyAlmostDuplicate(vector<int>& nums, int indexDiff, int valueDiff) 
{
    if (indexDiff <= 0 || valueDiff < 0) return false;

    set<long long> window;

    for (int i = 0; i < nums.size(); i++) 
    {

        long long num = nums[i];

        // Find the smallest number >= num - valueDiff
        auto it = window.lower_bound(num - valueDiff);

        // Check if it lies within [num - valueDiff, num + valueDiff]
        if (it != window.end() && *it <= num + valueDiff) 
        {
            return true;
        }

        // Insert current number
        window.insert(num);

        // Maintain sliding window of size indexDiff
        if (i >= indexDiff)
        {
            window.erase((long long)nums[i - indexDiff]);
        }
    }

    return false;
}

/// Candy

/// Space Complexity - O(n) 
/// Time Complexity - O(n)
int candy(vector<int>& ratings) 
{
    int n = ratings.size();
    if (n == 0) return 0;

    int totalCandies = 1;
    vector<int> candies(n, 0);
    candies[0] = 1;

    for (int i = 1; i < n; i++) 
    {
        if (ratings[i] > ratings[i - 1]) 
        {
            // If current child has higher rating than previous,
            // give one more candy than the previous child
            candies[i] = candies[i - 1] + 1;
            totalCandies += candies[i];
        } 
        else if (ratings[i] == ratings[i - 1]) 
        {
            // Equal rating → 1 candy
            candies[i] = 1;
            totalCandies += 1;
        } 
        else 
        {
            // Lower rating → start with 1 candy
            candies[i] = 1;
            totalCandies += 1;

            // Now fix the previous sequence if needed
            int j = i;
            while (j > 0 && ratings[j - 1] > ratings[j] && candies[j - 1] == candies[j]) 
            {
                totalCandies -= candies[j - 1];
                candies[j - 1] = candies[j] + 1;
                totalCandies += candies[j - 1];
                j--;
            }
        }
    }

    return totalCandies;
}

/// Count the Number of Substrings With Dominant Ones

/// Space Complexity - O(n) 
/// Time Complexity - O(n^2)
int numberOfSubstrings(string str) 
{
    int n = str.length();

    vector<int> oneCountCum(n, 0);
    oneCountCum[0] = (str[0] == '1') ? 1 : 0;

    for(int i=1; i<n; i++) 
    {
        oneCountCum[i] = oneCountCum[i - 1] + ((str[i] == '1') ? 1 : 0);
    }

    int result = 0;
    for(int i=0; i<n; i++) 
    {
        for(int j=i; j<n; j++) 
        {
            int oneCount  = oneCountCum[j] - (i - 1 >= 0 ? oneCountCum[i - 1] : 0);
            int zeroCount = (j - i + 1) - oneCount;

            if((zeroCount * zeroCount) > oneCount) 
            {
                //skip j to avoid waste indices
                int wasteIndices = (zeroCount * zeroCount) - oneCount;
                j += wasteIndices - 1;
            } 
            else if((zeroCount * zeroCount) == oneCount) 
            {
                result += 1;
            } 
            else
            {   //(zeroCount * zeroCount) < oneCount
                //[i....j] is a valid substring
                result += 1;

                //try to see how much j can shift to right until substring remains dominant
                int k = sqrt(oneCount) - zeroCount;
                int next = j + k;

                if(next >= n) { //out of bound, means all indices are valid
                    result += (n - j - 1);
                    break; //early break
                } 
                else 
                {
                    result += k;
                }
                j = next;
            }
        }
    }

    return result;

}

/// Minimum Operations to Make Array Elements Zero

/// Space Complexity - O(1) 
/// Time Complexity - O(Q log R)
long long stepsum(long long n) 
{
    if (n <= 0) return 0;
    long long res = 0, base = 1, step = 1;

    while (base <= n) 
    {
            long long cnt = min(n, base * 4 - 1) - base + 1;
            res += cnt * step;
            base *= 4;
            step++;
    }
    return res;
}

long long minOperations(vector<vector<int>>& queries) 
{
    long long ans = 0;
    for (auto &q : queries) 
    {
        long long l = q[0], r = q[1];
        long long total = stepsum(r) - stepsum(l - 1);
        ans += (total + 1) / 2;
    }
    return ans;
}

/// Sum of Subsequence Width

/// Space Complexity - O(1)
/// Time Complexity - O(nlogn) 
int sumSubseqWidths(vector<int> arr)
{
    sort(arr.begin(), arr.end());
    int res = 0;
    int n = arr.size();
    int c = 1;

    for (int i=0; i<n; i++)
    {
        res += (arr[i] * c  - arr[n - i - 1] * c);
        c = c * 2;
    }       
    return res;
}

/// Sell Diminishing-Valued Colored Balls

/// Space Complexity - O(1)
/// Time Complexity - O(nlogn) 
int maxProfit(vector<int>& inventory, int orders) 
{
    // Sort in descending order
    sort(inventory.rbegin(), inventory.rend());

    long long profit = 0;
    long long colors = 1;          // how many colors at same level
    int i = 0;

    while (orders > 0) 
    {
        long long curr = inventory[i];
        long long next = (i + 1 < inventory.size()) ? inventory[i + 1] : 0;

        // balls we can sell if we drop all "colors" from curr to next
        long long canSell = colors * (curr - next);

        if (canSell <= orders) 
        {
            // sell full layers
            profit += colors * (
                (curr * (curr + 1)) / 2 -
                (next * (next + 1)) / 2
            );
            orders -= canSell;
        } 
        else 
        {
            // sell partially
            long long full = orders / colors;
            long long rem  = orders % colors;

            long long low = curr - full;

            profit += colors * (
                (curr * (curr + 1)) / 2 -
                (low * (low + 1)) / 2
            );
            profit += rem * low;

            orders = 0;
        }

        colors++;
        i++;
    }
    return profits;
}

/// Construct the Lexicographically Largest Valid Sequence

/// Space Complexity - O(n * 2) 
/// Time Complexity - O(n * n!) 
bool Get_Number(vector<int>& ans, vector<bool>& visit, int idx)
{
    if(idx >= ans.size())
    {
        return true;
    }
    if(ans[idx] > 0)
    {
        return Get_Number(ans, visit, idx + 1);
    }

    for(int i=visit.size()-1; i>=1; i--)
    {
        if(visit[i] == false)
        {
            if(i != 1 && (i + idx >= ans.size() || ans[i + idx] > 0))
            {
                continue;
            }
            visit[i] = true;
            ans[idx] = i;
            if(i != 1)
            {
                ans[idx + i] = i;
            }
            if(Get_Number(ans, visit, idx + 1) == true)
            {
                return true;
            }
            visit[i] = false;
            ans[idx] = 0;
            if(i != 1)
            {
                ans[idx + i] = 0;
            }
        }
    }
    return false;
}

vector<int> constructDistancedSequence(int n)
{
    vector<bool> visit(n + 1, false);
    vector<int> ans(2 * n - 1, 0);
    Get_Number(ans, visit, 0);
    return ans;
}

/// Minimum Number of Operations to Make All Array Elements Equal To 1

/// Space Complexity - O(n) 
/// Time Complexity - O(n)
int minOperations(vector<int>& nums) 
{
    int n = nums.size();
    int num1 = 0, overall_g = 0;

    for (int x : nums) {
        if (x == 1) num1++;
        overall_g = gcd(overall_g, x);
    }

    if (num1 > 0) return n - num1;
    if (overall_g > 1) return -1;

    int min_len = n;
    for (int i = 0; i < n; i++) 
    {
        int g = nums[i];
       
        for (int j = i + 1; j < n; j++) 
        {
            g = gcd(g, nums[j]);
            if (g == 1) 
            {
                min_len = min(min_len, j - i + 1);
                break;
            }
        }
    }

    return min_len + n - 2;
}

/// Find the Minimum Amount of Time to Brew Potions

/// Space Complexity - O(n) 
/// Time Complexity - O(n * m)
long long minTime(vector<int>& skill, vector<int>& mana) 
{
    int n = skill.size();
    int m = mana.size();

    vector<long long> finishTime(n, 0); // finishTime[i] = when wizard i finishes current potion

    for (int j=0; j<m; j++) 
    {
        finishTime[0] += 1LL * mana[j] * skill[0];

        for (int i=1; i<n; i++) 
        {
            finishTime[i] = max(finishTime[i - 1], finishTime[i]) + 1LL * mana[j] * skill[i];
        }
            
        for (int i=n-1; i>0; i--)
        {
            finishTime[i - 1] = finishTime[i] - 1LL * mana[j] * skill[i];
        }
    }

    return finishTime[n-1];
}

/// Minimum Sum of Squared Difference

/// Space Complexity - O(N) 
/// Time Complexity - O(N) where N = 1e5 
int minSumSquareDiff(vector<int>& nums1, vector<int>& nums2, int k1, int k2)
{
    int N = 1e5;
    vector<int> cnt(N + 1, 0);
    for (int j=0; j<nums1.size(); j++)
    {
        cnt[abs(nums1[j] - nums2[j])]++;
    }
    int operations = k1 + k2;

    for(int dif=N; dif>0; dif--)
    {
        if(cnt[dif] == 0)
        {
            continue;
        }
        if(operations >= cnt[dif])
        {
            cnt[dif - 1] += cnt[dif];
            operations -= cnt[dif];
            cnt[dif] = 0;
        }
        else
        {
            cnt[dif - 1] += operations;
            cnt[dif] -= operations;
            operations = 0;
            break;
        }
    }

    int ans = 0;
    for(int j=1; j<=N; j++)
    {
        if(cnt[j] > 0)
        {
            ans += (j * j * cnt[j]);
        }
    }
    return ans;
}

/// Put Marbles in Bags 

/// Space Complexity - O(n) 
/// Time Complexity - O(nlogn)
long long putMarbles(vector<int>& weights, int k) 
{
    vector<int> pairSums;
    for(int i=0; i<weights.size()-1; i++)
    {
        pairSums.push_back(weights[i] + weights[i + 1]);
    }
    sort(pairSums.begin(), pairSums.end());

    long long res = 0;
    for(int i=0; i<k-1; i++)
    {
        res -= pairSums[i];
        res += pairSums[weights.size() - 2 - i];
    }
    return res;
}

/// Minimum Number of People to Teach

/// Space Complexity - O(people * language) 
/// Time Complexity - O(people * language)
int minimumTeachings(int n, vector<vector<int>>& languages, vector<vector<int>>& friendships) {
    int m = languages.size(); // number of people

    // Store languages per person
    vector<unordered_set<int>> personLang(m);
    int maxLang = 0;
    for (int i = 0; i < m; i++) 
    {
        for (int lang : languages[i]) 
        {
            personLang[i].insert(lang);
            maxLang = max(maxLang, lang);
        }
    }

    // Step 1: find candidates who cannot communicate
    unordered_set<int> candidates;
    for (auto& f : friendships) 
    {
        int u = f[0] - 1;
        int v = f[1] - 1;
        bool canTalk = false;
        for (int lang : personLang[u]) 
        {
            if (personLang[v].find(lang) != personLang[v].end()) 
            {  
                canTalk = true;
                break;
            }
        }
        if (!canTalk) 
        {
            candidates.insert(u);
            candidates.insert(v);
        }
    }

    if (candidates.empty()) return 0;

    // Step 2: try teaching each language
    int res = INT_MAX;
    for (int lang = 1; lang <= maxLang; lang++) 
    {
        int alreadyKnow = 0;
        for (int person : candidates) 
        {
            if (personLang[person].find(lang) != personLang[person].end()) 
            { 
                alreadyKnow++;
            }
        }
        res = min(res, (int)candidates.size() - alreadyKnow);
    }
    return res;
}

/// Count the Number of Powerful Integers

/// Space Complexity - O(1)
/// Time Complexity - O(n - m) * log(prefixLength) → where n = length of finish, m = length of suffix
long long countPowerfulNumbers(const string& numStr, const string& suffix, int maxDigit) 
{
    if (numStr.length() < suffix.length())
    {
        return 0;
    }

    long long count = 0;
    string trailingPart = numStr.substr(numStr.length() - suffix.length());
    int prefixLength = numStr.length() - suffix.length();

    for (int i = 0; i < prefixLength; i++)
    {
        int digit = numStr[i] - '0';

        if (digit <= maxDigit) 
        {
            count += digit * pow(maxDigit + 1, prefixLength - i - 1);
        } 
        else 
        {
            count += pow(maxDigit + 1, prefixLength - i);
            return count;
        }
    }

    if (trailingPart >= suffix) 
    {
        count += 1;
    }

    return count;
}

long long numberOfPowerfulInt(long long start, long long finish, int maxDigit, const string& suffix) 
{
    string startStr = to_string(start - 1);
    string finishStr = to_string(finish);

    return countPowerfulNumbers(finishStr, suffix, maxDigit) - countPowerfulNumbers(startStr, suffix, maxDigit);
}

/// Sieve of Eratosthenes       

/// Space Complexity - O(n) 
/// Time Complexity - O(n * log(log(n)))    
vector<int> sieveOfEratosthenes(int n)
{
    vector<int> v;
    int* arr = new int[n+1];
    for(int i=0; i<=n; i++)
    {
        arr[i] = 0;
    }
    for(int i=2; i<=n; i++)
    {
        if(arr[i] == 0)
        {
            for(int j=i*i; j<=n; j+=i)
            {
                arr[j] = 1;
            }
        }
    }
    for(int i=2; i<=n; i++)
    {
        if(arr[i] == 0)
        {
            v.push_back(i);
        }
    }
    return v;
}

/// Find GCD Of 2 Numbers  (Euclid Algorithm)    

/// Space Complexity - O(1) 
/// Time Complexity - O(log2(max(a,b)))
int Find_GCD(int a, int b)
{
    if(b > a)
    {
        return Find_GCD(b, a);
    }
    if(b == 0)
    {
        return a;
    }
    return Find_GCD(b, a % b);
}

/// Count Number Of Divisors Of N Factorial

/// Space Complexity - O(1) 
/// Time Complexity - 0(SizeOfP)
int Factorial_Divisors(int n)
{
    vector<int> prime = sieveOfEratosthenes(n);
    int result = 1;
    for(int i=0; i<prime.size(); i++)
    {
        int p = prime[i];
        int exp = 0;
        while(p <= n)
        {
            exp = exp + (n / p);
            p = p * prime[i];
        }
        result = result * (exp + 1);
    }
    return result;
}

/// Count Number Of Divisors Of Multiplication Of Array Elements

/// Space Complexity - O(n) 
/// Time Complexity - 0(n * SizeOfP)
int Count_Divisors_Multiply(int* arr, int n)
{
    int largest = *max_element(arr, arr + n);
    vector<int> prime = sieveOfEratosthenes(largest);
    unordered_map<int,int> mp;
    for(int i=0; i<n; i++)
    {
        for(int j=0; j<prime.size(); j++)
        {
            while(arr[i] > 1 && arr[i] % prime[j] == 0)
            {
                arr[i] = arr[i] / prime[j];
                mp[prime[j]]++;
            }
        }
        if(arr[i] != 1)
        {
            mp[arr[i]]++;
        }
    }
    int count = 1;
    auto it = mp.begin();
    while(it != mp.end())
    {
        int temp = it->second + 1;
        count = count * temp;
        it++;
    }
    return count;
}

/// Trailing zeros in factorial

/// Space Complexity - O(1) 
/// Time Complexity - 0(log base(5) n)
int trailingZeroes(int n)
{
    int count = 0;
    while(n >= 1)
    {
        count = count + (n / 5);
        n = n / 5;
    }
    return count;
}

/// Cube Free Number

/// Space Complexity - O(n) 
/// Time Complexity - 0(n)
vector<int> Get_Cube_Free_Numbers(int n)
{
    vector<int> output;
    bool cubFree[n + 1];
    for(int i=0; i<=n; i++)
    {
        cubFree[i] = true;
    }
    for(int i=2; i*i*i<=n; i++)  /// i >= 2 to i <= cubeRoot(n)
    {
        if(cubFree[i] == true)
        {
            for(int j=1; i*i*i*j<=n; j++) /// j >= 1 to j <= n / i^3
            {
                cubFree[i*i*i*j] = false;
            }
        }
    }
    for(int i=1; i<=n; i++)
    {
        if(cubFree[i] == true)
        {
            output.push_back(i);
        }
    }
    return output;
}

/// Find Recurring Sequence in a Fraction
/// Simple Fraction Avoid Repetition After Decimal

/// Space Complexity - O(n) 
/// Time Complexity - O(n)
string fractionToDecimal(int num, int deno)
{
    string ans = "";
    int quo = num / deno;
    ans = ans + to_string(quo);
    int rem = num % deno;
    if(rem == 0)
    {
        return ans;
    }
    else
    {
        ans = ans + '.';
        unordered_map<int,int> mp;
        while(rem != 0)
        {
            if(mp.find(rem) != mp.end())
            {
                string temp1 = ans.substr(0, mp[rem]);
                string temp2 = ans.substr(mp[rem]);
                ans = temp1 + '(' + temp2 + ')';
                return ans;
            }
            mp[rem] = ans.size();
            rem = rem * 10;
            quo = rem / deno;
            rem = rem % deno;
            ans = ans + to_string(quo);
        }
    }
    return ans;
}

/// Add Two Numbers From Any Base

/// Space Complexity - O(1) 
/// Time Complexity - O(max(A, B, C))
int Add_Numbers_To_Any_Base(int A, int B, int Base)
{
    int C = 0;
    int pos = 1;
    int ans = 0;
    while(A >= 1 || B >= 1 || C >= 1)
    {
        int D1 = A % 10;
        int D2 = B % 10;

        A = A / 10;
        B = B / 10;

        int D = D1 + D2 + C;
        C = D / Base;
        D = D % Base;

        ans = ans + (pos * D);
        pos = pos * Base;
    }
    return ans;
}

/// Subtract Two Numbers From Any Base

/// Space Complexity - O(1) 
/// Time Complexity - O(max(B))
int Subtract_Numbers_To_Any_Base(int A, int B, int base) 
{
    int C = 0;
    int pos = 1;
    int ans = 0;
    while(B >= 1)
    {
        int D1 = A % 10;
        int D2 = B % 10;

        A = A / 10;
        B = B / 10;

        int D = 0;
        D2 = D2 + C;
        if(D2 >= D1)
        {
            C = 0;
            D = D2 - D1;
        }
        else
        {
            C = -1;
            D = D2 + base - D1;
        }

        ans = ans + (pos * D);
        pos = pos * base;
    }
    return ans;
}

/// Excel Sheet Column

/// Space Complexity - O(1) 
/// Time Complexity - O(log base(26) n)
string ExcelColumn(int n)
{
    string res = "";
    while(n > 0)
    {
        int rem = n % 26;
        if(rem == 0)
        {
            res = 'Z' + res;
            n = n / 26 - 1;
        }
        else
        {
            char temp = 'A' + rem - 1;
            res = temp + res;
            n = n / 26;
        }
    }
    return res;
}

/// Excel Sheet Column Number

/// Space Complexity - O(1) 
/// Time Complexity - O(n)
int titleToNumber(string str)
{
    int n = str.size();
    int prev = 1;
    int res = 0;
    for(int i=n-1; i>=0; i--)
    {
        int temp = prev * (str[i] - 'A' + 1);
        res += temp;
        prev *= 26;
    }
    return res;
}

/// Find the Maximum Length of Valid Subsequence I

/// Space Complexity - O(1) 
/// Time Complexity - O(n * 4) 
int maximumLength(vector<int>& nums)
{
    int res = 0;
    vector<vector<int>> patterns = {
        {0, 0},
        {0, 1},
        {1, 0},
        {1, 1}
    };

    for (const auto& pattern : patterns)
    {
        int cnt = 0;
        for (int num : nums)
        {
            if (num % 2 == pattern[cnt % 2])
            {
                cnt++;
            }
        }
        res = max(res, cnt);
    }
    return res;
}

/// Nth number made of prime digits

/// Space Complexity - O(1) 
/// Time Complexity - O(log base(4) n)
int primeDigits(int n)
{
    string res;
    while(n != 0)
    {
        int k = n % 4;
        if(k == 1)
        {
            res = res + '2';
        }
        else if(k == 2)
        {
            res = res + '3';
        }
        else if(k == 3)
        {
            res = res + '5';
        }
        else
        {
            res = res + '7';
            n--;
        }
        n = n / 4;
    }
    reverse(res.begin(), res.end());
    return stoi(res);
}

/// Count the Number of Infection Sequences

/// Space Complexity - O(n) 
/// Time Complexity - O(n)  
long long modExp(long long base, long long exp) 
{
    long long res = 1;
    while (exp > 0) 
    {
        if (exp & 1) res = (res * base) % mod;
        base = (base * base) % mod;
        exp >>= 1;
    }
    return res;
}

vector<long long> precomputeFactorials(int n) 
{
    vector<long long> fact(n + 1);
    fact[0] = 1;
    for (int i = 1; i <= n; i++) 
    {
        fact[i] = (fact[i - 1] * i) % mod;
    }
    return fact;
}

vector<long long> precomputeInverseFactorials(int n, vector<long long>& fact) 
{
    vector<long long> invFact(n + 1);
    invFact[n] = modExp(fact[n], mod - 2); // Fermat inverse
    for (int i = n - 1; i >= 0; i--) 
    {
        invFact[i] = (invFact[i + 1] * (i + 1)) % mod;
    }
    return invFact;
}

int numberOfSequence(int n, vector<int>& sick)
{
    auto factorials = precomputeFactorials(n);
    auto inverseFactorials = precomputeInverseFactorials(n, factorials);

    int m = sick.size();
    vector<int> segments(m + 1);

    // Left segment
    segments[0] = sick[0];

    // Middle segments
    for (int i = 1; i < m; i++) 
    {
        segments[i] = sick[i] - sick[i - 1] - 1;
    }

    // Right segment
    segments[m] = n - 1 - sick[m - 1];

    int totalHealthy = 0;
    for (int len : segments) 
    {
        totalHealthy += len;
    }

    long long ans = factorials[totalHealthy];

    // Divide by factorials of each segment
    for (int len : segments) 
    {
        ans = (ans * inverseFactorials[len]) % mod;
    }

    // Multiply by 2^(len - 1) for middle segments
    for (int i = 1; i < m; i++) 
    {
        if (segments[i] > 0) 
        {
            ans = (ans * modExp(2, segments[i] - 1)) % mod;
        }
    }

    return (int) ans;
}

/// Count the Number of Arrays with K Matching Adjacent Elements

/// Space Complexity - O(n) 
/// Time Complexity - O(n)  
long long nCr(int n, int r, vector<long long>& fact, vector<long long>& invFact) 
{
    if (r < 0 || r > n) return 0;
    return (((fact[n] * invFact[r]) % mod) * invFact[n - r]) % mod;
}

int countGoodArrays(int n, int m, int k) 
{
    vector<long long> factorials = precomputeFactorials(n);
    vector<long long> inverseFactorials = precomputeInverseFactorials(n, factorials);

    long long pairs = nCr(n - 1, k, factorials, inverseFactorials);

    long long result = modExp(m - 1, n - k - 1);
    result = (result * m) % mod;
    result = (result * pairs) % mod;

    return (int) result;
}

/// Count All Valid Pickup and Delivery Options

/// Space Complexity - O(1) 
/// Time Complexity - O(n)           
int countOrders(int n) 
{
    long long result = 1;

    for (int i = 2; i <= n; i++) 
    {
        // Number of available positions to insert Pickup(i)
        int slots = (i - 1) * 2 + 1;

        // Number of valid ways to place Pickup(i) and Delivery(i)
        long long ways = (1LL * slots * (slots + 1)) / 2;

        result = (result * ways);
    }

    return (int)result;
} 

/// Distribute Candies Among Children II

/// Space Complexity - O(1) 
/// Time Complexity - O(n^2)
long long distributeCandies(int n, int limit)
{
    long long ans = 0;

    for (int a = 0; a <= min(limit, n); a++) 
    {
        for (int b = 0; b <= min(limit, n - a); b++) 
        {
            int c = n - a - b;
            if(a + b + c == n) 
            {
                ans++;
            }
        }
    }
    return ans;
}

/// Time Complexity - O(n)
long long distributeCandies(int n, int limit) 
{
    long long ans = 0;

    for (int i = 0; i <= min(n, limit); i++) 
    {
        int left  = max(0, n - i - limit);
        int right = min(limit, n - i);

        if (left <= right) 
        {
            ans += (right - left + 1);
        }
    }

    return ans;
}

/// Minimum Pair Removal to Sort Array II

/// Space Complexity - O(n) 
/// Time Complexity - O(n)
int minimumPairRemoval(vector<int>& nums) 
{
    int n = nums.size();

    // Use long long array to avoid overflow
    vector<long long> values(n);
    for (int i = 0; i < n; i++) 
    {
        values[i] = nums[i];
    }

    // Stores {sum of adjacent pair, left index of the pair}
    set<pair<long long, int>> minPairSet;

    // Doubly linked list using index arrays
    vector<int> prevIndex(n);
    vector<int> nextIndex(n); 
    for (int i = 0; i < n; i++) 
    {
        prevIndex[i] = i - 1;
        nextIndex[i] = i + 1;
    }

    // Count number of decreasing (bad) adjacent pairs
    int badPairs = 0;
    for (int i = 0; i < n - 1; i++) 
    {
        if (values[i] > values[i + 1]) 
        {
            badPairs++;
        }
        minPairSet.insert({values[i] + values[i + 1], i});
    }

    int operations = 0;

    while (badPairs > 0) 
    {
        // Pick the adjacent pair with minimum sum (leftmost by index)
        auto it = minPairSet.begin();
        int left = it->second;
        int right = nextIndex[left];
        minPairSet.erase(it);

        int leftNeighbor  = prevIndex[left];
        int rightNeighbor = nextIndex[right];

        // Remove the bad pair (left, right) if it was decreasing
        if (values[left] > values[right]) 
        {
            badPairs--;
        }

        long long mergedValue = values[left] + values[right];

        // Check effect on left neighbor
        // (leftNeighbor, left) -> (leftNeighbor, mergedValue)
        if (leftNeighbor >= 0) 
        {
            bool wasBadBefore = values[leftNeighbor] > values[left];
            bool isBadAfter   = values[leftNeighbor] > mergedValue;

            if (wasBadBefore && !isBadAfter) 
            {
                badPairs--;   // disorder fixed
            }
            else if (!wasBadBefore && isBadAfter) 
            {
                badPairs++;   // new disorder created
            }
        }

        // Check effect on right neighbor
        // (right, rightNeighbor) -> (mergedValue, rightNeighbor)
       if (rightNeighbor < n) 
       {
            bool wasBadBefore = values[right] > values[rightNeighbor];
            bool isBadAfter   = mergedValue > values[rightNeighbor];

            if (wasBadBefore && !isBadAfter) 
            {
                badPairs--;   // disorder fixed
            }
            else if (!wasBadBefore && isBadAfter) 
            {
                badPairs++;   // new disorder created
            }
        }

        // Remove old adjacent sums and insert new ones
        if (leftNeighbor >= 0) 
        {
            minPairSet.erase({values[leftNeighbor] + values[left], leftNeighbor});
            minPairSet.insert({values[leftNeighbor] + mergedValue, leftNeighbor});
        }

        if (rightNeighbor < n) 
        {
            minPairSet.erase({values[right] + values[rightNeighbor], right});
            minPairSet.insert({mergedValue + values[rightNeighbor], left});
            prevIndex[rightNeighbor] = left;
        }

        // Update linked list
        nextIndex[left] = rightNeighbor;
        values[left] = mergedValue;

        operations++;
    }

    return operations;
}


/// Minimum Number of Food Buckets to Feed the Hamsters

/// Space Complexity - O(n) 
/// Time Complexity - O(n)
int minimumBuckets(string n) 
{
    int len = n.size();

    for (int i = 0; i < len; i++) 
    {
        if (n[i] == 'H') 
        {

            // If left already has a bucket, this hamster is covered
            if (i - 1 >= 0 && n[i - 1] == 'B') 
            {
                continue;
            }

            // Prefer placing bucket on the right
            if (i + 1 < len && n[i + 1] == '.') 
            {
                n[i + 1] = 'B';
            }
            // Otherwise place bucket on the left
            else if (i - 1 >= 0 && n[i - 1] == '.') 
            {
                n[i - 1] = 'B';
            }
            // No valid placement
            else 
            {
                return -1;
            }
        }
    }

    int count = 0;
    for (char c : n) {
        if (c == 'B') count++;
    }

    return count;
}

/// Divide An Array Into Subarrays With Minimum Cost II

/// Space Complexity - O(n) 
/// Time Complexity - O(n)
multiset<int> left;
multiset<int> right;
long long leftSum = 0;

void addNumber(int x, int k) 
{
    left.insert(x);
    leftSum += x;

    if (left.size() > k) 
    {
        auto it = prev(left.end());
        leftSum -= *it;
        right.insert(*it);
        left.erase(it);
    }
}

void removeNumber(int x) 
{
    auto itLeft = left.find(x);
    if (itLeft != left.end()) 
    {
        leftSum -= x;
        left.erase(itLeft);

        if (!right.empty()) 
        {
            auto itRight = right.begin();
            leftSum += *itRight;
            left.insert(*itRight);
            right.erase(itRight);
        }
    } 
    else 
    {
        right.erase(right.find(x));
    }
}

long long minimumCost(vector<int>& nums, int k, int dist) 
{
    int n = nums.size();
    if (n == 0) return 0;

    k--; // nums[0] is always included

    left.clear(); right.clear();
    leftSum = 0;

    for (int i = 1; i <= min(dist + 1, n - 1); i++) 
    {
        addNumber(nums[i], k);
    }

    long long answer = nums[0] + leftSum;

    for (int l = 1, r = dist + 2; r < n; l++, r++) 
    {
        removeNumber(nums[l]);
        addNumber(nums[r], k);
        answer = min(answer, nums[0] + leftSum);
    }

    return answer;
}

/// Maximum Points After Enemy Battles

/// Space Complexity - O(1) 
/// Time Complexity - O(n)
long long maximumPoints(vector<int>& enemyEnergies, int currentEnergy) 
{
    long long minEnergy = enemyEnergies[0];
    long long totalEnemyEnergy = 0;
    
    // 1. Find the weakest enemy and the sum of all energies
    for (int energy : enemyEnergies) 
    {
        if (energy < minEnergy) 
        {
            minEnergy = energy;
        }
        totalEnemyEnergy += energy;
    }
    
    // 2. If we can't even beat the weakest enemy once, we can't do anything.
    if (currentEnergy < minEnergy) 
    {
        return 0;
    }
    
    // 3. Calculate our maximum possible energy pool.
    // We take our starting energy, add the energy of ALL enemies, 
    // and subtract the weakest enemy (since we can't absorb the one we are attacking).
    long long maxPossibleEnergy = currentEnergy + totalEnemyEnergy - minEnergy;
    
    // 4. Spend all that energy on the weakest enemy to farm points.
    return maxPossibleEnergy / minEnergy;
}

long long findMaxMinimum(const vector<int>& flowers, const vector<long long>& pref, int num_incomplete, long long rem_flowers, int target) 
{
    long long left = flowers[0];
    long long right = target - 1; 
    long long best_min = flowers[0];

    while (left <= right) 
    {
        long long mid = left + (right - left) / 2;
        
        int idx = lower_bound(flowers.begin(), flowers.begin() + num_incomplete, mid) - flowers.begin();
        
        // UPDATED: Using the 0-indexed prefix sum safely
        long long existing_flowers = (idx > 0) ? pref[idx - 1] : 0;
        long long req = 1LL * idx * mid - existing_flowers;
        
        if (req <= rem_flowers) {
            best_min = mid;       
            left = mid + 1;       
        } else {
            right = mid - 1;      
        }
    }
    
    return best_min;
}

long long maximumBeauty(vector<int>& flowers, long long newFlowers, int target, int full, int partial) 
{
    int n = flowers.size();
    
    // 1. Cap all existing flowers at the target because excess doesn't add beauty
    for (int i = 0; i < n; ++i) 
    {
        if (flowers[i] > target) 
        {
            flowers[i] = target;
        }
    }
    
    // 2. Sort to easily pick the most efficient gardens to complete
    sort(flowers.begin(), flowers.end());

    // Edge case: Everything is already complete
    if (flowers[0] == target) 
    {
        return 1LL * n * full; 
    }

    // 3. Build a prefix sum array to quickly calculate flower costs
    vector<long long> pref(n, 0);
    pref[0] = flowers[0];
    for (int j = 1; j < n; ++j) 
    {
        pref[j] = pref[j - 1] + flowers[j];
    }

    long long max_beauty = 0;

    // 4. Iterate 'num_complete' counting UP from 0 to n
    for (int num_complete = 0; num_complete <= n; ++num_complete) {
        
        // The 0-based index where our "complete" gardens begin.
        // (e.g., if n=4 and num_complete=1, we complete garden at index 3)
        int split_idx = n - num_complete; 
        
        long long cost_complete = 0;
        
        if (num_complete > 0) 
        {
            // Sum of flowers already planted in the gardens we want to complete
            // We must use a ternary operator to prevent checking pref[-1]
            long long existing_flowers = pref[n - 1] - (split_idx > 0 ? pref[split_idx - 1] : 0);
            
            cost_complete = 1LL * num_complete * target - existing_flowers;
        }

        // If it costs more than we have, skip this scenario
        if (cost_complete > newFlowers) continue;

        long long rem = newFlowers - cost_complete;

        // If we decided to make ALL gardens complete
        if (num_complete == n) 
        {
            max_beauty = max(max_beauty, 1LL * num_complete * full);
            continue;
        }

        // 5. Find the best minimum. 
        // split_idx happens to be the exact number of incomplete gardens.
        long long best_min = findMaxMinimum(flowers, pref, split_idx, rem, target);

        // Calculate total beauty
        long long current_beauty = 1LL * num_complete * full + best_min * partial;
        max_beauty = max(max_beauty, current_beauty);
    }

    return max_beauty;
}
