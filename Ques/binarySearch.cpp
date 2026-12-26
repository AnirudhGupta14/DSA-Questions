#include <bits/stdc++.h>
using namespace std;

/// Kth Missing Positive Number

/// Time Complexity - O(logn)
/// Space Complexity - O(1)
int Binary_Search(vector<int>& arr, int k) {
    int n = arr.size();
    int si = 0;
    int ei = n - 1;
    while (si <= ei) {
        int mid = (si + ei) / 2;
        int miss = arr[mid] - (mid + 1);
        if (miss < k) {
            si = mid + 1;
        } else {
            ei = mid - 1;
        }
    }
    return si;
}

int findKthPositive(vector<int>& arr, int k) {
    int idx = Binary_Search(arr, k);
    return (idx + k);
}

/// Two Sum II - Input Array Is Sorted

/// Time Complexity - O(n)
/// Space Complexity - O(1)
vector<int> twoSum(vector<int>& numbers, int target) {
    int left = 0;
    int right = numbers.size() - 1;

    while (left < right) {
        int total = numbers[left] + numbers[right];

        if (total == target) {
            return {left + 1, right + 1};
        } else if (total > target) {
            right--;
        } else {
            left++;
        }
    }
    return {-1, -1};
}

/// Snapshot Array

/// Time Complexity - O(1) for set and snap, O(logn) for get
/// Space Complexity - O(n + s) where s = number of set calls
class SnapshotArray {
public:
    int snap_id;
    vector<vector<pair<int, int>>> snapshot;

    SnapshotArray(int len) {
        snap_id = 0;
        snapshot.resize(len);
        for (int i = 0; i < len; i++) {
            snapshot[i].push_back({0, snap_id});
        }
    }

    void set(int idx, int val) {
        snapshot[idx].push_back({val, snap_id});
    }

    int snap() {
        int count = snap_id;
        snap_id++;
        return count;
    }

    int get(int idx, int snap_id) {
        vector<pair<int, int>>& arr  = snapshot[idx];
        int si = 0;
        int ei = arr.size() - 1;
        int answer = -1;
        while (si <= ei) {
            int mid = (si + ei) / 2;
            if (arr[mid].second <= snap_id) {
                answer = mid;
                si = mid + 1;
            } else {
                ei = mid - 1;
            }
        }
        return arr[answer].first;
    }
};

/// Farthest Smaller Element To The Right

/// Time Complexity - O(nlogn)
/// Space Complexity - O(n)
vector<int> Get_Farthest_Element(vector<int> arr, int n) {
    if (n == 0) return {};
    vector<int> res(n, -1);

    vector<int> suffix(n);
    suffix[n - 1] = arr[n - 1];
    for (int i = n - 2; i >= 0; i--) {
        suffix[i] = min(arr[i], suffix[i + 1]);
    }

    for (int i = 0; i < n; i++) {
        int low = i + 1;
        int high = n - 1;
        int ans = -1;
        while (low <= high) {
            int mid = (low + high) / 2;
            if (suffix[mid] < arr[i]) {
                ans = mid;
                low = mid + 1;
            } else {
                high = mid - 1;
            }
        }
        res[i] = ans;
    }
    return res;
}

/// Maximum Width Ramp

/// Time Complexity - O(nlogn)
/// Space Complexity - O(n)
int maxWidthRamp(vector<int>& arr) {
    if (arr.empty()) return 0;

    vector<int> temp(arr.size(), 0);
    temp[arr.size() - 1] = arr[arr.size() - 1];

    for (int i = arr.size() - 2; i >= 0; i--) {
        temp[i] = max(temp[i + 1], arr[i]);
    }

    int res = 0;
    for (int i = 0; i < arr.size(); i++) {
        int si = i + 1;
        int ei = arr.size() - 1;
        while (si <= ei) {
            int mid = (si + ei) / 2;
            if (arr[i] <= temp[mid]) {
                res = max(res, mid - i);
                si = mid + 1;
            } else {
                ei = mid - 1;
            }
        }
    }
    return res;
}

/// First And Last Occurrences Of X

/// Time Complexity - O(logn)
/// Space Complexity - O(1)
int First_Occurrence(vector<int>& arr, int x, int n) {
    int low = 0;
    int high = n - 1;
    int res = -1;
    while (low <= high) {
        int mid = (low + high) / 2;
        if (arr[mid] < x) {
            low = mid + 1;
        } else if (arr[mid] > x) {
            high = mid - 1;
        } else {
            res = mid;
            high = mid - 1;
        }
    }
    return res;
}

int Last_Occurrence(vector<int>& arr, int x, int n) {
    int low = 0;
    int high = n - 1;
    int res = -1;
    while (low <= high) {
        int mid = (low + high) / 2;
        if (arr[mid] < x) {
            low = mid + 1;
        } else if (arr[mid] > x) {
            high = mid - 1;
        } else {
            res = mid;
            low = mid + 1;
        }
    }
    return res;
}

vector<int> firstAndLast(vector<int>& arr, int n, int x) {
    vector<int> v;
    int first = First_Occurrence(arr, x, n);
    int last = Last_Occurrence(arr, x, n);
    if (first == -1 || last == -1) {
        v.push_back(-1);
    } else {
        v.push_back(first);
        v.push_back(last);
    }
    return v;
}

/// Minimum Element In Sorted Rotated Array (Number Of Rotations)

/// Time Complexity - O(logn)
/// Space Complexity - O(1)
int Search_Min_Element(int* arr, int si, int ei) {
    while (si < ei) {
        int mid = (si + ei) / 2;
        if (arr[mid] < arr[ei]) {
            ei = mid;
        } else {
            si = mid + 1;
        }
    }
    return arr[si];
}

// The index of the minimum element is the number of rotations
int Number_Of_Rotations(int* arr, int n) {
    int si = 0;
    int ei = n - 1;
    while (si < ei) {
        int mid = (si + ei) / 2;
        if (arr[mid] < arr[ei]) {
            ei = mid;
        } else {
            si = mid + 1;
        }
    }
    return si;
}

/// Minimum Element In Sorted Rotated Array II (With Duplicates)

/// Time Complexity - O(logn) on average, O(n) in worst case (many equal elements)
/// Space Complexity - O(1)
int Find_Min_Element(int* arr, int si, int ei) {
    while (si < ei) {
        int mid = (si + ei) / 2;
        if (arr[mid] < arr[ei]) {
            ei = mid;
        } else if (arr[mid] > arr[ei]) {
            si = mid + 1;
        } else {
            ei = ei - 1;
        }
    }
    return arr[si];
}

/// Search In A Sorted Rotated Array

/// Time Complexity - O(logn)
/// Space Complexity - O(1)
int Search_Rotated_Array(int* arr, int low, int high, int key) {
    while (low <= high) {
        int mid = (low + high)/2;
        if (arr[mid] == key) {
            return mid;
        } else if (arr[low] <= arr[mid]) {
            if (arr[low] <= key && arr[mid] >= key) {
                high = mid - 1;
            } else {
                low = mid + 1;
            }
        } else if (arr[high] >= arr[mid]) {
            if (arr[mid] <= key && arr[high] >= key) {
                low = mid + 1;
            } else {
                high = mid - 1;
            }
        }
    }
    return -1;
}

/// Search In A Sorted Rotated Array II (With Duplicates)

/// Time Complexity - O(logn) on average, O(n) in worst case (many equal elements)
/// Space Complexity - O(1)
int Search_Rotated_Array_Duplicates(int* arr, int low, int high, int key) {
    while (low <= high) {
        int mid = (low + high) / 2;
        if (arr[mid] == key) {
            return mid;
        }
        // Cannot decide which half is sorted, shrink both ends
        if (arr[low] == arr[mid] && arr[high] == arr[mid]) {
            low++;
            high--;
        } else if (arr[low] <= arr[mid]) {
            // Left half is sorted
            if (arr[low] <= key && key < arr[mid]) {
                high = mid - 1;
            } else {
                low = mid + 1;
            }
        } else {
            // Right half is sorted
            if (arr[mid] < key && key <= arr[high]) {
                low = mid + 1;
            } else {
                high = mid - 1;
            }
        }
    }
    return -1;
}

/// Pair With A Given Sum In A Sorted Rotated Array

/// Time Complexity - O(n)
/// Space Complexity - O(1)
bool pairInSortedRotated(int* arr, int n, int x) {
    if (n < 2) return false;

    // i is the index of the largest element
    int i;
    for (i = 0; i < n - 1; i++) {
        if (arr[i] > arr[i + 1]) {
            break;
        }
    }
    int low = (i + 1) % n;   // smallest element
    int high = i;            // largest element

    while (low != high) {
        if (arr[low] + arr[high] == x) {
            return true;
        }
        if (arr[low] + arr[high] < x) {
            low = (low + 1) % n;
        } else {
            high = (n + high - 1) % n;
        }
    }
    return false;
}

/// Cutting Trees To Collect Exactly K Wood

/// Time Complexity - O(n * log(maxH)) where maxH = tallest tree
/// Space Complexity - O(1)
int find_height(int tree[], int n, int k) {
    int high = *max_element(tree, tree + n);
    int low = 0;

    while (low <= high) {
        int mid = (low + high) / 2;
        int wood = 0;
        for (int i = 0; i < n; i++) {
            if (tree[i] >= mid) {
                wood += tree[i] - mid;
            }
        }
        if (wood == k) {
            return mid;
        }
        if (wood < k) {
            high = mid - 1;
        } else {
            low = mid + 1;
        }
    }
    return -1;
}

/// Find Peak Element

/// Time Complexity - O(logn)
/// Space Complexity - O(1)
int findPeakElement(vector<int>& nums) {
    int left = 0, right = nums.size() - 1;

    while (left < right) {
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

/// Search Insert Position Of K In A Sorted Array

/// Time Complexity - O(logn)
/// Space Complexity - O(1)
int Find_Position_Of_K(const vector<int>& arr, int si, int ei, int ele) {
    if (ei < si || ele > arr[ei]) {
        return ei + 1;
    }

    while (si <= ei) {
        int mid = (si + ei) / 2;

        if (arr[mid] == ele) {
            return mid;
        } else if (ele > arr[mid]) {
            si = mid + 1;
        } else {
            ei = mid - 1;
        }
    }
    return si;
}

/// Square Root Of A Number (Return Integer)

/// Time Complexity - O(logn)
/// Space Complexity - O(1)
int Square_Root_Integer(int x) {
    long long low = 0;
    long long high = x;
    long long ans = 0;
    while (high >= low) {
        long long mid = (low + high) / 2;
        if (mid * mid <= x) {
            ans = mid;
            low = mid + 1;
        } else {
            high = mid - 1;
        }
    }
    return ans;
}

/// Allocate Minimum Number Of Pages

/// Time Complexity - O(n * log(sum))
/// Space Complexity - O(1)
bool Is_Possible(int* arr, int n, int m, int load) {
    int stud = 1;
    int sum = 0;
    for (int i = 0; i < n; i++) {
        sum = sum + arr[i];
        if (sum > load) {
            stud++;
            sum = arr[i];
        }
    }
    if (stud > m) {
        return false;
    }
    return true;
}

int findPages(int arr[], int n, int m) {
    if (m > n) {
        return -1;
    }
    int low = *max_element(arr, arr + n);
    int high = 0;
    for (int i = 0; i < n; i++) {
        high = high + arr[i];
    }
    int res = -1;
    while (low <= high) {
        int mid = (low + high) / 2;
        if (Is_Possible(arr, n, m, mid) == true) {
            res = mid;
            high = mid - 1;
        } else {
            low = mid + 1;
        }
    }
    return res;
}

/// Minimum Number Of Days To Make M Bouquets

/// Time Complexity - O(n * log(maxA))
/// Space Complexity - O(1)
bool Is_Possible_To_Bloom(vector<int>& arr, int m, int k, int days) {
    int flowers = 0;
    int bouquets = 0;
    for (int &x : arr) {
        if (x <= days) {
            flowers++;
        } else {
            flowers = 0;
        }
        if (flowers >= k) {
            bouquets++;
            flowers = 0;
            if (bouquets == m) {
                return true;
            }
        }
    }
    if (bouquets < m) {
        return false;
    }
    return true;
}

int minDays(vector<int>& arr, int m, int k) {
    int low = *min_element(arr.begin(), arr.end());
    int high = *max_element(arr.begin(), arr.end());

    int ans = -1;
    if (1LL * m * k > arr.size()) {
        return ans;
    }

    while (low <= high) {
        int mid = (low + high) / 2;
        if (Is_Possible_To_Bloom(arr, m, k, mid) == true) {
            ans = mid;
            high = mid - 1;
        } else {
            low = mid + 1;
        }
    }
    return ans;
}

/// Magnetic Force Between Two Balls

/// Time Complexity - O(nlogn + n * log(maxA))
/// Space Complexity - O(1)
bool Is_Possible_To_Place(vector<int>& arr, int balls, int mid) {
    int baskets = 1;
    int lastPos = arr[0];
    for (int i = 0; i < arr.size(); i++) {
        if ((arr[i] - lastPos) >= mid) {
            baskets++;
            lastPos = arr[i];
        }
    }
    if (baskets >= balls) {
        return true;
    }
    return false;
}

int maxDistance(vector<int>& arr, int m) {
    sort(arr.begin(), arr.end());
    int n = arr.size();
    int start = 0;
    int end = arr[n - 1] - arr[0];
    int ans = 0;
    while (start <= end) {
        int mid = (start + end) / 2;
        if (Is_Possible_To_Place(arr, m, mid) == true) {
            ans = mid;
            start = mid + 1;
        } else {
            end = mid - 1;
        }
    }
    return ans;
}

/// Minimized Maximum Of Products Distributed To Any Store

/// Time Complexity - O(m * log(maxA)) where m = quantities.size()
/// Space Complexity - O(1)
bool Check_Possible(vector<int>& arr, int n, int mid) {
    int need = 0;
    for (auto x : arr) {
        if (x % mid == 0) {
            need += x / mid;
        } else {
            need += 1;
            need += x / mid;
        }
    }
    if (n >= need) {
        return true;
    }
    return false;
}

int minimizedMaximum(int n, vector<int>& quantities) {
    int low = 1;
    int high = *max_element(quantities.begin(), quantities.end());

    int ans = 0;
    while (low <= high) {
        int mid = (low + high) / 2;
        if (Check_Possible(quantities, n, mid) == true) {
            ans = mid;
            high = mid - 1;
        } else {
            low = mid + 1;
        }
    }
    return ans;
}

/// Minimum Time To Complete Trips

/// Time Complexity - O(n * log(minTime * totalTrips))
/// Space Complexity - O(1)
bool Trips_Possible(vector<int>& time, long long curr_time, int& totalTrips) {
    long long trips = 0;
    for (int i = 0; i < time.size(); i++) {
        trips += (curr_time / time[i]);
    }
    if (trips >= totalTrips) {
        return true;
    }
    return false;
}

long long minimumTime(vector<int>& time, int totalTrips) {
    long long minele = *min_element(time.begin(), time.end());
    long long low = 1;
    long long high = totalTrips * minele;
    long long minTime = 0;

    while (low <= high) {
        long long mid = (low + high) / 2;
        if (Trips_Possible(time, mid, totalTrips) == true) {
            minTime = mid;
            high = mid - 1;
        } else {
            low = mid + 1;
        }
    }
    return minTime;
}

/// Maximize Score Of Numbers In Range

/// Time Complexity - O(nlogn + n * log(maxA))
/// Space Complexity - O(1)
bool canAchieveGap(const vector<int>& start, int d, long long gap) {
    // Greedily place the first point at the very start of the first interval
    long long prev = start[0];

    for (int i = 1; i < start.size(); ++i) {
        // We must place the next point at least 'gap' distance away
        long long needed = prev + gap;

        // If the required position exceeds the upper bound of this interval, we fail
        if (needed > (long long)start[i] + d) {
            return false;
        }

        // Otherwise, place it at the optimal position:
        // Either exactly at the 'needed' spot, or the start of the current interval
        // (whichever is larger, to ensure it sits inside the interval)
        prev = max((long long)start[i], needed);
    }
    return true;
}

int maxPossibleScore(vector<int>& start, int d) {
    // Step 1: Sort the starting positions
    sort(start.begin(), start.end());

    long long left = 0;
    // The theoretical max gap is the end of the last interval minus the start of the first
    long long right = (long long)start.back() + d - start.front();
    long long best_gap = 0;

    // Step 2: Binary Search on the Answer
    while (left <= right) {
        long long mid = left + (right - left) / 2;

        if (canAchieveGap(start, d, mid)) {
            // We successfully spaced them out! Save it, and try a larger gap.
            best_gap = mid;
            left = mid + 1;
        } else {
            // Gap is too large. We ran out of room in the intervals.
            right = mid - 1;
        }
    }

    return best_gap;
}

/// Aggressive Cows

/// Time Complexity - O(nlogn + n * log(maxA))
/// Space Complexity - O(1)
bool Check_Possible_Minimum_Distance(int d, int* barns, int cows, int n) {
    int pos = barns[0];
    cows--;
    if (cows == 0) return true;

    for (int i = 1; i < n; i++) {
        if ((barns[i] - pos) >= d) {
            cows--;
            pos = barns[i];
        }
        if (cows == 0) {
            return true;
        }
    }
    return false;
}

int Aggressive_Cows(int* barns, int n, int cows) {
    sort(barns, barns + n);
    int low = 0;
    int high = barns[n - 1] - barns[0];
    int ans = 0;
    while (low <= high) {
        int mid = (low + high) / 2;
        if (Check_Possible_Minimum_Distance(mid, barns, cows, n) == true) {
            ans = max(ans, mid);
            low = mid + 1;
        } else {
            high = mid - 1;
        }
    }
    return ans;
}

/// Smallest Factorial Number

/// Time Complexity - O(log^2 N)
/// Space Complexity - O(1)
bool Possible_To_Make_N_Zeros(long long num, int N) {
    long long count = 0;
    long long val = 5;
    while (val <= num) {
        count += num / val;
        val = val * 5;
    }
    return count >= N;
}

int Smallest_Factorial(int N) {
    long long low = 0;
    long long high = 5LL * N;
    long long ans = 0;
    while (high >= low) {
        long long mid = (low + high) / 2;
        if (Possible_To_Make_N_Zeros(mid, N) == true) {
            ans = mid;
            high = mid - 1;
        } else {
            low = mid + 1;
        }
    }
    return ans;
}

/// Kth Smallest Absolute Difference Of Pairs

/// Time Complexity - O(nlogn + n * log(maxA))
/// Space Complexity - O(1)
bool No_Of_Possible_Pair(int* arr, int n, int diff, int k) {
    // Count pairs (i < j) with arr[j] - arr[i] <= diff using two pointers
    long long count = 0;
    int i = 0;
    for (int j = 0; j < n; j++) {
        while (arr[j] - arr[i] > diff) {
            i++;
        }
        count += j - i;
    }
    return count >= k;
}

int kthDiff(int* arr, int n, int k) {
    sort(arr, arr + n);
    int low = 0;
    int high = arr[n - 1] - arr[0];
    int ans = high;
    while (high >= low) {
        int mid = (low + high) / 2;
        if (No_Of_Possible_Pair(arr, n, mid, k) == true)  /// Number of pairs difference less than or equal to mid
        {
            ans = mid;
            high = mid - 1;
        } else {
            low = mid + 1;
        }
    }
    return ans;
}

/// Boats To Save People

/// Time Complexity - O(nlogn)
/// Space Complexity - O(1)
int numRescueBoats(vector<int>& weight, int limit) {
    sort(weight.begin(), weight.end());
    int i = 0;
    int j = weight.size() - 1;
    int boats = 0;

    while (i <= j) {
        if (weight[i] + weight[j] <= limit) {
            i++;
            j--;
        } else {
            j--;
        }
        boats++;
    }
    return boats;
}

/// Minimum Limit Of Balls In A Bag

/// Time Complexity - O(n * log(maxA))
/// Space Complexity - O(1)
int minimumSize(vector<int>& arr, int mop) {
    int low = 1;
    int high = *max_element(arr.begin(), arr.end());
    int ans = high;

    while (low <= high) {
        int mid = (low + high) / 2;
        int max_op = 0;

        for (int i = 0; i < arr.size(); i++) {
            if (arr[i] > mid) {
                if (arr[i] % mid == 0) {
                    max_op += (arr[i] / mid - 1);
                } else {
                    max_op += (arr[i] / mid);
                }
            }
        }
        if (max_op <= mop) {
            ans = mid;
            high = mid - 1;
        } else {
            low = mid + 1;
        }
    }
    return ans;
}

/// Minimize The Maximum Difference Of Pairs

/// Time Complexity - O(nlogn + n * log(maxA))
/// Space Complexity - O(1)
int minimizeMax(vector<int>& nums, int p) {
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

/// Maximum Number Of Tasks You Can Assign

/// Time Complexity - O(nlogn + mlogm + x * logx * logx) where n = tasks.size(), m = workers.size(), x = min(n, m)
/// Space Complexity - O(x)
bool canComplete(int k, const vector<int>& tasks, const vector<int>& workers, int pills, int strength) {
    // We only care about the 'k' strongest workers
    multiset<int> availableWorkers;
    for (int i = workers.size() - k; i < workers.size(); i++) {
        availableWorkers.insert(workers[i]);
    }

    int pillsLeft = pills;

    // Loop through the 'k' easiest tasks, from HARDEST to EASIEST
    for (int i = k - 1; i >= 0; i--) {
        int currentTask = tasks[i];

        // Get the strongest available worker
        auto strongestWorker = prev(availableWorkers.end());

        if (*strongestWorker >= currentTask) {
            // They can do it without a pill. Use them!
            availableWorkers.erase(strongestWorker);
        } else if (pillsLeft > 0) {
            // We must use a pill. Find the WEAKEST worker who can do it with a pill.
            // We need worker + strength >= currentTask  -->  worker >= currentTask - strength
            auto pillWorker = availableWorkers.lower_bound(currentTask - strength);

            if (pillWorker != availableWorkers.end()) {
                // Found someone! Use the pill and remove them.
                availableWorkers.erase(pillWorker);
                pillsLeft--;
            } else {
                // Even with a pill, nobody is strong enough.
                return false;
            }
        } else {
            // No pills left, and the strongest worker can't do it.
            return false;
        }
    }
    return true;
}

int maxTaskAssign(vector<int>& tasks, vector<int>& workers, int pills, int strength) {
    sort(tasks.begin(), tasks.end());
    sort(workers.begin(), workers.end());

    int low = 0;
    // The maximum tasks we can do is limited by whichever is smaller: tasks or workers
    int high = min(tasks.size(), workers.size());
    int maxTasks = 0;

    // Binary Search the number of tasks
    while (low <= high) {
        int mid = low + (high - low) / 2;

        if (canComplete(mid, tasks, workers, pills, strength)) {
            maxTasks = mid;
            low = mid + 1; // Try to complete MORE tasks
        } else {
            high = mid - 1; // Try completing FEWER tasks
        }
    }

    return maxTasks;
}

/// House Robber IV

/// Time Complexity - O(n * log(maxA))
/// Space Complexity - O(1)
bool canStealKHouses(const vector<int>& arr, int k, int capability) {
    int count = 0;
    int i = 0;
    while (i < arr.size()) {
        if (arr[i] <= capability) {
            count++;
            i += 2;
        } else {
            i++;
        }
    }
    return count >= k;
}

int minCapability(vector<int>& arr, int k) {
    int left = *min_element(arr.begin(), arr.end());
    int right = *max_element(arr.begin(), arr.end());
    int res = left;

    while (left <= right) {
        int mid = (left + right) / 2;
        if (canStealKHouses(arr, k, mid)) {
            res = mid;
            right = mid - 1;
        } else {
            left = mid + 1;
        }
    }
    return res;
}

/// Maximize The Minimum Powered City

/// Time Complexity - O(n * log(sum + k))
/// Space Complexity - O(n)
bool canAchieve(long long target, const vector<int>& stations, int r, int k) {
    int n = stations.size();
    vector<long long> addedStations(n, 0); // Tracks where we build NEW stations

    long long currentAddedPower = 0;  // Power from newly built stations in range
    long long initialWindowPower = 0; // Power from original stations in range
    long long budgetUsed = 0;

    // Setup the initial window for City 0 (from index 0 to r)
    for (int i = 0; i < r && i < n; i++) {
        initialWindowPower += stations[i];
    }

    // Walk through every city
    for (int i = 0; i < n; i++) {
        // 1. Add the city entering the right side of the window
        if (i + r < n) {
            initialWindowPower += stations[i + r];
        }
        // 2. Subtract the city falling out of the left side of the window
        if (i - r - 1 >= 0) {
            initialWindowPower -= stations[i - r - 1];
            currentAddedPower -= addedStations[i - r - 1]; // Also remove old NEW stations
        }

        // Total power is the original plants + the plants we just built
        long long totalPower = initialWindowPower + currentAddedPower;

        // 3. The Greedy Check
        if (totalPower < target) {
            long long needed = target - totalPower;
            budgetUsed += needed;

            // If we ran out of budget, this target is impossible
            if (budgetUsed > k) return false;

            // Build the new station as far right as possible (i + r)
            // (or at the last city if i + r is out of bounds)
            int bestSpot = min(n - 1, i + r);
            addedStations[bestSpot] += needed;

            // Since we built it inside our current window, add to currentAddedPower
            currentAddedPower += needed;
        }
    }

    return true;
}

long long maxPower(vector<int>& stations, int r, int k) {
    long long low = 0;
    // The absolute theoretical maximum power is if we put ALL 'k' stations
    // into one spot, added to the sum of all existing stations.
    long long high = accumulate(stations.begin(), stations.end(), 0LL) + k;
    long long ans = 0;

    // Binary Search the Target Power
    while (low <= high) {
        long long mid = low + (high - low) / 2;

        if (canAchieve(mid, stations, r, k)) {
            ans = mid;         // It works! Save it.
            low = mid + 1;     // Try to push the minimum power even higher.
        } else {
            high = mid - 1;    // Too greedy. We ran out of budget.
        }
    }

    return ans;
}

/// Find The Missing Number In Arithmetic Progression

/// Time Complexity - O(logn)
/// Space Complexity - O(1)
int missingNumber(vector<int>& arr) {
    int n = arr.size();
    long long d = ((long long)arr[n - 1] - arr[0]) / n;            // n gaps between n + 1 terms
    int lo = 0, hi = n - 1;

    while (lo < hi) {
        int mid = lo + (hi - lo) / 2;
        if ((long long)arr[mid] == (long long)arr[0] + (long long)mid * d)
            lo = mid + 1;                                           // still on the progression
        else
            hi = mid;                                               // the gap is at mid or before
    }
    return (int)((long long)arr[0] + (long long)lo * d);           // the value that should be at index lo
}

/// Special Array With X Elements Greater Than Or Equal X

/// Time Complexity - O(nlogn)
/// Space Complexity - O(1)
int Count_Element_In_Array(int x, vector<int>& arr, int n) {
    int idx = lower_bound(arr.begin(), arr.end(), x) - arr.begin();
    return (n - idx);
}

int specialArray(vector<int>& arr) {
    sort(arr.begin(), arr.end());
    int n = arr.size();

    int si = 0;
    int ei = arr[n - 1];

    while (si <= ei) {
        int mid = (si + ei) / 2;
        int num_ele = Count_Element_In_Array(mid, arr, n);
        if (mid == num_ele) {
            return mid;
        } else if (mid < num_ele) {
            si = mid + 1;
        } else {
            ei = mid - 1;
        }
    }
    return -1;
}

/// Ways To Split Array Into Three Subarrays

/// Time Complexity - O(nlogn)
/// Space Complexity - O(n)
int waysToSplit(vector<int>& nums) {
    int n = nums.size();
    long long MOD = 1e9 + 7;

    // Prefix sum array
    vector<long long> pref(n);
    pref[0] = nums[0];
    for (int i = 1; i < n; i++) {
        pref[i] = pref[i - 1] + nums[i];
    }

    long long totalWays = 0;
    long long totalSum = pref[n - 1];

    // i is the end of the first part, it must leave at least 2 elements for the other parts
    for (int i = 0; i <= n - 3; i++) {
        long long leftSum = pref[i];

        // Earliest end of the middle part: mid sum >= left sum, so pref[j] >= 2 * leftSum
        int low = i + 1, high = n - 2;
        int min_j = -1;
        while (low <= high) {
            int mid = low + (high - low) / 2;
            if (pref[mid] >= 2 * leftSum) {
                min_j = mid;
                high = mid - 1;
            } else {
                low = mid + 1;
            }
        }

        // Latest end of the middle part: mid sum <= right sum, so 2 * pref[j] <= totalSum + leftSum
        low = i + 1;
        high = n - 2;
        int max_j = -1;
        while (low <= high) {
            int mid = low + (high - low) / 2;
            if (2 * pref[mid] <= totalSum + leftSum) {
                max_j = mid;
                low = mid + 1;
            } else {
                high = mid - 1;
            }
        }

        if (min_j != -1 && max_j != -1 && min_j <= max_j) {
            totalWays = (totalWays + (max_j - min_j + 1)) % MOD;
        }
    }
    return totalWays;
}

/// Frequency Of The Most Frequent Element

/// Time Complexity - O(nlogn)
/// Space Complexity - O(1)
bool Is_Possible(vector<int>& arr, int mid, int k) {
    long long window_sum = 0;
    for (int i = 0; i < mid; i++) {
        window_sum += arr[i];
    }

    // Make the whole window equal to its largest element (the last one)
    if (1LL * arr[mid - 1] * mid - window_sum <= k) {
        return true;
    }

    int j = 0;
    for (int i = mid; i < arr.size(); i++) {
        window_sum -= arr[j];
        window_sum += arr[i];

        if (1LL * arr[i] * mid - window_sum <= k) {
            return true;
        }
        j++;
    }
    return false;
}

int maxFrequency(vector<int>& arr, int k) {
    int low = 1;
    int high = arr.size();
    int ans = 0;
    sort(arr.begin(), arr.end());

    while (low <= high) {
        int mid = (low + high) / 2;
        if (Is_Possible(arr, mid, k) == true) {
            ans = mid;
            low = mid + 1;
        } else {
            high = mid - 1;
        }
    }
    return ans;
}

/// Sum Of Mutated Array Closest To Target

/// Time Complexity - O(n * log(maxA))
/// Space Complexity - O(1)
int Get_Sum(vector<int>& arr, int mid) {
    int sum = 0;
    int n = arr.size();
    for (int i = 0; i < n; i++) {
        sum += min(arr[i], mid);
    }
    return sum;
}

int findBestValue(vector<int>& arr, int target) {
    int low = 0;
    int high = *max_element(arr.begin(), arr.end());

    int left_diff = INT_MAX;
    int right_diff = INT_MAX;

    int left_val = -1;
    int right_val = -1;

    while (low <= high) {
        int mid = (low + high) / 2;
        int sum = Get_Sum(arr, mid);
        if (sum <= target) {
            if (abs(target - sum) < left_diff) {
                left_diff = abs(target - sum);
                left_val = mid;
            }
            low = mid + 1;
        } else {
            if (abs(target - sum) < right_diff) {
                right_diff = abs(target - sum);
                right_val = mid;
            }
            high = mid - 1;
        }
    }
    return left_diff <= right_diff ? left_val : right_val;
}

/// Maximum Number Of Removable Characters

/// Time Complexity - O(n * logr) where n = s.size(), r = removable.size()
/// Space Complexity - O(n) for the copy of the string
bool isPossible(string str, const string& temp, int mid, vector<int>& removable) {
    for (int i = 0; i < mid; i++) {
        str[removable[i]] = '-';
    }

    int i = 0;
    int j = 0;

    while (i < str.size() && j < temp.size()) {
        if (str[i] == temp[j]) {
            i++;
            j++;
        } else {
            i++;
        }
    }
    if (j == temp.size()) {
        return true;
    }
    return false;
}

int maximumRemovals(string str, string temp, vector<int>& removable) {
    int low = 0;
    int high = removable.size();
    int ans = 0;

    while (low <= high) {
        int mid = (low + high) / 2;
        if (isPossible(str, temp, mid, removable) == true) {
            ans = mid;
            low = mid + 1;
        } else {
            high = mid - 1;
        }
    }
    return ans;
}

/// Kth Smallest Product Of Two Sorted Arrays

/// Time Complexity - O(n * logm * log(maxProduct)) where n = nums1.size(), m = nums2.size()
/// Space Complexity - O(1)
long long countPairs(const vector<int>& nums1, const vector<int>& nums2, long long mid) {
    long long count = 0;

    for (long long x : nums1) {
        if (x >= 0) {
            // Products increase from left to right, count the elements from the left which are <= mid
            int left = 0, right = nums2.size() - 1;
            int valid_elements = 0;

            while (left <= right) {
                int m = left + (right - left) / 2;
                if (x * nums2[m] <= mid) {
                    valid_elements = m + 1;
                    left = m + 1;
                } else {
                    right = m - 1;
                }
            }
            count += valid_elements;
        } else {
            // Products decrease from left to right, count the elements from the right which are <= mid
            int left = 0, right = nums2.size() - 1;
            int first_valid_index = nums2.size();

            while (left <= right) {
                int m = left + (right - left) / 2;
                if (x * nums2[m] <= mid) {
                    first_valid_index = m;
                    right = m - 1;
                } else {
                    left = m + 1;
                }
            }
            count += (nums2.size() - first_valid_index);
        }
    }
    return count;
}

long long kthSmallestProduct(vector<int>& nums1, vector<int>& nums2, long long k) {
    // The constraints say max absolute value is 10^5, so max product is 10^10
    long long low = -1e10;
    long long high = 1e10;
    long long ans = high;

    // Main Binary Search on the Answer
    while (low <= high) {
        long long mid = low + (high - low) / 2;

        if (countPairs(nums1, nums2, mid) >= k) {
            ans = mid;         // This product works, save it!
            high = mid - 1;    // Try to find an even smaller product
        } else {
            low = mid + 1;     // Not enough pairs, we need a larger product
        }
    }

    return ans;
}

/// Heaters

/// Time Complexity - O(nlogn + mlogm + n * logm) where n = houses.size(), m = heaters.size()
/// Space Complexity - O(1)
int findRadius(vector<int>& houses, vector<int>& heaters) {
    sort(heaters.begin(), heaters.end());
    int radius = 0;

    for (int h : houses) {
        auto it = lower_bound(heaters.begin(), heaters.end(), h);     // first heater at or right of the house
        int best = INT_MAX;
        if (it != heaters.end()) best = min(best, *it - h);           // distance to the right heater
        if (it != heaters.begin()) best = min(best, h - *prev(it));   // distance to the left heater
        radius = max(radius, best);                                   // the worst house decides
    }
    return radius;
}

/// Ternary Search In A Sorted Array

/// Time Complexity - O(log3 n)
/// Space Complexity - O(1)
int ternarySearch(int arr[], int n, int key) {
    int l = 0;
    int r = n - 1;
    while (r >= l) {
        int mid1 = l + ((r - l) / 3);
        int mid2 = r - ((r - l) / 3);

        if (arr[mid1] == key) {
            return mid1;
        }
        if (arr[mid2] == key) {
            return mid2;
        }

        if (key < arr[mid1]) {
            r = mid1 - 1;
        } else if (key > arr[mid2]) {
            l = mid2 + 1;
        } else {
            l = mid1 + 1;
            r = mid2 - 1;
        }
    }
    return -1;
}

/// Kth Smallest Element In A Row-wise And Column-wise Sorted Matrix

/// Time Complexity - O(n * logn * log(range))
/// Space Complexity - O(1)
int kthSmallest(vector<vector<int>>& arr, int k) {
    int n = arr.size();
    int low = arr[0][0];
    int high = arr[n - 1][n - 1];
    int ans = arr[0][0];
    while (low <= high) {
        int mid = (low + high) / 2;
        int numOfElementLessThanOrEqual = 0;
        for (int i = 0; i < n; i++) {
            numOfElementLessThanOrEqual += (upper_bound(arr[i].begin(), arr[i].end(), mid) - arr[i].begin());
        }
        if (numOfElementLessThanOrEqual < k) {
            low = mid + 1;
        } else {
            ans = mid;
            high = mid - 1;
        }
    }
    return ans;
}

/// Maximum White Tiles Covered By A Carpet

/// Time Complexity - O(nlogn)
/// Space Complexity - O(1)
int maximumWhiteTiles(vector<vector<int>>& tiles, int carpetLen) {
    // Step 1: Sort tiles by their start positions
    sort(tiles.begin(), tiles.end());

    int max_cover = 0;
    int current_cover = 0;
    int left = 0, right = 0;

    // Step 2: Sliding window
    while (max_cover < carpetLen && right < tiles.size()) {
        // Check if the carpet covers the entire right tile segment
        // Carpet ends at: tiles[left][0] + carpetLen - 1
        if (tiles[left][0] + carpetLen > tiles[right][1]) {
            current_cover += tiles[right][1] - tiles[right][0] + 1;
            max_cover = max(max_cover, current_cover);
            right++;
        } else {
            // The carpet ends somewhere inside tiles[right] (or before it)
            // Calculate the partial overlap
            int carpet_end = tiles[left][0] + carpetLen - 1;
            int partial_cover = max(0, carpet_end - tiles[right][0] + 1);

            max_cover = max(max_cover, current_cover + partial_cover);

            // We've reached the limit for this 'left' starting position.
            // Move the window forward by dropping the left-most tile segment.
            current_cover -= (tiles[left][1] - tiles[left][0] + 1);
            left++;
        }
    }

    return max_cover;
}

/// Separate Squares I

/// Time Complexity - O(n * 100) = O(n), binary search runs a fixed 100 times
/// Space Complexity - O(1)
double calculateArea(vector<vector<int>>& squares, double currentY);

double separateSquares(vector<vector<int>>& squares) {
    double totalArea = 0;
    double low = 2e9, high = 0; // Use safer initial bounds

    // 1. Calculate Total Area and Bounds carefully
    for (auto& sq : squares) {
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
    for (int i = 0; i < 100; i++) {
        double mid = low + (high - low) / 2.0;

        if (calculateArea(squares, mid) >= halfArea) {
            high = mid; // Too high, go down
        } else {
            low = mid;  // Too low, go up
        }
    }

    // 3. Return the calculated bound, NOT 0
    return high;
}

double calculateArea(vector<vector<int>>& squares, double currentY) {
    double area = 0;
    for (auto& sq : squares) {
        double y = sq[1];
        double l = sq[2];
        double top = y + l; // Use double to avoid overflow

        if (y >= currentY) {
            continue; // Square is fully above
        } else if (top <= currentY) {
            area += l * l; // Square is fully below
        } else {
            // Square is cut by the line
            area += l * (currentY - y);
        }
    }
    return area;
}

/// Minimum Cost To Make Array Equal

/// Time Complexity - O(n * log(maxA))
/// Space Complexity - O(1)
long long Get_Total_Cost(vector<int>& arr, vector<int>& cost, int mid_val) {
    long long temp_ans = 0;
    for (int i = 0; i < arr.size(); i++) {
        temp_ans += 1LL * abs(arr[i] - mid_val) * cost[i];
    }
    return temp_ans;
}

long long minCost(vector<int>& arr, vector<int>& cost) {
    long long res = LLONG_MAX;
    int low = *min_element(arr.begin(), arr.end());
    int high = *max_element(arr.begin(), arr.end());

    // Total cost is convex, so compare the cost at mid and mid + 1
    while (low <= high) {
        int mid = low + (high - low) / 2;
        long long cost1 = Get_Total_Cost(arr, cost, mid);
        long long cost2 = Get_Total_Cost(arr, cost, mid + 1);
        res = min(res, min(cost1, cost2));
        if (cost1 > cost2) {
            low = mid + 1;
        } else {
            high = mid - 1;
        }
    }
    return res;
}

/// Median Of A Row-wise And Column-wise Sorted Matrix

/// Time Complexity - O(n * logm * log(range))
/// Space Complexity - O(1)
int median(vector<vector<int>>& matrix) {
    int n = matrix.size();
    int m = matrix[0].size();

    // Search between the smallest and the largest element of the matrix
    int low = INT_MAX, high = INT_MIN;
    for (int i = 0; i < n; i++) {
        low = min(low, matrix[i][0]);
        high = max(high, matrix[i][m - 1]);
    }
    int desired = (n * m) / 2;

    while (low <= high) {
        int mid = low + (high - low) / 2;
        int count = 0;

        // Count elements <= mid using binary search for each row
        for (int i = 0; i < n; i++) {
            count += upper_bound(matrix[i].begin(), matrix[i].end(), mid) - matrix[i].begin();
        }

        if (count <= desired) {
            low = mid + 1;
        } else {
            high = mid - 1;
        }
    }
    return low;
}

/// Fair Distribution Of Cookies

/// Time Complexity - O(logS * k^n) where S = sum of cookies
/// Space Complexity - O(n + k)
bool canDistribute(int idx, vector<int>& cookies, vector<int>& children, int limit) {
    if (idx == cookies.size())
        return true;

    for (int i = 0; i < children.size(); i++) {
        if (children[i] + cookies[idx] <= limit) {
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

int distributeCookies(vector<int>& cookies, int k) {
    sort(cookies.rbegin(), cookies.rend());  // big bags first to fail faster

    int low = *max_element(cookies.begin(), cookies.end());
    int high = accumulate(cookies.begin(), cookies.end(), 0);
    int ans = high;

    while (low <= high) {
        int mid = low + (high - low) / 2;

        vector<int> children(k, 0);
        if (canDistribute(0, cookies, children, mid)) {
            ans = mid;
            high = mid - 1;   // try smaller unfairness
        } else {
            low = mid + 1;    // need larger unfairness
        }
    }
    return ans;
}
