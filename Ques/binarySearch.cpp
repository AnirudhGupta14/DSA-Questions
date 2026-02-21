#include<bits/stdc++.h>
using namespace std;

/// Kth Missing Positive Number

/// Space Complexity - O(1)
/// Time complexity - O(logn)
int Binary_Search(vector<int>& arr, int k)
{
    int n = arr.size();
    int si = 0;
    int ei = n - 1;
    while(si <= ei)
    {
        int mid = (si + ei) / 2;
        int miss = arr[mid] - (mid + 1);
        if(miss < k)
        {
            si = mid + 1;
        }
        else
        {
            ei = mid - 1;
        }
    }
    return si;
}

int findKthPositive(vector<int>& arr, int k)
{
    int idx = Binary_Search(arr, k);
    return (idx + k);
}

/// Two Sum II - Input Array Is Sorted

/// Space Complexity - O(1)
/// Time complexity - O(n)
vector<int> twoSum(vector<int>& numbers, int target)
{
    int left = 0;
    int right = numbers.size() - 1;

    while (left < right) 
    {
        int total = numbers[left] + numbers[right];

        if (total == target) 
        {
            return {left + 1, right + 1};
        } 
        else if (total > target) 
        {
            right--;
        } 
        else 
        {
            left++;
        }
    }
    return {-1, -1}; 
}

/// Snapshot Array
class SnapshotArray
{
    public:
    int snap_id;
    vector<vector<pair<int,int>>> snapshot;

    SnapshotArray(int len)
    {
        snap_id = 0;
        snapshot.resize(len);
        for(int i=0; i<len; i++)
        {
            snapshot[i].push_back({0, snap_id});
        }
    }

    void set(int idx, int val)
    {
        snapshot[idx].push_back({val, snap_id});
    }

    int snap()
    {
        int count = snap_id;
        snap_id++;
        return count;
    }

    int get(int idx, int snap_id)
    {
        vector<pair<int,int>>& arr  = snapshot[idx];
        int si = 0;
        int ei = arr.size() - 1;
        int answer = -1;
        while(si <= ei)
        {
            int mid = (si + ei) / 2;
            if(arr[mid].second <= snap_id)
            {
                answer = mid;
                si = mid + 1;
            }
            else
            {
                ei = mid - 1;
            }
        }
        return arr[answer].first;
    }
};

/// Farthest Element to right which is smaller than current element

/// Space Complexity - O(n)
/// Time complexity - O(nlogn)
vector<int> Get_Farthest_Element(vector<int> arr, int n)
{
    vector<int> res(n, -1);

    vector<int> suffix(n);
    suffix[n - 1] = arr[n - 1];
    for(int i=n-2; i>=0; i--)
    {
        suffix[i] = min(arr[i], suffix[i + 1]);
    }

    for(int i=0; i<n; i++)
    {
        int low = i + 1;
        int high = n - 1;
        int ans = -1;
        while(low <= high)
        {
            int mid = (low + high) / 2;
            if(suffix[mid] < arr[i])
            {
                ans = mid;
                low = mid + 1;
            }
            else
            {
                high = mid - 1;
            }
        }
        res[i] = ans;
    }
    return res;
}

/// Maximum Width Ramp

/// Space Complexity - O(n)
/// Time complexity - O(nlogn)
int maxWidthRamp(vector<int>& arr) 
{
    vector<int> temp(arr.size(), 0);
    temp[arr.size() - 1] = arr[arr.size() - 1];

    for(int i=arr.size()-2; i>=0; i--)
    {
        temp[i] = max(temp[i + 1], arr[i]);
    } 

    int res = 0;
    for(int i=0; i<arr.size(); i++)
    {
        int si = i + 1;
        int ei = arr.size() - 1;
        while(si <= ei)
        {
            int mid = (si + ei) / 2;
            if(arr[i] <= temp[mid])
            {
                res = max(res, mid - i);
                si = mid + 1;
            }
            else
            {
                ei = mid - 1;
            }
        }
    }
    return res;
}

/// First and last occurrences of X

/// Space Complexity - O(1)
/// Time Complexity - O(logn)
int First_Occurrence(vector<int>& arr, int x, int n)
{
    int low = 0;
    int high = n - 1;
    int res = -1;
    while(low <= high)
    {
        int mid = (low + high) / 2;
        if(arr[mid] < x)
        {
            low = mid + 1;
        }
        else if(arr[mid] > x)
        {
            high = mid - 1;
        }
        else
        {
            res = mid;
            high = mid - 1;
        }
    }
    return res;
}

int Last_Occurrence(vector<int>& arr, int x, int n)
{
    int low = 0;
    int high = n - 1;
    int res = -1;
    while(low <= high)
    {
        int mid = (low + high) / 2;
        if(arr[mid] < x)
        {
            low = mid + 1;
        }
        else if(arr[mid] > x)
        {
            high = mid - 1;
        }
        else
        {
            res = mid;
            low = mid + 1;
        }
    }
    return res;
}

vector<int> firstAndLast(vector<int>& arr, int n, int x)
{
    vector<int> v;
    int first = First_Occurrence(arr, x, n);
    int last = Last_Occurrence(arr, x, n);
    if(first == -1 || last == -1)
    {
        v.push_back(-1);
    }
    else
    {
        v.push_back(first);
        v.push_back(last);
    }
    return v;
}

/// Minimum Element In Sorted Rotated Array
/// Number Of Times Array Was Rotated

/// Space Complexity - O(1)
/// Time Complexity - O(logn)
int Search_Min_Element(int* arr, int si, int ei)
{
    int res = INT_MAX;
    while(si < ei)
    {
        int mid = (si + ei) / 2;
        if(arr[mid] < arr[ei])
        {
            ei = mid;
        }
        else if(arr[mid] > arr[ei])
        {
            si = mid + 1;
            
        }
    }
    return arr[si];
}

/// Minimum Element In Sorted Rotated Array 2

/// Space Complexity - O(1)
/// Time Complexity - O(logn)
int Find_Min_Element(int* arr, int si, int ei)
{
    while(si < ei)
    {
        int mid = (si + ei) / 2;
        if(arr[mid] < arr[ei])
        {
            ei = mid;
        }
        else if(arr[mid] > arr[ei])
        {
            si = mid + 1;
        }
        else
        {
            ei = ei - 1;
        }
    }
    return arr[si];
}

/// Search In A Sorted Rotated Array

/// Space Complexity - O(1)
/// Time Complexity - O(logn)
int Search_Rotated_Array(int* arr, int low, int high, int key)
{
    while(low <= high)
    {
        int mid = (low + high)/2;
        if(arr[mid] == key)
        {
            return mid;
        }
        else if(arr[low] <= arr[mid])
        {
            if(arr[low] <= key && arr[mid] >= key)
            {
                high = mid - 1;
            }
            else
            {
                low = mid + 1;
            }
        }
        else if(arr[high] >= arr[mid])
        {
            if(arr[mid] <= key && arr[high] >= key)
            {
                low = mid + 1;
            }
            else
            {
                high = mid - 1;
            }
        }
    }
    return -1;
}

/// Search In A Sorted Rotated Array II

/// Space Complexity - O(1)
/// Time Complexity - O(logn)
int Search_Rotated_Array(int* arr, int low, int high, int key)
{
    if(low > high)
    {
        return -1;
    }
    while(low <= high)
    {
        int mid = (low + high) / 2;
        if(arr[low] == arr[mid] && arr[high] == arr[mid])
        {
            low = low + 1;
            high = high - 1;
            continue;
        }
        if(arr[mid] == key)
        {
            return mid;
        }
        else if(arr[low] <= arr[mid])
        {
            if(arr[low] <= key && arr[mid] >= key)
            {
                high = mid - 1;
            }
            else
            {
                low = mid + 1;
            }
        }
        else if(arr[high] >= arr[mid])
        {
            if(arr[mid] <= key && arr[high] >= key)
            {
                low = mid + 1;
            }
            else
            {
                high = mid - 1;
            }
        }
    }
    return -1;
}

/// Cutting Trees Of Height Given k

/// Space Complexity - O(1)
/// Time Complexity - O(logn)
int find_height(int tree[], int n, int k)
{
    int high = *max_element(tree, tree + n);
    int low = 0;
    
    while(low <= high)
    {
        int mid = (low + high) / 2;
        int wood = 0;
        for(int i=0; i<n; i++)
        {
            if(tree[i] >= mid)
            {
                wood += tree[i] - mid;
            }
        }
        if(wood == k)
        {
            return mid;
        }
        if(wood < k)
        {
            high = mid - 1;
        }
        else
        {
            low = mid + 1;
        }
    }
    return -1;
}

/// Peak Element in a array

/// Space Complexity - O(1)
/// Time Complexity - O(logn)
int findPeakElement(vector<int>& nums) 
{
    int left = 0, right = nums.size() - 1;

    while (left < right) 
    {
        int mid = left + (right - left) / 2;

        // If mid element is smaller than the next one,
        // then the peak lies on the right side
        if (nums[mid] < nums[mid + 1])
            left = mid + 1;
        else
            right = mid; // else the peak is on the left side (including mid)
    }

    // left == right is the index of a peak element
    return left;
}

/// Search insert position of K in a sorted array

/// Space Complexity - O(1)
/// Time Complexity - O(logn)
int Find_Position_Of_K(vector<int> arr, int si, int ei, int ele)
{
    if(ele > arr[ei])
    {
        return ei + 1;
    }

    while(si <= ei)
    {
        int mid = (si + ei) / 2;

        if(arr[mid] == ele)
        {
            return mid;
        }
        else if(ele > arr[mid])
        {
            si = mid + 1;
        }
        else if(ele < arr[mid])
        {
            ei = mid - 1;
        }
    }
    return si;
}

/// Maximum Gap
/// find the maximum of j - i subjected to the constraint of A[i] <= A[j]

/// Space Complexity - O(n)
/// Time Complexity - O(nlogn) 
int maximumGap(const vector<int>& arr)
{
    int n = arr.size();
    if (n == 0) return 0;

    vector<int> max_From_End(n);
    int temp = INT_MIN;

    // Step 1: Build suffix max array
    for (int i = n - 1; i >= 0; i--) {
        temp = max(temp, arr[i]);
        max_From_End[i] = temp;
    }

    int res = 0;

    // Step 2: For each i, binary search for the farthest j >= i such that arr[i] <= max_From_End[j]
    for (int i = 0; i < n; i++) {
        int low = i;
        int high = n - 1;

        while (low < high) {
            // bias mid to the right to prevent infinite loop
            int mid = low + (high - low + 1) / 2;

            if (arr[i] <= max_From_End[mid]) {
                low = mid;  // move right (keep mid as valid)
            } else {
                high = mid - 1;  // move left
            }
        }

        res = max(res, low - i);
    }

    return res;
}

/// Square root of a number (Return Integer)

/// Space Complexity - O(1)
/// Time Complexity - O(logn)
int Square_Root_Integer(int x)
{
    int low = 1;
    int high = x;
    int ans = -1;
    while(high >= low)
    {
        int mid = (low + high)/2;
        int value = mid * mid;
        if(value <= x)
        {
            ans = mid;
            low = mid + 1;
        }
        else
        {
            high = mid - 1;
        }
    }
    return floor(ans);
}

/// Allocate minimum number of pages

/// Space Complexity - O(1)
/// Time Complexity - O(nlog(maxA))
bool Is_Possible(int* arr, int n, int m, int load)
{
    int stud = 1;
    int sum = 0;
    for(int i=0; i<n; i++)
    {
        sum = sum + arr[i];
        if(sum > load)
        {
          stud++;
          sum = arr[i];
        }
    }
    if(stud > m)
    {
        return false;
    }
    return true;
}

int findPages(int arr[], int n, int m)
{
    if(m > n)
    {
        return -1;
    }
    int low = *max_element(arr, arr + n);
    int high = 0;
    for(int i=0; i<n; i++)
    {
        high = high + arr[i];
    }
    int res = -1;
    while(low <= high)
    {
        int mid = (low + high) / 2;
        if(Is_Possible(arr, n, m, mid) == true)
        {
            res = mid;
            high = mid - 1;
        }
        else
        {
            low = mid + 1;
        }
    }
    return res;
}

/// Minimum Number of Days to Make m Bouquets

/// Space Complexity - O(1)
/// Time Complexity - O(nlog(maxA))
bool Is_Possible_To_Bloom(vector<int>& arr, int m, int k, int days)
{
    int flowers = 0;
    int bouquets = 0;
    for(int &x : arr)
    {
        if(x <= days)
        {
            flowers++;
        }
        else
        {
            flowers = 0;
        }
        if(flowers >= k)
        {
            bouquets++;
            flowers = 0;
            if(bouquets == m)
            {
                return true;
            }
        }
    }
    if(bouquets < m)
    {
        return false;
    }
    return true;
}

int minDays(vector<int>& arr, int m, int k)
{
    int low = *min_element(arr.begin(), arr.end());
    int high = *max_element(arr.begin(), arr.end());

    int ans = -1;
    if(m * k > arr.size())
    {
        return ans;
    }

    while(low <= high)
    {
        int mid = (low + high) / 2;
        if(Is_Possible_To_Bloom(arr, m, k, mid) == true)
        {
            ans = mid;
            high = mid - 1;
        }
        else
        {
            low = mid + 1;
        }
    }
    return ans;
}

/// Magnetic Force Between Two Balls

/// Space Complexity - O(1)
/// Time Complexity - O(nlog(maxA))
bool Is_Possible_To_Place(vector<int>& arr, int balls, int mid)
{
    int baskets = 1;
    int lastPos = arr[0];
    for(int i=0; i<arr.size(); i++)
    {
        if((arr[i] - lastPos) >= mid)
        {
            baskets++;
            lastPos = arr[i];
        }
    }
    if(baskets >= balls)
    {
        return true;
    }
    return false;
}

int maxDistance(vector<int>& arr, int m)
{
    sort(arr.begin(), arr.end());
    int n = arr.size();
    int start = 0;
    int end = arr[n - 1] - arr[0];
    int ans = 0;
    while(start <= end)
    {
        int mid = (start + end) / 2;
        if(Is_Possible_To_Place(arr, m, mid) == true)
        {
            ans = mid;
            start = mid + 1;
        }
        else
        {
            end = mid - 1;
        }
    }
    return ans;
}

/// Minimized Maximum of Products Distributed to Any Store

/// Space Complexity - O(1)
/// Time Complexity - O(nlog(maxA))
bool Check_Possible(vector<int>& arr, int n, int mid)
{
    int need = 0;
    for(auto x : arr)
    {
        if(x % mid == 0)
        {
            need += x / mid;
        }
        else
        {
            need += 1;
            need += x / mid;
        }
    }
    if(n >= need)
    {
        return true;
    }
    return false;
}

int minimizedMaximum(int n, vector<int>& quantities)
{
    int low = 1;
    int high = *max_element(quantities.begin(), quantities.end());

    int ans = 0;
    while(low <= high)
    {
        int mid = (low + high) / 2;
        if(Check_Possible(quantities, n, mid) == true)
        {
            ans = mid;
            high = mid - 1;
        }
        else
        {
            low = mid + 1;
        }
    }
    return ans;
}

/// Minimum Time to Complete Trips

/// Space Complexity - O(1)
/// Time Complexity - O(nlog(maxA))
bool Trips_Possible(vector<int>& time, long long curr_time, int& totalTrips)
{
    long long trips = 0;
    for(int i=0; i<time.size(); i++)
    {
        trips += (curr_time / time[i]);
    }
    if(trips >= totalTrips)
    {
        return true;
    }
    return false;
}

long long minimumTime(vector<int>& time, int totalTrips)
{
    long long minele = *min_element(time.begin(), time.end());
    long long low = 1;
    long long high = totalTrips * minele;
    long long minTime = 0;

    while(low <= high)
    {
        long long mid = (low + high) / 2;
        if(Trips_Possible(time, mid, totalTrips) == true)
        {
            minTime = mid;
            high = mid - 1;
        }
        else
        {
            low = mid + 1;
        }
    }
    return minTime;
}

/// Magnet Array Problem

/// Space Complexity - O(n)
/// Time Complexity - O(n^2)
void nullPoints(int n, double magnets[], double getAnswer[])
{
    for(int i=0; i<n-1; i++)
    {
        double start = magnets[i];
        double end = magnets[i + 1];

        while(start < end)
        {
            double mid = (start + end) / 2;
            double force = 0.0;
            for(int j=0; j<n; i++)
            {
                force += 1.0 / (mid - magnets[j]);
            }

            if(abs(force) < 0.000001)
            {
                getAnswer[i] = mid;
                break;
            }
            if(force > 0)
            {
                start = mid;
            }
            else
            {
                end = mid;
            }
        }
    }
}

/// Maximize Score of Numbers in Range

/// Space Complexity - O(1)
/// Time Complexity - O(nlogn)
bool Check_If_Possible(vector<int>& arr, int d, int diff)
{
    int prev = arr[0];

    for(int i=1; i<arr.size(); i++)
    {
        if(prev + diff > arr[i] + d)
        {
            return false;
        }
        prev = max(prev + diff, arr[i]);
    }
    return true;
}

int maxPossibleScore(vector<int>& arr, int d)
{
    sort(arr.begin(), arr.end());

    int low = 0;
    int high = arr.back() + d - arr.front();
        
    int ans = 0;
    while(low <= high)
    {
        int mid = (low + high) / 2;
        if(Check_If_Possible(arr, d, mid) == true)
        {
            ans = mid;
            low = mid + 1;
        }
        else
        {
            high = mid - 1;
        }
    }
    return ans;
}

/// Maximize the Minimum Powered City

/// Space Complexity - O(1)
/// Time Complexity - O(nlogn)
bool check(long long minPower, vector<int> stations, int r, long long k, int n) 
{
    // Calculate initial window power (for first r+1 cities)
    long long windowPower = accumulate(stations.begin(), stations.begin() + r + 1, 0LL);

    // Sliding window across all cities
    for (int i = 0; i < n; i++) 
    {
        // If current city’s power < minPower, we need to add extra stations
        if (windowPower < minPower) 
        {
            long long need = minPower - windowPower;  // shortfall
            if (need > k) return false;               // not enough extra stations available
            k -= need;                                // consume extra stations

            int pos = min(n - 1, i + r);              // place new stations at rightmost end of window
            stations[pos] += need;                    // virtually add new stations
            windowPower += need;                      // update current window power
        }

        // Slide the window:
        if (i >= r) windowPower -= stations[i - r];       // remove leftmost city’s contribution
        if (i + r + 1 < n) windowPower += stations[i + r + 1]; // add next rightmost city’s contribution
    }
    return true; // feasible configuration
}

// Binary search to maximize the minimum power
long long maxPower(vector<int>& stations, int r, int k) 
{
    int n = stations.size();
    long long totalPower = accumulate(stations.begin(), stations.end(), 0LL);
    long long left = 0, right = totalPower + k, ans = 0;

    // Binary search over possible minPower values
    while (left <= right) 
    {
        long long mid = left + (right - left) / 2;
        if (check(mid, stations, r, k, n)) 
        {
            ans = mid;       // feasible → try for higher
            left = mid + 1;
        } 
        else 
        {
            right = mid - 1; // infeasible → go lower
        }
    }
    return ans;
}

/// Aggressive Cows Problem

/// Space Complexity - O(1)
/// Time Complexity - O(nlog(maxA))
bool Check_Possible_Minimum_Distance(int d, int* barns, int cows, int n)
{
    int pos = barns[0];
    cows--;
    for(int i=1; i<n; i++)
    {
        if((barns[i] - pos) >= d)
        {
            cows--;
            pos = barns[i];
        }
        if(cows == 0)
        {
            return true;
        }
    }
    return false;
}

int Aggressive_Cows(int* barns, int n, int cows)
{
    sort(barns, barns + n);
    int low = 0;
    int high = barns[n - 1] - barns[0];
    int ans = 0;
    while(low <= high)
    {
        int mid = (low + high) / 2;
        if(Check_Possible_Minimum_Distance(mid, barns, cows, n) == true)
        {
            ans = max(ans, mid);
            low = mid + 1;
        }
        else
        {
            high = mid - 1;
        }
    }
    return ans;
}

/// Smallest factorial number

/// Space Complexity - O(1)
/// Time Complexity - O(nlog(maxA))
int Possible_To_Make_N_Zeros(int num, int N)
{
    int count = 0;
    int val = 5;
    while(val <= num)
    {
        count += num / val;
        val = val * 5;
    }
    if(count >= N)
    {
        return true;
    }
    return false;
}

int Smallest_Factorial(int N)
{
    int low = 0;
    int high = 5 * N;
    int ans = 0;
    while(high >= low)
    {
        int mid = (low + high) / 2;
        if(Possible_To_Make_N_Zeros(mid, N) == true)
        {
            ans = mid;
            high = mid - 1;
        }
        else
        {
            low = mid + 1;
        }
    }
    return ans;
}

/// Smallest Absolute Difference

/// Space Complexity - O(1)
/// Time Complexity - O(nlog(maxA))
bool No_Of_Possible_Pair(int* arr, int n, int diff, int k)
{
    int count = 0;
    for(int j=0; j<n; j++)
    {
        int i = upper_bound(arr, arr + n, arr[j] + diff) - (arr);
        count = count + (i - j - 1);
    }

    if(count >= k)
    {
        return true;
    }
    return false;
}

int kthDiff(int* arr, int n, int k)
{
    sort(arr, arr + n);
    int low = 0;
    int high = arr[n - 1] - arr[0];
    int ans = high;
    while(high >= low)
    {
        int mid = (low + high) / 2;
        if(No_Of_Possible_Pair(arr, n, mid, k) == true)  /// Number of pairs difference less than or equal to mid
        {
            ans = mid;
            high = mid - 1;
        }
        else
        {
            low = mid + 1;
        }
    }
    return ans;
}

/// Boats to Save People

/// Space Complexity - O(1)
/// Time Complexity - O(nlogn)
int numRescueBoats(vector<int>& weight, int limit)
{
    sort(weight.begin(), weight.end());
    int i = 0;
    int j = weight.size() - 1;
    int boats = 0;

    while(i <= j)
    {
        if(weight[i] + weight[j] <= limit)
        {
            i++;
            j--;
        }
        else
        {
            j--;
        }
        boats++;
    }
    return boats;
}

/// Minimum Limit of Balls in a Bag

/// Space Complexity - O(1)
/// Time Complexity - O(nlogn)
int minimumSize(vector<int>& arr, int mop)
{
    int low = 1;
    int high = *max_element(arr.begin(), arr.end());
    int ans = high;

    while(low <= high)
    {
        int mid = (low + high) / 2;
        int max_op = 0;

        for(int i=0; i<arr.size(); i++)
        {
            if(arr[i] > mid)
            {
                if(arr[i] % mid == 0)
                {
                    max_op += (arr[i] / mid - 1);
                }
                else
                {
                    max_op += (arr[i] / mid);
                }
            }
        }
        if(max_op <= mop)
        {
            ans = mid;
            high = mid - 1;
        }
        else
        {
            low = mid + 1;
        }
    }
    return ans;
}

/// Minimize the Maximum Difference of Pairs

/// Space Complexity - O(1) 
/// Time Complexity - O(nlogn)    
int minimizeMax(vector<int>& nums, int p) 
{
    if (p == 0) return 0;

    sort(nums.begin(), nums.end());
    int n = nums.size();
    int left = 0, right = nums[n - 1] - nums[0];

    while (left < right) {
        int mid = left + (right - left) / 2;
        int pairs = 0;

        // Count how many valid pairs we can make with max diff <= mid
        for (int i = 1; i < n; i++) {
            if (nums[i] - nums[i - 1] <= mid) {
                pairs++;
                i++; // skip next element (both used in pair)
            }
        }

        if (pairs >= p)
            right = mid; // can make at least p pairs → try smaller max diff
        else
            left = mid + 1; // not enough pairs → increase allowed difference
    }

    return left;
}

/// Maximum Number of Tasks You Can Assign

/// Space Complexity - O(m)   where m = workers.size() & n = tasks.size() & x = min(n,m)
/// Time Complexity - O(nlogn + mlogm + x * logx * logx)
bool canAssign(vector<int>& tasks, vector<int>& workers, int pills, int strength, int mid) 
{
    int pillsUsed = 0;
    multiset<int> st(begin(workers), begin(workers) + mid); // best workers

    for(int i=mid-1; i>=0; i--) 
    {
        int reqStrength = tasks[i];
        auto it = st.end();
        it--;
         
        if(*it >= reqStrength) 
        {
            st.erase(it);
        } 
        else if(pillsUsed >= pills) 
        {
            return false;
        } 
        else
        {
            auto optimalWorker = st.lower_bound(reqStrength - strength);
             
            if(optimalWorker == st.end()) 
            {
                return false;
            }
            st.erase(optimalWorker);
            pillsUsed++;
        }
    }

    return true;
}

int maxTaskAssign(vector<int>& tasks, vector<int>& workers, int pills, int strength) 
{
    sort(tasks.begin(), tasks.end());
    sort(workers.begin(), workers.end(), greater<int>());
        
    int left = 0;
    int right = min(tasks.size(), workers.size());

    int count = 0;
    while (left <= right)
    {
        int mid = (left + right) / 2;
        if (canAssign(tasks, workers, pills, strength, mid)) 
        {
            count = mid;
            left = mid + 1;
        } 
        else 
        {
            right = mid - 1;
        }
    }
    return count;
}

/// House Robber IV

/// Space Complexity - O(1)
/// Time Complexity - O(nlogn)
bool canStealKHouses(const vector<int>& arr, int k, int capability) 
{
    int count = 0;
    int i = 0;
    while(i < arr.size()) 
    {
        if(arr[i] <= capability) 
        {
            count++;
            i += 2; 
        } 
        else 
        {
            i++;   
        }
    }
    return count >= k;
}

int minCapability(vector<int>& arr, int k) 
{
    int left = *min_element(arr.begin(), arr.end());
    int right = *max_element(arr.begin(), arr.end());
    int res = left;
        
    while(left <= right) 
    {
        int mid = (left + right) / 2;
        if(canStealKHouses(arr, k, mid)) 
        {
            res = mid;
            right = mid - 1;
        }
        else 
        {
            left = mid + 1;
        }
    }
    return res;
}

/// Find the missing number in Arithmetic Progression

/// Space Complexity - O(1)
/// Time Complexity - O(logn) 
int findMissing(int* arr, int n)
{
    int diff = (arr[n - 1] - arr[0]) / n;
    int si = 0;
    int ei = n - 1;

    while(si <= ei)
    {
        int mid = (si + ei) / 2;
        int key = arr[0] + diff * mid;

        if(arr[mid] == key)
        {
            si = mid + 1;
        }
        else
        {
            ei = mid - 1;
        }
    }
    return arr[ei] + diff;
}

/// Special Array With X Elements Greater Than or Equal X

/// Space Complexity - O(1)
/// Time Complexity - O(nlogn)
int Count_Element_In_Array(int x, vector<int>& arr, int n)
{
    int idx = lower_bound(arr.begin(), arr.end(), x) - arr.begin();
    return (n - idx);
}

int specialArray(vector<int>& arr)
{
    sort(arr.begin(), arr.end());
    int n = arr.size();

    int si = 0;
    int ei = arr[n - 1];

    while(si <= ei)
    {
        int mid = (si + ei) / 2;
        int num_ele = Count_Element_In_Array(mid, arr, n);
        if(mid == num_ele)
        {
            return mid;
        }
        else if(mid < num_ele)
        {
            si = mid + 1;
        }
        else
        {
            ei = mid - 1;
        }
    }
    return -1;
}

/// Ways to Split Array Into Three Sub arrays

/// Space Complexity - O(n) 
/// Time Complexity - O(nlogn) 
int waysToSplit(vector<int>& arr)
{
    long long count = 0;
    int n = arr.size();

    vector<long long int> pre_sum(n);
    pre_sum[0] = arr[0];
    for(int i=1; i<n; i++)
    {
        pre_sum[i] = pre_sum[i - 1] + arr[i];
    }

    for(int i=0; i<n-2; i++)
    {
        int R_idx = -1;
        int L_idx = -1;

        int low = i + 1;
        int high = n - 2;
        while(low <= high)
        {
            int mid = (low + high) / 2;
            if(pre_sum[i] <= pre_sum[mid] - pre_sum[i])
            {
                L_idx = mid;
                high = mid - 1;
            }
            else
            {
                low = mid + 1;
            }
        }

        low = i + 1;
        high = n - 2;
        while(low <= high)
        {
            int mid = (low + high) / 2;
            if(pre_sum[mid] - pre_sum[i] <= pre_sum[n - 1] - pre_sum[mid])
            {
                R_idx = mid;
                low = mid + 1;
            }
            else
            {
                high = mid - 1;
            }
        }

        if(L_idx == -1 || R_idx == -1 || L_idx > R_idx)
        {
            continue;
        }
        count = count + (R_idx - L_idx + 1);
    }
    return count;
}

/// Frequency of the Most Frequent Element

/// Space Complexity - O(1) 
/// Time Complexity - O(nlogn) 
bool Is_Possible(vector<int>& arr, int mid, int k)
{
    int window_sum = 0;
    int total_sum = 0;

    for(int i=0; i<mid; i++)
    {
        window_sum += arr[i];
    }
    total_sum = 1LL * arr[mid - 1] * mid;

    if(total_sum - window_sum <= k)
    {
        return true;
    }

    int j = 0;
    for(int i=mid; i<arr.size(); i++)
    {
        window_sum -= arr[j];
        window_sum += arr[i];
        total_sum = 1LL * arr[i] * mid;

        if(total_sum - window_sum <= k)
        {
            return true;
        }
        j++;
    }
    return false;
}

int maxFrequency(vector<int>& arr, int k)
{
    int low = 1;
    int high = arr.size();
    int ans = 0;
    sort(arr.begin(), arr.end());

    while(low <= high)
    {
        int mid = (low + high) / 2;
        if(Is_Possible(arr, mid, k) == true)
        {
            ans = mid;
            low = mid + 1;
        }
        else
        {
            high = mid - 1;
        }
    }
    return ans;
}

/// Sum of Mutated Array Closest to Target

/// Space Complexity - O(1)
/// Time Complexity - O(nlogn + logn) 
int Get_Sum(vector<int>& arr, int mid)
{
    int sum = 0;
    int n = arr.size();
    for(int i=0; i<n; i++)
    {
        sum += min(arr[i], mid);
    }
    return sum;
}

int findBestValue(vector<int>& arr, int target)
{
    sort(arr.begin(), arr.end());
    int n = arr.size();
    int low = 0;
    int high = arr[n - 1];

    int left_diff = INT_MAX;
    int right_diff = INT_MAX;

    int left_val = -1;
    int right_val = -1;

    while(low <= high)
    {
        int mid = (low + high) / 2;
        int sum = Get_Sum(arr, mid);
        if(sum <= target)
        {
            if(abs(target - sum) < left_diff)
            {
                left_diff = abs(target - sum);
                left_val = mid;
            }
            low = mid + 1;
        }
        else
        {
            if(abs(target - sum) < right_diff)
            {
                right_diff = abs(target - sum);
                right_val = mid;
            }
            high = mid - 1;
        }
    }
    return left_diff <= right_diff ? left_val : right_val;
}

/// Maximum Distance Between a Pair of Values

/// Space Complexity - O(1)
/// Time Complexity - O(nlogn) 
int maxDistance(vector<int>& arr1, vector<int>& arr2)
{
    int ans = 0;
    int n = arr2.size();

    for(int i=0; i<arr1.size(); i++)
    {
        int low = i;
        int high = n - 1;
        int possible = i;
        while(low <= high)
        {
            int mid = (low + high) / 2;
            if(arr2[mid] >= arr1[i])
            {
                possible = mid;
                low = mid + 1;
            }
            else
            {
                high = mid - 1;
            }
        }
        ans = max(ans, (possible - i));
    }
    return ans;
}

/// Find if there is a pair with a given sum in the rotated sorted Array

/// Space Complexity - O(1)
/// Time Complexity - O(n) 
bool pairInSortedRotated(int* arr, int n, int x)
{
    int i;
    for(i=0; i<n-1; i++)
    {
        if(arr[i] > arr[i + 1])
        {
            break;
        }
    }
    int low = i + 1;
    int high = i;

    while (low != high)
    {
        if(arr[low] + arr[high] == x)
        {
            return true;
        }
        if(arr[low] + arr[high] < x)
        {
            low = (low + 1) % n;
        }
        else
        {
            high = (n + high - 1) % n;
        }
    }
    return false;
}

/// Maximum Number of Removable Characters

/// Space Complexity - O(1) 
/// Time Complexity - O(nlogn)
int isPossible(string str, string temp, int mid, vector<int>& removable)
{
    for(int i=0; i<mid; i++)
    {
        str[removable[i]] = '-';
    }

    int i = 0;
    int j = 0;

    while(i < str.size() && j < temp.size())
    {
        if(str[i] == temp[j])
        {
            i++;
            j++;
        }
        else
        {
            i++;
        }
    }
    if(j == temp.size())
    {
        return true;
    }
    return false;
}

int maximumRemovals(string str, string temp, vector<int>& removable)
{
    int low = 0;
    int high = removable.size();
    int ans = 0;

    while(low <= high)
    {
        int mid = (low + high) / 2;
        if(isPossible(str, temp, mid, removable) == true)
        {
            ans = mid;
            low = mid + 1;
        }
        else
        {
            high = mid - 1;
        }
    }
    return ans;
}

/// Kth Smallest Product of Two Sorted Arrays 

/// Space Complexity - O(1) 
/// Time Complexity - O(nlogn)  
long long kthSmallestProduct(vector<int>& nums1, vector<int>& nums2, long long k) 
{
    long long left = -1e10;
    long long right = 1e10;
    long long result = 0;

    while (left <= right) 
    {
        long long mid = left + (right - left) / 2;
        long long count = countLessEqual(nums1, nums2, mid);

        if (count >= k) 
        {
            result = mid;
            right = mid - 1;
        } else 
        {
            left = mid + 1;
        }
    }

    return result;
}

long long countLessEqual(const vector<int>& nums1, const vector<int>& nums2, long long midProduct) 
{

    long long count = 0;
    int n = nums2.size();

    for (int a : nums1) 
    {
        if (a >= 0) 
        {
            // Find rightmost index where a * nums2[m] <= midProduct
            int l = 0, r = n - 1, pos = -1;
            while (l <= r) 
            {
                int m = l + (r - l) / 2;
                long long product = 1LL * a * nums2[m];
                if (product <= midProduct) 
                {
                    pos = m;
                    l = m + 1;
                } 
                else 
                {
                    r = m - 1;
                }
            }
            count += (pos + 1);
        } 
        else 
        {
            // Find leftmost index where a * nums2[m] <= midProduct
            int l = 0, r = n - 1, pos = n;
            while (l <= r) 
            {
                int m = l + (r - l) / 2;
                long long product = 1LL * a * nums2[m];
                if (product <= midProduct) 
                {
                    pos = m;
                    r = m - 1;
                } 
                else 
                {
                    l = m + 1;
                }
            }
            count += (n - pos);
        }
    }

    return count;
}

/// Heaters

/// Space Complexity - O(1) 
/// Time Complexity - O(nlogn) 
int findRadius(vector<int>& houses, vector<int>& heaters) 
{
    sort(houses.begin(), houses.end());
    sort(heaters.begin(), heaters.end());

    int radius = 0;

    for (int house : houses) 
    {
        int left = 0;
        int right = heaters.size() - 1;
        
        int idx = heaters.size();

        while (left <= right) 
        {
            int mid = left + (right - left) / 2;
            if (heaters[mid] >= house) 
            {
                idx = mid;
                right = mid - 1;
            } 
            else 
            {
                left = mid + 1;
            }
        }

        int dist = INT_MAX;

        if (idx < heaters.size())
            dist = abs(heaters[idx] - house);

        if (idx > 0)
            dist = min(dist, abs(heaters[idx - 1] - house));

        radius = max(radius, dist);
    }

    return radius;
}

/// Searching an element in a sorted U shaped array (Ternary Search)

/// Space Complexity - O(1) 
/// Time Complexity - O(log(base3)n)
int ternarySearch(int arr[], int n, int key)
{
    int l = 0;
    int r = n - 1;
    while(r >= l)
    {
        int mid1 = l + ((r - l) / 3);
        int mid2 = r - ((r - l) / 3);

        if(arr[mid1] == key)
        {
            return mid1;
        }
        if(arr[mid2] == key)
        {
            return mid2;
        }

        if(key < arr[mid1])
        {
            r = mid1 - 1;
        }
        else if(key > arr[mid2])
        {
            l = mid2 + 1;
        }
        else
        {
            l = mid1 + 1;
            r = mid2 - 1;
        }
    }
    return -1;
}

/// Kth Smallest Element In A Row-wise And Column-wise Sorted Matrix

/// Space Complexity - O(1) 
/// Time Complexity - O(n * logn * log(range))
int kthSmallest(vector<vector<int>>& arr, int k)
{
    int n = arr.size();
    int low = arr[0][0];
    int high = arr[n - 1][n - 1];
    int ans = arr[0][0];
    while(low <= high)
    {
        int mid = (low + high) / 2;
        int numOfElementLessThanOrEqual = 0;
        for(int i=0; i<n; i++)
        {
            numOfElementLessThanOrEqual += (upper_bound(arr[i].begin(), arr[i].end(), mid) - arr[i].begin());
        }
        if(numOfElementLessThanOrEqual < k)
        {
            low = mid + 1;
        }
        else
        {
            ans = mid;
            high = mid - 1; 
        }
    }
    return ans;
}

/// Maximum White Tiles Covered by a Carpet

/// Space Complexity - O(n) 
/// Time Complexity - O(nlogn) 
int Get_Right_Bound_Index(int val, vector<vector<int>>& tiles, int i)
{
    int low = i;
    int high = tiles.size() - 1;
    int ans = i;
    while(low <= high)
    {
        int mid = (low + high) / 2;
        if(tiles[mid][0] <= val)
        {
            ans = mid;
            low = mid + 1;
        }
        else
        {
            high = mid - 1;
        }
    }
    return ans;
}
    
int maximumWhiteTiles(vector<vector<int>>& tiles, int carpetLen)
{
    int resLen = 0;
    sort(tiles.begin(), tiles.end());
    
    vector<int> prefixSum(tiles.size(), 0);
    for(int i=0; i<tiles.size(); i++)
    {
        prefixSum[i] = tiles[i][1] - tiles[i][0] + 1;
        if(i > 0)
        {
            prefixSum[i] = prefixSum[i] + prefixSum[i - 1]; 
        }
    }
        
    for(int i=0; i<tiles.size(); i++)
    {
        int leftEnd = tiles[i][0];
        int rightEnd = tiles[i][0] + carpetLen - 1;
        
        int left_idx = i;
        int right_idx = Get_Right_Bound_Index(rightEnd, tiles, i);
        
        int lenCovered = prefixSum[right_idx];
        if(left_idx > 0)
        {
            lenCovered -= prefixSum[left_idx - 1];
        }

        if(tiles[right_idx][1] > rightEnd)
        {
            lenCovered -= (tiles[right_idx][1] - rightEnd);
        }
        resLen = max(resLen, lenCovered);
    }
    return resLen;
}

/// Separate Squares I 

/// Space Complexity - O(1) 
/// Time Complexity - O(nlogn) 
double separateSquares(vector<vector<int>>& squares) 
{
    double totalArea = 0;
    double low = 2e9, high = 0; // Use safer initial bounds
    
    // 1. Calculate Total Area and Bounds carefully
    for(auto& sq : squares) 
    {
        double y = sq[1];
        double l = sq[2];
        
        // Cast to double to avoid Integer Overflow!
        totalArea += l * l; 
        
        low = min(low, y);
        high = max(high, y + l);
    }

    double halfArea = totalArea / 2.0;
    
    // 2. Binary Search with fixed iterations
    // running 100 times guarantees precision without infinite loops
    for(int i = 0; i < 100; i++) 
    {
        double mid = low + (high - low) / 2.0;
        
        if(calculateArea(squares, mid) >= halfArea) 
        {
            high = mid; // Too high, go down
        } 
        else 
        {
            low = mid;  // Too low, go up
        }
    }
    
    // 3. Return the calculated bound, NOT 0
    return high; 
}

double calculateArea(vector<vector<int>>& squares, double currentY) 
{
    double area = 0;
    for(auto& sq : squares) 
    {
        double y = sq[1];
        double l = sq[2];
        double top = y + l; // Use double to avoid overflow
        
        if(y >= currentY) 
        {
            continue; // Square is fully above
        } 
        else if(top <= currentY) 
        {
            area += l * l; // Square is fully below
        } 
        else 
        {
            // Square is cut by the line
            area += l * (currentY - y);
        }
    }
    return area;
}

/// Minimum cost to Make array equal 

/// Space Complexity - O(1) 
/// Time Complexity - O(nlogn)
int Get_Total_Cost(vector<int>& arr, vector<int>& cost, int mid_val)
{
    int temp_ans = 0;
    for(int i=0; i<arr.size(); i++)
    {
        temp_ans += abs(arr[i] - mid_val) * cost[i];
    }
    return temp_ans;
}

int minCost(vector<int>& arr, vector<int>& cost)
{
    int res = 0;
    int low = *min_element(arr.begin(), arr.end());
    int high = *max_element(arr.begin(), arr.end());

    while(low <= high)
    {
        int mid = (low + high) / 2;
        int cost1 = Get_Total_Cost(arr, cost, mid);
        int cost2 = Get_Total_Cost(arr, cost, mid + 1);
        res = min(cost1, cost2);
        if(cost1 > cost2)
        {
            low = mid + 1;
        }
        else
        {
            high = mid - 1;
        }
    }
    return res;
}

/// Median Of A Row-wise And Column-wise Sorted Matrix

/// Space Complexity - O(1) 
/// Time Complexity - O(n * logm * log(range))
int Find_Median_In_Matrix(vector<vector<int>>& arr)
{
    int n = arr.size();
    int m = arr[0].size();

    int low = INT_MAX;
    int high = INT_MIN;
    for(int i=0; i<n; i++)
    {
        low = min(low, arr[i][0]);
        high = max(high, arr[i][m - 1]);
    }

    int ans = low;
    int desired = (n * m + 1) / 2;

    while(low <= high)
    {
        int mid = (low + high) / 2;
        int count = 0;
        for(int i=0; i<n; i++)
        {
            count = count + upper_bound(arr[i].begin(), arr[i].end(), mid) - arr[i].begin();
        }
        if(count < desired)
        {
            low = mid + 1;
        }
        else
        {
            ans = mid;
            high = mid - 1;
        }
    }
    return ans;
}

/// Fair Distribution of Cookies

/// Space Complexity - O(n + k) 
/// Time Complexity - O(logS * k^n)
bool canDistribute(int idx, vector<int>& cookies, vector<int>& children, int limit) 
{
    if (idx == cookies.size())
        return true;

    for (int i = 0; i < children.size(); i++) 
    {
        if (children[i] + cookies[idx] <= limit) 
        {
            children[i] += cookies[idx];

            if (canDistribute(idx + 1, cookies, children, limit))
                return true;

            children[i] -= cookies[idx];
        }

        // Pruning:
        // If this child had 0 cookies and we tried assigning here,
        // no need to try other empty children.
        if (children[i] == 0)
            break;
    }
    return false;
}

int distributeCookies(vector<int>& cookies, int k) 
{
    sort(cookies.rbegin(), cookies.rend());  // big bags first to fail faster

    int low = *max_element(cookies.begin(), cookies.end());
    int high = accumulate(cookies.begin(), cookies.end(), 0);
    int ans = high;

    while (low <= high) 
    {
        int mid = low + (high - low) / 2;

        vector<int> children(k, 0);
        if (canDistribute(0, cookies, children, mid)) 
        {
            ans = mid;
            high = mid - 1;   // try smaller unfairness
        } 
        else 
        {
            low = mid + 1;    // need larger unfairness
        }
    }
    return ans;
}
