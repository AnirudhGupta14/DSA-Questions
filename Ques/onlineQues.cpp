
/// https://www.desiqna.in/19138/amazon-sde-1-2-sde-intern-oa-questions-kumar-k-2026-set-226
long long optimizeReservedConcurrency(vector<int> conc, vector<int> price) 
{
    int n = conc.size();
    
    // Group prices by their concurrency limit
    // map<concurrency_limit, list_of_prices>
    map<int, vector<int>> groups;
    for (int i = 0; i < n; i++) 
    {
        groups[conc[i]].push_back(price[i]);
    }
    
    // Max-Heap to store prices of functions that need a spot.
    // We use a Max-Heap because we want the most expensive item 
    // to "settle" at the current spot to avoid moving it further.
    priority_queue<int> pq;
    
    long long totalCost = 0;
    long long currentSumPrices = 0; // Sum of prices currently in the PQ
    
    // Iterator for the groups
    auto it = groups.begin();
    int currentVal = it->first;
    
    // Continue while there are groups to process OR there are leftover items in PQ
    while (it != groups.end() || !pq.empty()) 
    {
        
        // 1. Add new items that naturally start at 'currentVal'
        if (it != groups.end() && it->first == currentVal) 
        {
            for (int p : it->second) 
            {
                pq.push(p);
                currentSumPrices += p;
            }
            it++;
        }
        
        // Optimization: If PQ is empty, jump to the next available value in the map
        // instead of incrementing currentVal by 1 (handles large gaps).
        if (pq.empty() && it != groups.end()) 
        {
            currentVal = it->first;
            continue;
        }
        
        // 2. Decide who stays at 'currentVal'
        // The item with the HIGHEST price stays here (removed from PQ).
        if (!pq.empty()) 
        {
            int maxPrice = pq.top();
            pq.pop();
            currentSumPrices -= maxPrice;
            
            // All other items currently in PQ must move to 'currentVal + 1'
            // Moving them 1 step costs exactly 'currentSumPrices'.
            totalCost += currentSumPrices;
            
            // Move to the next slot
            currentVal++;
        }
    }
    
    return totalCost;
}


/// https://www.fastprep.io/problems/amazon-find-kth-minimum-vulnerability
vector<int> findKthMinimumVulnerability(int k, int m, vector<int>& vulnerability) 
{
    multiset<int> left;   // k smallest elements
    multiset<int> right;  // remaining elements
    vector<int> result;

    auto balance = [&]() {
        // Ensure left has exactly k elements
        while (left.size() > k) 
        {
            right.insert(*left.rbegin());
            left.erase(prev(left.end()));
        }

        while (left.size() < k && !right.empty()) 
        {
            left.insert(*right.begin());
            right.erase(right.begin());
        }
    };

    for (int i = 0; i < vulnerability.size(); i++) 
    {

        // Insert new element
        if (left.empty() || vulnerability[i] <= *left.rbegin()) 
        {
            left.insert(vulnerability[i]);
        } 
        else 
        {
            right.insert(vulnerability[i]);
        }

        balance();

        // Remove element if window exceeds size m
        if (i >= m) 
        {
            int out = vulnerability[i - m];

            if (left.find(out) != left.end()) 
            {
                left.erase(left.find(out));
            } 
            else 
            {
                right.erase(right.find(out));
            }

            balance();
        }

        // If valid window, record answer
        if (i >= m - 1) 
        {
            result.push_back(*left.rbegin());
        }
    }

    return result;
}

/// https://docs.google.com/document/d/1Z7mqLt4xTE6mOWmHUJyuxccJ_AjTvdJziZa-o1fXFtg/edit?tab=t.0
vector<int> solve(vector<int>& a)
 {
    int n = a.size();
    vector<int> result;

    // Step 1: Compute suffix mex
    vector<int> suffix_mex(n);
    vector<int> freq(n + 5, 0);

    int mex = 0;

    for (int i = n - 1; i >= 0; i--) 
    {
        
        freq[a[i]]++;
     
        while (freq[mex] > 0)
        {
            mex++;
        }

        suffix_mex[i] = mex;
    }

    // Step 2: Greedy segmentation
    int i = 0;

    while (i < n) 
    {
        int target_mex = suffix_mex[i];

        vector<int> temp_freq(n + 5, 0);
        int curr_mex = 0;
        int j = i;

        while (j < n) 
        { 
            temp_freq[a[j]]++;

            while (temp_freq[curr_mex] > 0)
            {
                curr_mex++;
            }

            if (curr_mex == target_mex) break;

            j++;
        }

        result.push_back(target_mex);
        i = j + 1;
    }

    return result;
}

/// https://www.desiqna.in/18857/amazon-oa-sde-intern-prefix-size-analyst-2025
int calculateMaxZeroes(vector<int> sequenceData)
{
    if (sequenceData.empty()) {
        return 0;
    }

    int maxZeroes = 0;
    // Initialize currentMin with the first element's value.
    // The first element can always become 0 (unless it starts as 0, but problem says positive integers).
    int currentMin = sequenceData[0];
    
    // Iterate through the array
    for (int x : sequenceData) 
    {
        // If the current number is smaller than or equal to the "bottleneck" (currentMin),
        // it means this number can reach 0 along with (or before) the previous numbers.
        if (x <= currentMin) 
        {
            maxZeroes++;
            currentMin = x; // This number is now the new bottleneck.
        }
        // If x > currentMin, it will be "blocked" when currentMin hits 0, so we ignore it.
    }

    return maxZeroes;
}

/// https://www.desiqna.in/18862/amazon-sde-1-oa-power-server-july-2025-kumar-k
long long findMinimumSum(int n, vector<int> power) 
{
    long long totalAdded = 0;

    // Iterate through the array up to the second to last element
    for (int i = 0; i < n - 1; i++) 
    {
        // If the current element is greater than the next one,
        // we have a "drop" that needs to be fixed.
        if (power[i] > power[i+1]) 
        {
            // Calculate the difference needed to bring power[i+1] up to power[i]
            int diff = power[i] - power[i+1];
            
            // We add this difference to the total cost.
            // (Conceptually, this adds 'diff' to the suffix starting at i+1, 
            // but we don't need to actually update the array because relative 
            // differences in the suffix remain unchanged).
            totalAdded += diff;
        }
    }

    return totalAdded;
}

/// https://itjobxs.com/156/amazon-oa-sde-1-and-sort-july-2025-kumar-k
int getSortingFactorK(vector<int> arr) 
{
    int n = arr.size();
    
    // Initialize with all 1s (represented by -1 in two's complement)
    // or a sufficiently large mask like 0xFFFFFFFF
    long long k_candidate = -1; 
    
    bool isSorted = true;

    for (int i = 0; i < n; ++i) {
        // If element is not in its correct position
        if (arr[i] != i) {
            isSorted = false;
            
            // If this is the first misplaced element found
            if (k_candidate == -1) 
            {
                k_candidate = arr[i];
            } 
            else 
            {
                // Determine the common bits shared by all misplaced elements
                k_candidate &= arr[i];
            }
        }
    }

    // If the array is already sorted, the problem asks to report 0
    if (isSorted)
    {
        return 0;
    }

    return (int)k_candidate;
}

/// https://www.desiqna.in/19127/amazon-sde-sde-intern-questions-kumar-24th-january-2026-set

// Function to find the shortest, lexicographically smallest path string
// from every node 'start' to every node 'end'.
// Returns a 10x10 matrix where adj[i][j] is the string path.
vector<vector<string>> precomputePaths(int x, int y) 
{
    vector<vector<string>> paths(10, vector<string>(10, ""));
    
    // Run BFS for each possible starting digit (0-9)
    for (int startNode = 0; startNode < 10; ++startNode) 
    {
        // minLen[v] stores the length of the shortest path found to v
        vector<int> minLen(10, 1e9); 
        // bestStr[v] stores the actual path string
        vector<string> bestStr(10, ""); 
        
        queue<pair<int, string>> q;
        
        // Initial moves (length 1)
        // Note: The path must be at least length 1 (we must make a move)
        int n1 = (startNode + x) % 10;
        int n2 = (startNode + y) % 10;
        
        string s1 = to_string(n1);
        string s2 = to_string(n2);
        
        // Push first neighbors
        if (s1.length() < minLen[n1] || (s1.length() == minLen[n1] && s1 < bestStr[n1])) {
            minLen[n1] = s1.length();
            bestStr[n1] = s1;
            q.push({n1, s1});
        }
        
        // Check n2 separately (even if n1 == n2, logic holds as we check minLen)
        if (s2.length() < minLen[n2] || (s2.length() == minLen[n2] && s2 < bestStr[n2])) {
            minLen[n2] = s2.length();
            bestStr[n2] = s2;
            q.push({n2, s2});
        }
        
        while (!q.empty()) {
            pair<int, string> curr = q.front();
            q.pop();
            int u = curr.first;
            string s = curr.second;
            
            // Optimization: If we found a better path to u already, skip processing this one
            if (s.length() > minLen[u] || (s.length() == minLen[u] && s > bestStr[u])) {
                continue;
            }
            
            // Try moving +x
            int v1 = (u + x) % 10;
            string path1 = s + to_string(v1);
            if (path1.length() < minLen[v1] || (path1.length() == minLen[v1] && path1 < bestStr[v1])) {
                minLen[v1] = path1.length();
                bestStr[v1] = path1;
                q.push({v1, path1});
            }
            
            // Try moving +y
            int v2 = (u + y) % 10;
            string path2 = s + to_string(v2);
            if (path2.length() < minLen[v2] || (path2.length() == minLen[v2] && path2 < bestStr[v2])) {
                minLen[v2] = path2.length();
                bestStr[v2] = path2;
                q.push({v2, path2});
            }
        }
        
        // Save the results for this startNode
        for (int i = 0; i < 10; i++) {
            paths[startNode][i] = bestStr[i];
        }
    }
    return paths;
}

string missingDigits(string config, int x, int y) {
    // 1. Validate the starting character
    // The sequence starts at cur=0. The first digit generated is (0+x)%10 or (0+y)%10.
    // config[0] must match one of these.
    int firstDigit = config[0] - '0';
    int startOption1 = (0 + x) % 10;
    int startOption2 = (0 + y) % 10;
    
    if (firstDigit != startOption1 && firstDigit != startOption2) {
        return "-1";
    }
    
    // 2. Precompute all shortest paths between digits
    vector<vector<string>> shortestPaths = precomputePaths(x, y);
    
    // 3. Build the result
    string result = "";
    result += config[0]; // Start with the first known character
    
    int currentDigit = firstDigit;
    
    for (size_t i = 1; i < config.length(); i++) {
        int targetDigit = config[i] - '0';
        
        // Find path from currentDigit to targetDigit
        string segment = shortestPaths[currentDigit][targetDigit];
        
        // If path is empty, it means target is unreachable
        if (segment == "") {
            return "-1";
        }
        
        result += segment;
        currentDigit = targetDigit;
    }
    
    return result;
}

/// https://www.desiqna.in/19126/amazon-sde-sde-intern-questions-kumar-24th-january-2026-set
int findMinimumOperations(vector<int> arr) {
    int n = arr.size();
    if (n <= 1) return 0;
    
    // Step 1: Find the position of 1
    int idx = -1;
    for (int i = 0; i < n; i++) {
        if (arr[i] == 1) {
            idx = i;
            break;
        }
    }
    
    // Step 2: Determine Orientation
    // Check the element to the right of 1 (handling wrap-around)
    int next_val = arr[(idx + 1) % n];
    
    if (next_val == 2) {
        // --- CASE 1: CYCLIC INCREASING ---
        // Example: [3, 4, 5, 1, 2]
        
        // Option A: Rotate Left until 1 is at index 0.
        // Cost is simply the current index of 1.
        int optionA = idx;
        
        // Option B: Reverse -> Align (as decreasing) -> Reverse
        // effectively rotating right.
        // Cost: 1 (Reverse) + (n - idx) (Rotations) + 1 (Reverse)
        // Note: The math simplifies to n - idx + 2.
        int optionB = (n - idx) % n + 2; 
        
        return min(optionA, optionB);
        
    } else {
        // --- CASE 2: CYCLIC DECREASING ---
        // Example: [2, 1, 5, 4, 3]
        
        // Option A: Rotate until 1 is at index (n-1), then Reverse.
        // Current pos: idx. Target pos: n-1.
        // Left Rotations needed: (idx - (n-1) + n) % n = (idx + 1) % n
        int rotations = (idx + 1) % n;
        int costA = rotations + 1; // +1 for the final Reverse
        
        // Option B: Reverse immediately, then solve as Cyclic Increasing.
        // After reverse, the array becomes Increasing.
        // The element '1' moves from 'idx' to 'n - 1 - idx'.
        int new_idx = n - 1 - idx;
        
        // Calculate costs for the new Increasing state
        int subOption1 = new_idx;
        int subOption2 = (n - new_idx) % n + 2;
        int costB = 1 + min(subOption1, subOption2);
        
        return min(costA, costB);
    }
}

/// https://www.desiqna.in/19089/amazon-sde-sde-intern-questions-kumar-december-2025-set-217

// Memoization: dp[idx][units_state] = max population saved from idx to end
unordered_map<int, unordered_map<string, int>> memo;

int findMaxPopulation(int idx, vector<int>& arr, vector<int>& units) 
{
    if (idx >= arr.size()) 
    {
        return 0;
    }
    
    // Create state key from units array
    string state = "";
    for (int i = 0; i < arr.size(); i++) 
    {
        state += to_string(units[i]);
    }
    
    // Check memoization
    if (memo.find(idx) != memo.end() && memo[idx].find(state) != memo[idx].end()) 
    {
        // Note: We need to return the saved value, but we're tracking currentSaved
        // This approach needs adjustment
        return memo[idx][state];
    }

    int security = units[idx];
    int result = 0;

    if (security == 1) 
    {
        // Option 1: Keep unit at city idx
        int keep = arr[idx] + findMaxPopulation(idx + 1, arr, units);
        
        // Option 2: Move unit to city idx-1
        int move = 0;
        if (idx > 0 && units[idx - 1] == 0) 
        {
            units[idx] = 0;
            units[idx - 1] = 1;
            move = arr[idx - 1] + findMaxPopulation(idx + 1, arr, units);
            units[idx - 1] = 0;
            units[idx] = 1;
        }
        
        result = max(keep, move);
    } 
    else 
    {
        // No unit, cannot protect
        result = findMaxPopulation(idx + 1, arr, units);
    }
    
    memo[idx][state] = result;
    return result;
}

int findMaxPopulationMain(vector<int>& arr, vector<int>& units) 
{
    memo.clear();
    int currentSaved = 0;

    if (units[0] == 1) 
    {
        currentSaved += arr[0];
    }
    
    return currentSaved + findMaxPopulation(1, arr, units);
}

long long findMaxPopulation(int n, vector<int>& population, string unit) {
    if (n == 0) return 0;

    // dp[i][0] = Max people protected in 0...i, where city i is NOT protected by a unit from i+1.
    // dp[i][1] = Max people protected in 0...i, where city i IS protected by a unit from i+1.
    
    // Using long long to prevent overflow
    vector<vector<long long>> dp(n, vector<long long>(2, -1e18));

    // Base Case: Index 0
    // 0: Unit at 0 stays (if exists)
    if (unit[0] == '1') dp[0][0] = population[0];
    else dp[0][0] = 0;

    // 1: Unit from 1 moves to 0 (requires unit at 1)
    if (n > 1 && unit[1] == '1') dp[0][1] = population[0];
    else dp[0][1] = -1e18; // Impossible

    for (int i = 1; i < n; i++) {
        // --- State 0: City i is NOT protected by i+1 ---
        // Option A: Unit at i stays at i (if unit[i] == '1')
        // We add population[i] to the best outcome of i-1 (which was State 0)
        long long stay = (unit[i] == '1') ? dp[i-1][0] + population[i] : -1e18;

        // Option B: Unit at i moved left to i-1 (if unit[i] == '1')
        // We took the unit away from i, so i is empty. 
        // We take the value from dp[i-1][1] (where i-1 grabbed our unit).
        long long moved_left = (unit[i] == '1') ? dp[i-1][1] : -1e18;

        // Option C: Unit at i is unused or doesn't exist.
        // i is unprotected. We just take the best result from i-1 (State 0).
        long long empty = dp[i-1][0];

        dp[i][0] = max({stay, moved_left, empty});


        // --- State 1: City i IS protected by i+1 ---
        // This is only possible if i+1 has a unit
        if (i + 1 < n && unit[i+1] == '1') {
            // We definitely get population[i] because i+1 moved here.
            // Since i+1 moved here, we need to know what happened at i?
            // The unit at i (if any) could have moved left or stayed unused.
            
            // Sub-option A: Unit at i moved left (to i-1)
            long long prev_took_ours = (unit[i] == '1') ? dp[i-1][1] : -1e18;
            
            // Sub-option B: Unit at i was unused/empty
            long long prev_normal = dp[i-1][0];

            dp[i][1] = population[i] + max(prev_took_ours, prev_normal);
        } else {
            dp[i][1] = -1e18; // Impossible
        }
    }

    // The answer is the best case at the last city (cannot pull from n)
    return max(dp[n-1][0], 0LL);
}

/// https://www.desiqna.in/19073/amazon-sde-sde-intern-questions-kumar-december-2025-set-212

/**
 * Function: getMinimumOperations
 * ------------------------------
 * Determines the minimum number of proper substring sorts required to sort the string.
 * Returns:
 * 0: Already sorted.
 * 1: Can be sorted by sorting one proper substring.
 * 2: Requires two operations (standard fallback for this problem type).
 */
int getMinimumOperations(string strValue) {
    int n = strValue.length();
    if (n <= 1) return 0;

    // 1. Check if already sorted
    bool isSorted = true;
    for (int i = 0; i < n - 1; i++) {
        if (strValue[i] > strValue[i + 1]) {
            isSorted = false;
            break;
        }
    }
    if (isSorted) return 0;

    // 2. Check if 1 operation is sufficient
    // Find the first and last indices that break the sorted order
    int first = 0;
    while (first < n - 1 && strValue[first] <= strValue[first + 1]) {
        first++;
    }
    // If we reached here, the array is not sorted, so 'first' is the start of the issue.
    // However, strictly speaking, the window must start at 'first' or earlier?
    // Let's use the greedy expansion logic.
    
    // Find the actual unsorted boundaries
    int left = 0, right = n - 1;
    while (left < n - 1 && strValue[left] <= strValue[left + 1]) left++;
    while (right > 0 && strValue[right] >= strValue[right - 1]) right--;
    
    // The core unsorted part is roughly [left, right]. 
    // We must initialize our window to cover at least the first violation.
    // Let's simply expand a window [l, r] starting from the first violation.
    
    int l = left;
    int r = right;
    
    // Note: If left >= right, it might be a local swap, but let's stick to the bounds.
    // We need to verify if we can make a VALID window [l, r] < N length.
    
    // Calculate min and max in the current mandatory window [l, r]
    char minVal = strValue[l];
    char maxVal = strValue[l];
    for (int k = l; k <= r; k++) {
        if (strValue[k] < minVal) minVal = strValue[k];
        if (strValue[k] > maxVal) maxVal = strValue[k];
    }

    // Expand Left: If the element before the window is greater than the window's min,
    // it must be included in the sort to be moved.
    while (l > 0 && strValue[l - 1] > minVal) {
        l--;
        if (strValue[l] < minVal) minVal = strValue[l]; // Update min if new element is smaller
    }

    // Expand Right: If the element after the window is smaller than the window's max,
    // it must be included.
    while (r < n - 1 && strValue[r + 1] < maxVal) {
        r++;
        if (strValue[r] > maxVal) maxVal = strValue[r]; // Update max if new element is larger
    }

    // Check if the resulting window is a proper substring
    if (r - l + 1 < n) {
        return 1;
    }

    // 3. If 1 operation is not enough, return 2
    return 2;
}

/// https://www.desiqna.in/18861/amazon-sde-1-oa-regex-string-july-2025-kumar-k 
string findLongestRegex(string x, string y, string z) {
    int n = x.length();
    int mismatchIndex = -1;

    // We want the "restricted" block (which is lexicographically larger than the full block)
    // to appear as late as possible to keep the overall string small.
    // So we look for the largest valid index k.
    for (int k = n - 1; k >= 0; k--) {
        if (z[k] != x[k] && z[k] != y[k]) {
            mismatchIndex = k;
            break;
        }
    }

    if (mismatchIndex == -1) {
        return "-1";
    }

    string result = "";
    string fullAlphabet = "";
    for (char c = 'A'; c <= 'Z'; c++) {
        fullAlphabet += c;
    }
    string fullBlock = "[" + fullAlphabet + "]";

    for (int i = 0; i < n; i++) {
        if (i == mismatchIndex) {
            // Construct the block that excludes z[i]
            string restrictedBlock = "[";
            for (char c = 'A'; c <= 'Z'; c++) {
                if (c != z[i]) {
                    restrictedBlock += c;
                }
            }
            restrictedBlock += "]";
            result += restrictedBlock;
        } else {
            // Use the full alphabet block for maximum length
            result += fullBlock;
        }
    }

    return result;
}

/// https://itjobxs.com/150/amazon-oa-sde-1-march-2025-set-1

// Structure to keep track of original indices after sorting
struct Process {
    long long count;
    int id;
};

vector<int> getPotentialSurvivors(vector<int> robots) {
    int n = robots.size();
    if (n == 0) return {};
    if (n == 1) return {1};

    // 1. Store processes with their original 1-based indices
    vector<Process> sortedRobots(n);
    for (int i = 0; i < n; ++i) {
        sortedRobots[i] = { (long long)robots[i], i + 1 };
    }

    // 2. Sort based on robot count
    sort(sortedRobots.begin(), sortedRobots.end(), [](const Process& a, const Process& b) {
        return a.count < b.count;
    });

    // 3. Calculate Prefix Sums
    // prefixSum[i] holds the sum of robots from sorted index 0 to i
    vector<long long> prefixSum(n);
    prefixSum[0] = sortedRobots[0].count;
    for (int i = 1; i < n; ++i) {
        prefixSum[i] = prefixSum[i - 1] + sortedRobots[i].count;
    }

    vector<int> result;
    
    // The largest element (last in sorted array) is always a candidate.
    result.push_back(sortedRobots[n - 1].id);

    // 4. Iterate backwards to find cutoff
    for (int i = n - 2; i >= 0; --i) {
        // Condition: Can the sum of everything up to 'i' defeat the 'i+1'-th robot?
        // Note: We compare prefixSum[i] vs sortedRobots[i+1].count
        // If equal, the problem says "one process randomly wins", so it IS possible to win.
        if (prefixSum[i] >= sortedRobots[i + 1].count) {
            result.push_back(sortedRobots[i].id);
        } else {
            // If this group cannot beat the next single opponent, 
            // no one smaller can either. The chain breaks here.
            break;
        }
    }

    // 5. Sort indices to satisfy output requirement
    sort(result.begin(), result.end());
    
    return result;
}

/// https://www.desiqna.in/19072/amazon-intern-questions-kumar-december-2025-drone-deliveries
long long gcd(long long a, long long b) {
    while (b) {
        a %= b;
        swap(a, b);
    }
    return a;
}


long long lcm(long long a, long long b) {
    if (a == 0 || b == 0) return 0;
    return (a / gcd(a, b)) * b;
}

bool canComplete(long long totalTime, int charge1, int charge2, int delivery1, int delivery2) {
    // 1. Calculate how many times each drone must charge within totalTime
    long long c1_counts = totalTime / charge1;
    long long c2_counts = totalTime / charge2;
    
    // 2. Calculate how many times BOTH charge simultaneously (intersection)
    long long common_charge = totalTime / lcm(charge1, charge2);
    
    // 3. Calculate "Exclusive" slots
    // Slots where Drone 2 is charging but Drone 1 is NOT (Drone 1 gets these for free)
    long long only_d1_free = c2_counts - common_charge;
    
    // Slots where Drone 1 is charging but Drone 2 is NOT (Drone 2 gets these for free)
    long long only_d2_free = c1_counts - common_charge;
    
    // 4. Calculate "Common" slots where NEITHER is charging
    // Total Time - (Union of charging times)
    // Union = c1 + c2 - intersection
    long long charging_union = c1_counts + c2_counts - common_charge;
    long long both_free = totalTime - charging_union;
    
    // 5. Deduct deliveries completed during exclusive slots
    long long d1_remaining = max(0LL, (long long)delivery1 - only_d1_free);
    long long d2_remaining = max(0LL, (long long)delivery2 - only_d2_free);
    
    // 6. Check if common slots are enough for remaining tasks
    // Since only one drone can fly at a time, the sum of remaining work 
    // must be <= available shared time.
    return (d1_remaining + d2_remaining) <= both_free;
}

long long minDeliveryTime(int charge1, int charge2, int delivery1, int delivery2) {
    long long low = 1;
    // Upper bound estimation: In worst case, assume efficiency drops significantly.
    // A safe upper bound is roughly (d1+d2) * max(c1, c2) or just a large number sufficient for constraints.
    // Constraints: delivery up to 10^9. 4e14 is safe for long long.
    long long high = 400000000000000LL; 
    long long ans = high;

    while (low <= high) {
        long long mid = low + (high - low) / 2;
        
        if (canComplete(mid, charge1, charge2, delivery1, delivery2)) {
            ans = mid;
            high = mid - 1; // Try to find a smaller time
        } else {
            low = mid + 1; // Need more time
        }
    }
    
    return ans;
}

/// https://www.desiqna.in/19099/amazon-sde-sde-intern-questions-kumar-14th-december-2025-set
ll maxProfit(vector<int>& arr, ll M) 
{
    
    sort(arr.begin(), arr.end(), greater<int>());
    
    int n = arr.size();
    ll profit = 0;
    
    for (int i = 0; i < n && M > 0; i++) 
    {
        
        ll current = arr[i];
        ll next = (i == n-1) ? 0 : arr[i+1];
        
        ll count = i + 1;  // how many suppliers at this level
        
        ll diff = current - next;
        ll totalItems = count * diff;
        
        if (M >= totalItems) {
            
            // Sell full level
            ll sum = (diff * (current + next + 1)) / 2;
            profit += sum * count;
            M -= totalItems;
            
        } else {
            
            // Partial level
            ll fullRows = M / count;
            ll remainder = M % count;
            
            ll newVal = current - fullRows;
            
            ll sum = (fullRows * (current + newVal + 1)) / 2;
            profit += sum * count;
            
            profit += remainder * newVal;
            
            break;
        }
    }
    
    return profit;
}

/// https://www.desiqna.in/19088/amazon-sde-sde-intern-questions-kumar-december-2025-set-216
int calculateMinimumModifications(string node_status) {
    int n = node_status.length();
    int total_zeros = 0;
    int total_ones = 0;

    // Step 1: Count total zeros and ones in the entire string
    for (char c : node_status) {
        if (c == '0') {
            total_zeros++;
        } else {
            total_ones++;
        }
    }

    int min_mods = n; // Initialize with a safe maximum
    int current_zeros = 0;
    int current_ones = 0;

    // Step 2: Iterate through all possible split points (0 to n)
    // 'i' represents the length of the left partition (prefix)
    for (int i = 0; i <= n; ++i) {
        
        // --- Option A: Make string look like 00...0011...11 ---
        // Left part (0 to i-1) needs to be '0's. Cost = Number of '1's currently in left part.
        // Right part (i to n-1) needs to be '1's. Cost = Number of '0's remaining in right part.
        // Remaining 0s = Total 0s - Current 0s found so far.
        int cost_increasing = current_ones + (total_zeros - current_zeros);

        // --- Option B: Make string look like 11...1100...00 ---
        // Left part needs to be '1's. Cost = Number of '0's currently in left part.
        // Right part needs to be '0's. Cost = Number of '1's remaining in right part.
        int cost_decreasing = current_zeros + (total_ones - current_ones);

        // Track the lowest cost found so far
        min_mods = min({min_mods, cost_increasing, cost_decreasing});

        // Update counts for the next iteration (move 'i' forward)
        if (i < n) {
            if (node_status[i] == '0') {
                current_zeros++;
            } else {
                current_ones++;
            }
        }
    }

    return min_mods;
}

/// https://www.desiqna.in/19069/amazon-intern-questions-kumar-december-2025-divide-groups
vector<long> getTeamSkillDifference(vector<int> age, vector<int> skill) {
    int n = age.size();
    
    // Max-Heap for the Younger Group (Left side)
    // Stores pairs of {age, skill}
    priority_queue<pair<int, int>> maxHeapYounger;
    
    // Min-Heap for the Older Group (Right side)
    // Stores pairs of {age, skill}
    priority_queue<pair<int, int>, vector<pair<int, int>>, greater<pair<int, int>>> minHeapOlder;
    
    long long sumYounger = 0;
    long long sumOlder = 0;
    
    vector<long> results;
    
    for (int i = 0; i < n; ++i) {
        int currentAge = age[i];
        int currentSkill = skill[i];
        
        // Step 1: Decide which heap to push to initially
        if (maxHeapYounger.empty() || currentAge < maxHeapYounger.top().first) {
            maxHeapYounger.push({currentAge, currentSkill});
            sumYounger += currentSkill;
        } else {
            minHeapOlder.push({currentAge, currentSkill});
            sumOlder += currentSkill;
        }
        
        // Step 2: Rebalance the heaps
        // Constraint: maxHeap (Younger) size must be equal to minHeap (Older)
        // OR maxHeap can be larger by exactly 1.
        
        if (maxHeapYounger.size() > minHeapOlder.size() + 1) {
            // Move oldest from Younger group -> Older group
            pair<int, int> p = maxHeapYounger.top();
            maxHeapYounger.pop();
            sumYounger -= p.second;
            
            minHeapOlder.push(p);
            sumOlder += p.second;
        } 
        else if (minHeapOlder.size() > maxHeapYounger.size()) {
            // Move youngest from Older group -> Younger group
            pair<int, int> p = minHeapOlder.top();
            minHeapOlder.pop();
            sumOlder -= p.second;
            
            maxHeapYounger.push(p);
            sumYounger += p.second;
        }
        
        // Step 3: Calculate difference
        results.push_back(abs(sumYounger - sumOlder));
    }
    
    return results;
}

/// https://www.desiqna.in/19071/amazon-intern-questions-december-amazon-storage-segments
bool canAchieve(long min_segments, const vector<int>& num_segments, long m) {
    long total_units_formed = 0;
    
    for (int segments : num_segments) {
        // How many units of size 'min_segments' can this task fill?
        // Since segments from one task can't be mixed, we just divide.
        total_units_formed += (segments / min_segments);
        
        // Optimization: If we already met the requirement, no need to count further
        if (total_units_formed >= m) return true;
    }
    
    return total_units_formed >= m;
}

long getMaximumStorageEfficiency(int n, vector<int> num_segments, long m) {
    long low = 1;
    long high = 0;
    
    // The maximum possible answer is the size of the largest single task pile,
    // because a unit cannot contain segments from more than one task.
    for (int count : num_segments) {
        if (count > high) high = count;
    }
    
    long ans = 1;
    
    while (low <= high) {
        long mid = low + (high - low) / 2;
        
        // Avoid division by zero, though low starts at 1
        if (mid == 0) {
            low = 1;
            continue;
        }

        if (canAchieve(mid, num_segments, m)) {
            ans = mid;        // This is a valid efficiency, store it
            low = mid + 1;    // Try to find a higher efficiency
        } else {
            high = mid - 1;   // Too ambitious, reduce the efficiency target
        }
    }
    
    return ans;
}

/// https://www.desiqna.in/19070/amazon-intern-questions-kumar-december-2025-product-range
long long getPackingEfficiency(int n, vector<int> volumes, int k) 
{
    // Array to store the index of the Next Greater Element to the right
    vector<int> next_greater(n);
    stack<int> s;

    // Step 1: Find Next Greater Element indices
    // Iterate from right to left
    for (int i = n - 1; i >= 0; --i) 
    {
        // Remove elements that are smaller than current volume
        // We want the first element to the right that is LARGER
        while (!s.empty() && volumes[s.top()] < volumes[i]) {
            s.pop();
        }

        if (s.empty()) 
        {
            // No element to the right is greater
            next_greater[i] = n;
        } 
        else 
        {
            next_greater[i] = s.top();
        }

        s.push(i);
    }

    long long total_efficiency = 0;

    // Step 2: Calculate contribution of each element
    for (int i = 0; i < n; ++i) 
    {
        // We are looking for valid end positions 'E' of windows.
        // A window ending at E is valid for element i if:
        // 1. The window exists (E >= k - 1)
        // 2. The window contains i (E >= i)
        // 3. The window does not go past size k (E <= i + k - 1)
        // 4. The window does not include the "blocker" (next greater element) (E < next_greater[i])
        
        // Lower bound for window end index
        int lower_bound_end = max(i, k - 1);
        
        // Upper bound for window end index
        // min of:
        // 1. i + k - 1 (max reach of window starting at i)
        // 2. next_greater[i] - 1 (cannot include the next greater element)
        // 3. n - 1 (cannot go past array bounds)
        int upper_bound_end = min({i + k - 1, next_greater[i] - 1, n - 1});

        if (upper_bound_end >= lower_bound_end) {
            total_efficiency += (long long)(upper_bound_end - lower_bound_end + 1);
        }
    }

    return total_efficiency;
}

/// https://www.desiqna.in/18935/amazon-oa-online-marketplace-august-2025-kumar-k
int countPackages(const vector<int>& costs, int target) {
    int left = 0;
    int right = costs.size() - 1;
    int count = 0;

    while (left <= right) {
        // Case 1: Use a single item if it matches the target exactly
        // We check this first or during the 'sum > target' logic, 
        // but checking strictly inside the loop logic handles edge cases best.
        
        // If left == right, we only have one item left.
        if (left == right) {
            if (costs[right] == target) count++;
            break;
        }

        int current_sum = costs[left] + costs[right];

        if (current_sum == target) {
            // Found a pair {left, right}
            count++;
            left++;
            right--;
        } else if (current_sum < target) {
            // Sum is too small, need a larger value than costs[left]
            left++;
        } else {
            // Sum is too large.
            // Check if the larger item itself forms a package
            if (costs[right] == target) {
                count++;
                right--; // Used this item
            } else {
                right--; // Item too big to pair with smallest, and not target itself
            }
        }
    }
    return count;
}

int maxPackages(vector<int> itemCosts) {
    int n = itemCosts.size();
    if (n == 0) return 0;

    // Sort to enable two-pointer technique
    sort(itemCosts.begin(), itemCosts.end());

    // Step 1: Collect all possible candidate sums
    // A target sum must be either an item itself or the sum of two items.
    // Using a set to store unique sums to avoid redundant checks.
    set<int> possible_sums;
    
    for (int i = 0; i < n; ++i) {
        possible_sums.insert(itemCosts[i]); // Single item package cost
        for (int j = i + 1; j < n; ++j) {
            possible_sums.insert(itemCosts[i] + itemCosts[j]); // Pair package cost
        }
    }

    int max_pkg = 0;

    // Step 2: Iterate through every possible sum and find the best one
    for (int target : possible_sums) {
        int current_pkg_count = countPackages(itemCosts, target);
        if (current_pkg_count > max_pkg) {
            max_pkg = current_pkg_count;
        }
    }

    return max_pkg;
}

/// https://www.desiqna.in/18951/amazon-oa-coding-question-september-2025-kumar-k
long getConjugatePairs(string s) {
    long validSubstringsCount = 0;
    
    // We need to track two differences:
    // 1. Count(a) - Count(b)
    // 2. Count(c) - Count(d)
    int diff_ab = 0; 
    int diff_cd = 0;

    // Map to store the frequency of the states we have encountered.
    // Key: Pair {diff_ab, diff_cd}
    // Value: Number of times this state has occurred
    map<pair<int, int>, int> stateFrequency;

    // INITIALIZATION: 
    // Before reading any character, the difference is (0, 0).
    // We have seen this "empty prefix" state once.
    stateFrequency[{0, 0}] = 1;

    for (char ch : s) {
        // Update the running balances
        if (ch == 'a') {
            diff_ab++;
        } else if (ch == 'b') {
            diff_ab--;
        } else if (ch == 'c') {
            diff_cd++;
        } else if (ch == 'd') {
            diff_cd--;
        }

        // Create the current state key
        pair<int, int> currentState = {diff_ab, diff_cd};

        // If this state has been seen before, it means the substring 
        // between that previous occurrence and now has a net zero change.
        // That implies equal a/b and equal c/d in that substring.
        if (stateFrequency.count(currentState)) {
            validSubstringsCount += stateFrequency[currentState];
        }

        // Increment the frequency of the current state for future matches
        stateFrequency[currentState]++;
    }

    return validSubstringsCount;
}

/// https://www.desiqna.in/19066/amazon-intern-questions-kumar-december-2025-queue-problem
long long minOperations(int n, vector<int> centers) {
    // Step 1: Count the frequency of packages for each center
    map<int, int> frequency_map;
    int max_freq = 0;

    for (int center : centers) {
        frequency_map[center]++;
        // Track the maximum frequency found so far
        if (frequency_map[center] > max_freq) {
            max_freq = frequency_map[center];
        }
    }

    // Step 2: Apply the logic
    // Option 1: One center has > n/2 packages. Answer is max_freq.
    // Option 2: No center dominates. Answer is ceil(n / 2).
    // The formula max(max_freq, ceil(n/2)) covers both cases.
    
    // Note: (n + 1) / 2 is the integer math way to do ceil(n / 2)
    long long result = max((long long)max_freq, (long long)(n + 1) / 2);

    return result;
}

/// https://www.desiqna.in/19065/amazon-intern-questions-kumar-december-2025-capacity-server
long long maximumCapacity(vector<int> memory) {
    // Step 1: Sort the memory in descending order
    // This puts the largest potential backups first, followed immediately
    // by the largest valid primaries they can support.
    sort(memory.begin(), memory.end(), greater<int>());

    long long total_capacity = 0;
    int n = memory.size();

    // Step 2: Iterate through the sorted array in pairs
    // We take indices (0, 1), (2, 3), (4, 5)...
    // In every pair (i, i+1), memory[i] is the Backup and memory[i+1] is the Primary.
    for (int i = 0; i < n - 1; i += 2) {
        // Add the primary server's memory (the smaller of the pair) to the total
        total_capacity += memory[i + 1];
    }

    return total_capacity;
}

/// https://www.desiqna.in/18903/amazon-oa-catalog-server-august-2025-kumar-k
vector<long> useMinimumTokens(vector<int> warehouse, vector<vector<long>> catalog) {
    // Step 1: Calculate total capacity of all warehouses
    long long total_capacity = 0;
    for (int w : warehouse) {
        total_capacity += w;
    }

    // Step 2: Sort warehouses to find the "best fit" quickly
    sort(warehouse.begin(), warehouse.end());
    
    vector<long> results;

    // Step 3: Process each shipment
    for (const auto& shipment : catalog) {
        long long req_main = shipment[0];
        long long req_backup = shipment[1];

        // We want a warehouse W that satisfies:
        // 1. W >= req_main (to avoid Main Cost)
        // 2. W <= total_capacity - req_backup (to avoid Backup Cost)
        
        long long ideal_min = req_main;
        long long ideal_max = total_capacity - req_backup;

        // The cost function is convex (U-shaped). The minimum is found
        // at the warehouse capacity closest to the interval [ideal_min, ideal_max].
        // We can just search for the first warehouse >= ideal_min.
        
        // Find the first warehouse with capacity >= ideal_min
        auto it = lower_bound(warehouse.begin(), warehouse.end(), ideal_min);

        long long min_tokens = -1;

        // Helper Lambda to calculate cost for a specific warehouse capacity W
        auto calculate_cost = [&](long long W) {
            long long cost_main = max(0LL, req_main - W);
            
            // Capacity of others = Total - W
            // Cost backup = max(0, req_backup - (Total - W))
            //             = max(0, req_backup - Total + W)
            long long cost_backup = max(0LL, req_backup - (total_capacity - W));
            
            return cost_main + cost_backup;
        };

        // Check the warehouse we found (Candidate 1: >= ideal_min)
        if (it != warehouse.end()) {
            long long cost = calculate_cost(*it);
            if (min_tokens == -1 || cost < min_tokens) min_tokens = cost;
        }

        // Check the warehouse just before it (Candidate 2: < ideal_min)
        if (it != warehouse.begin()) {
            long long cost = calculate_cost(*prev(it));
            if (min_tokens == -1 || cost < min_tokens) min_tokens = cost;
        }
        
        // Also check against ideal_max boundary just in case the "valley" is wide
        // (Though logically checking around ideal_min is usually sufficient for this specific math)
        auto it2 = lower_bound(warehouse.begin(), warehouse.end(), ideal_max);
        if (it2 != warehouse.end()) {
             long long cost = calculate_cost(*it2);
             if (min_tokens == -1 || cost < min_tokens) min_tokens = cost;
        }
        if (it2 != warehouse.begin()) {
             long long cost = calculate_cost(*prev(it2));
             if (min_tokens == -1 || cost < min_tokens) min_tokens = cost;
        }

        results.push_back(min_tokens);
    }

    return results;
}

/// https://www.desiqna.in/19067/amazon-intern-questions-kumar-december-2025-pairs-centers
long long calculateOptimalBandwidth(vector<int> capacity, int connectionCount) {
    int n = capacity.size();
    
    // Step 1: Sort capacity to enable efficient counting and prefix sums
    sort(capacity.begin(), capacity.end());
    
    // Step 2: Create a Prefix Sum array. 
    // pref[i] stores the sum of the first i elements.
    // This helps us calculate the sum of a range of capacities in O(1).
    vector<long long> pref(n + 1, 0);
    for (int i = 0; i < n; ++i) {
        pref[i + 1] = pref[i] + capacity[i];
    }

    // Helper Lambda: Returns {count of pairs, sum of pairs} whose sum >= threshold
    auto getPairsStats = [&](long long threshold) -> pair<long long, long long> {
        long long count = 0;
        long long totalSum = 0;
        int ptr = n - 1; // Start pointer from the right end
        
        // Iterate through every element as the 'first' element of the pair
        for (int i = 0; i < n; ++i) {
            long long needed = threshold - capacity[i];
            
            // Move the right pointer to the left to find the start of valid elements
            // We want capacity[ptr] >= needed.
            // As capacity[i] increases, 'needed' decreases, so 'ptr' can move left.
            while (ptr >= 0 && capacity[ptr] >= needed) {
                ptr--;
            }
            
            // All elements from index (ptr + 1) to (n - 1) are valid partners for i
            long long numValidPartners = (n - 1) - ptr;
            
            if (numValidPartners > 0) {
                count += numValidPartners;
                
                // Add sum contribution:
                // 1. capacity[i] added 'numValidPartners' times
                totalSum += (long long)capacity[i] * numValidPartners;
                
                // 2. Sum of all the partners (capacity[ptr+1] ... capacity[n-1])
                // We use the prefix sum array for this: pref[n] - pref[ptr+1]
                totalSum += (pref[n] - pref[ptr + 1]);
            }
        }
        return {count, totalSum};
    };

    // Step 3: Binary Search for the optimal threshold
    long long low = 0;
    long long high = (long long)capacity.back() * 2 + 1; // Max possible sum + 1
    long long bestThreshold = 0;

    while (low <= high) {
        long long mid = low + (high - low) / 2;
        
        // If we have enough pairs with sum >= mid, try a higher threshold
        if (getPairsStats(mid).first >= connectionCount) {
            bestThreshold = mid;
            low = mid + 1;
        } else {
            // Not enough pairs, need to lower the bar
            high = mid - 1;
        }
    }

    // Step 4: Calculate final result
    pair<long long, long long> result = getPairsStats(bestThreshold);
    long long totalPairsFound = result.first;
    long long totalSum = result.second;

    // We might have included more pairs than required because multiple pairs 
    // can have the sum exactly equal to 'bestThreshold'.
    // We strictly remove the excess pairs. The excess pairs all have sum == bestThreshold.
    long long excessPairs = totalPairsFound - connectionCount;
    
    return totalSum - (excessPairs * bestThreshold);
}

// Driver code for verification
int main() {
    // Example from the image
    vector<int> capacity = {4, 3, 7, 3, 6};
    int connectionCount = 6;
    
    // Expected logic:
    // Pairs sorted sums: 14, 13, 13, 12, 11, 11...
    // Top 6 sums: 14 + 13 + 13 + 12 + 11 + 11 = 74
    
    cout << "Max Total Bandwidth: " << calculateOptimalBandwidth(capacity, connectionCount) << endl;
    
    return 0;
}

/// https://www.desiqna.in/19053/amazon-sde-1-oa-questions-kumar-k-december-2025-set-201
int calculateMinSwaps(int n, vector<int>& fileSize, vector<int>& affinity) {
    // 1. Frequency maps to check feasibility
    map<int, int> fileFreq;
    map<int, int> affFreq;
    
    // 2. Frequency map specifically for the conflicts
    map<int, int> conflictFreq;
    
    int totalConflicts = 0;

    // --- Step 1: Count Frequencies and Find Conflicts ---
    for (int i = 0; i < n; ++i) {
        fileFreq[fileSize[i]]++;
        affFreq[affinity[i]]++;
        
        if (fileSize[i] == affinity[i]) {
            totalConflicts++;
            conflictFreq[fileSize[i]]++;
        }
    }

    // --- Step 2: Check for Impossible Case ---
    // Rule: Total count of a value X in both arrays cannot exceed N.
    // If it does, by Pigeonhole Principle, a collision is unavoidable.
    for (auto const& [val, count] : fileFreq) {
        if (count + affFreq[val] > n) {
            return -1; 
        }
    }
    // Also check values in affinity that might not be in fileFreq
    for (auto const& [val, count] : affFreq) {
        if (fileFreq[val] + count > n) {
            return -1; 
        }
    }

    // --- Step 3: Find the "Bottleneck" (Max frequency of a single conflict value) ---
    int maxSingleConflictFreq = 0;
    for (auto const& [val, count] : conflictFreq) {
        if (count > maxSingleConflictFreq) {
            maxSingleConflictFreq = count;
        }
    }

    // --- Step 4: Apply the Formula ---
    // Option A: Pair up conflicts. Needs ceil(Total / 2) swaps.
    int swapsByPairing = (totalConflicts + 1) / 2;
    
    // Option B: Fix the most frequent conflict value. Needs maxSingleConflictFreq swaps.
    // We take the maximum of both requirements.
    return max(swapsByPairing, maxSingleConflictFreq);
}

/// https://www.desiqna.in/19112/amazon-sde-sde-intern-questions-kumar-10th-january-2026-set 
long calculateEfficiencyRisk(vector<int> process_id, int divisor) {
    long n = process_id.size();
    long risk_score = 0;
    
    // Map to store frequency of T values: (PrefixSum - index) % divisor
    unordered_map<long, int> freq_map;
    
    // To handle the sliding window removal efficiently, we need to recall T values.
    // We can store them in a vector. T[i] corresponds to index i in prefix sums (0 to n).
    vector<long> T(n + 1);
    
    // Initial state: Prefix sum at index 0 is 0.
    // index 0 represents the state "before any elements".
    // T[0] = (0 - 0) % divisor = 0
    T[0] = 0;
    freq_map[0]++;
    
    long current_prefix_sum = 0;
    
    for (int i = 0; i < n; ++i) {
        current_prefix_sum += process_id[i];
        
        // Current position in prefix sum array is i + 1 (because index 0 is empty prefix)
        int current_idx = i + 1;
        
        // Calculate transformed value: (P[R] - R) % k
        // We add 'divisor' before modulo to handle potential negative results if logic changes,
        // though strictly P[R] - R could be negative if values were small/negative.
        // Process IDs are usually positive, but (P[R] - R) can be negative if process_id[i] is 0.
        long val = (current_prefix_sum - current_idx) % divisor;
        if (val < 0) val += divisor;
        
        T[current_idx] = val;
        
        // SLIDING WINDOW CONSTRAINT: Length < divisor
        // Valid L must be > current_idx - divisor.
        // So we must remove the entry for index (current_idx - divisor) if it's still in the map.
        int index_to_remove = current_idx - divisor;
        if (index_to_remove >= 0) {
            freq_map[T[index_to_remove]]--;
        }
        
        // Add the number of times this specific value has appeared in the valid window
        risk_score += freq_map[val];
        
        // Add current value to map for future matches
        freq_map[val]++;
    }
    
    return risk_score;
}

/// https://www.desiqna.in/19049/amazon-sde-intern-oa-ctc-50-lpa-nov-2025
long long maximumAffinity(int n, vector<int> affinity, vector<vector<int>> rules) {
    // 1. Track which items are part of a rule
    // Using a boolean vector. Size is n+1 because rules are 1-based index.
    vector<bool> is_in_rule(n + 1, false);
    
    long long total_affinity_A = 0;

    // 2. Process all the Rule Pairs first
    // For each pair, Region A (who goes first/controls initiative) will 
    // greedily pick the larger value, forcing B to take the smaller one.
    for (const auto& rule : rules) {
        int idx1 = rule[0];
        int idx2 = rule[1];
        
        // Mark these indices as used
        is_in_rule[idx1] = true;
        is_in_rule[idx2] = true;
        
        // Get the actual affinity values (adjust for 1-based indexing)
        int val1 = affinity[idx1 - 1];
        int val2 = affinity[idx2 - 1];
        
        // Add the larger value to A's total
        total_affinity_A += max(val1, val2);
    }

    // 3. Collect all "Free" items (items not in any rule)
    vector<int> free_items;
    for (int i = 1; i <= n; ++i) {
        if (!is_in_rule[i]) {
            free_items.push_back(affinity[i - 1]);
        }
    }

    // 4. Process Free Items
    // Sort descending so A can pick the best available ones
    sort(free_items.begin(), free_items.end(), greater<int>());

    // A and B alternate picking. A goes first.
    // So A gets index 0, 2, 4...
    for (size_t i = 0; i < free_items.size(); i += 2) {
        total_affinity_A += free_items[i];
    }

    return total_affinity_A;
}

/// https://www.desiqna.in/18937/amazon-oa-remoteness-of-string-august-2025-kumar-k
int getRemoteness(string skill, string room) {
    int n = skill.length();
    int m = room.length();
    
    // Arrays to store the Earliest (L) and Latest (R) positions
    vector<int> L(n);
    vector<int> R(n);
    
    // Step 1: Fill L (Earliest possible position for each developer)
    // We scan rooms from left to right (0 to m-1)
    int room_idx = 0;
    for (int i = 0; i < n; ++i) {
        // Find the first room matching the current skill
        while (room_idx < m && room[room_idx] != skill[i]) {
            room_idx++;
        }
        L[i] = room_idx;
        room_idx++; // Move to next room for the next developer
    }
    
    // Step 2: Fill R (Latest possible position for each developer)
    // We scan rooms from right to left (m-1 to 0)
    room_idx = m - 1;
    for (int i = n - 1; i >= 0; --i) {
        // Find the last room matching the current skill
        while (room_idx >= 0 && room[room_idx] != skill[i]) {
            room_idx--;
        }
        R[i] = room_idx;
        room_idx--; // Move to previous room for the previous developer
    }
    
    // Step 3: Calculate the maximum gap between adjacent developers
    // We compare the 'Latest' position of the next developer 
    // vs the 'Earliest' position of the current developer.
    int max_remoteness = 0;
    
    // Iterate up to n-2 because we look at pairs (i, i+1)
    for (int i = 0; i < n - 1; ++i) {
        // Calculate gap: position of (i+1) - position of (i) - 1
        int current_gap = R[i+1] - L[i] - 1;
        
        if (current_gap > max_remoteness) {
            max_remoteness = current_gap;
        }
    }
    
    return max_remoteness;
}

/// https://www.desiqna.in/18858/amazon-oa-sde-intern-prices-manager-2025

// Helper function to calculate the mass needed to move for a specific window start L
long long calculateMass(int n, const vector<int>& prices, const vector<long long>& prefixSum, int d, long long L) {
    long long R = L + d - 1; // Upper bound of the target range

    // 1. Calculate Deficit: Sum of differences for elements < L
    // Find the first element >= L using binary search (lower_bound)
    auto it_low = lower_bound(prices.begin(), prices.end(), L);
    int idx_low = distance(prices.begin(), it_low); 
    
    // Sum of elements before idx_low is prefixSum[idx_low]
    // The target sum for these would be idx_low * L
    long long currentSumLow = prefixSum[idx_low];
    long long targetSumLow = (long long)idx_low * L;
    long long deficit = targetSumLow - currentSumLow;

    // 2. Calculate Excess: Sum of differences for elements > R
    // Find the first element > R using binary search (upper_bound)
    auto it_high = upper_bound(prices.begin(), prices.end(), R);
    int idx_high = distance(prices.begin(), it_high);

    // Sum of elements from idx_high to end
    long long currentSumHigh = prefixSum[n] - prefixSum[idx_high];
    long long countHigh = n - idx_high;
    long long targetSumHigh = countHigh * R;
    long long excess = currentSumHigh - targetSumHigh;

    // The amount we technically MUST move is the maximum of what we cut or what we add.
    return max(excess, deficit);
}

/*
 * Function to find the minimum number of operations
 */
long getMinimumOperations(int n, vector<int> prices, int k, int d) {
    // Edge case: if n is small or already satisfied
    if (n == 0) return 0;

    // Sort prices to use prefix sums and binary search
    sort(prices.begin(), prices.end());

    // If already valid (max - min < d), 0 operations
    if (prices.back() - prices.front() < d) return 0;

    // Precompute prefix sums for O(1) range sum queries
    vector<long long> prefixSum(n + 1, 0);
    for (int i = 0; i < n; ++i) {
        prefixSum[i + 1] = prefixSum[i] + prices[i];
    }

    // Binary Search for the optimal Lower Bound (L) of the target range
    // Range for L: min(prices) to max(prices)
    long long low = prices.front();
    long long high = prices.back();
    long long minMass = -1;

    while (low <= high) {
        long long mid = low + (high - low) / 2;
        long long R = mid + d - 1;
        
        // Calculate mass components manually to decide direction
        // (Re-implementing logic from helper slightly to get direction variables)
        
        // Deficit logic
        auto it_low = lower_bound(prices.begin(), prices.end(), mid);
        int idx_low = distance(prices.begin(), it_low); 
        long long deficit = ((long long)idx_low * mid) - prefixSum[idx_low];

        // Excess logic
        auto it_high = upper_bound(prices.begin(), prices.end(), R);
        int idx_high = distance(prices.begin(), it_high);
        long long excess = (prefixSum[n] - prefixSum[idx_high]) - ((long long)(n - idx_high) * R);

        long long currentMass = max(excess, deficit);

        // Update global minimum found so far
        if (minMass == -1 || currentMass < minMass) {
            minMass = currentMass;
        }

        // Decide which way to move the window
        if (excess > deficit) {
            // We are cutting too much from top (Window is too low). Raise L.
            low = mid + 1;
        } else {
            // We are filling too much at bottom (Window is too high). Lower L.
            high = mid - 1;
        }
    }

    // Calculate operations: ceil(minMass / k)
    // Using integer arithmetic: (numerator + denominator - 1) / denominator
    return (long)((minMass + k - 1) / k);
}

/// https://leetcode.com/discuss/post/6983766/amazon-oa-is-this-similar-to-any-lc-prob-4xhv/
long long countPalindromes(string s) {
    if (s.empty()) return 0;

    // Transform S into T to handle even/odd length palindromes uniformly
    // e.g., "aba" -> "^#a#b#a#$"
    string T = "^#";
    for (char c : s) {
        T += c;
        T += "#";
    }
    T += "$";

    int n = T.length();
    vector<int> P(n, 0);
    int C = 0, R = 0;
    long long palindromeCount = 0;

    for (int i = 1; i < n - 1; i++) {
        // P[i] equals min(mirror, available_range)
        int i_mirror = 2 * C - i; 
        if (R > i) {
            P[i] = min(R - i, P[i_mirror]);
        }

        // Attempt to expand palindrome centered at i
        while (T[i + 1 + P[i]] == T[i - 1 - P[i]]) {
            P[i]++;
        }

        // If palindrome centered at i expands past R,
        // adjust center based on expanded palindrome.
        if (i + P[i] > R) {
            C = i;
            R = i + P[i];
        }

        // Add the number of palindromes centered at this position
        // In Manacher's, P[i] represents the length of the palindrome in original string.
        // The number of palindromic substrings centered here is (P[i] + 1) / 2.
        palindromeCount += (P[i] + 1) / 2;
    }

    return palindromeCount;
}

/**
 * Main function to calculate Password Variability
 */
long long passwordVariability(string password) {
    long long n = password.length();

    // 1. Calculate Total number of substrings
    long long totalSubstrings = n * (n + 1) / 2;

    // 2. Count Palindromic Substrings
    long long totalPalindromes = countPalindromes(password);

    // 3. Apply Formula:
    // Variability = (Non-Palindromic Substrings) + (Original String)
    // Non-Palindromic = Total - Palindromic
    // Original String comes from reversing any palindrome.
    // Result = (Total - Palindromes) + 1
    
    return (totalSubstrings - totalPalindromes) + 1;
}

/// https://leetcode.com/discuss/post/6963062/amazon-oa-problem-by-azeem_cwa-kaov/

// Helper function to count subarrays with at most 'k' distinct elements.
// This uses the Sliding Window technique.
long long countSubarraysWithAtMost(int k, int n, const vector<int>& nums) {
    if (k == 0) return 0;

    long long count = 0;
    int left = 0;
    int distinctCount = 0;
    
    // Frequency map to track elements in the current window
    // Optimization: Since N <= 10^5, coordinate compression or a simple array 
    // (if values are small) is faster, but map is safer for generic inputs.
    unordered_map<int, int> freq; 

    for (int right = 0; right < n; ++right) {
        // Add element at 'right' to the window
        if (freq[nums[right]] == 0) {
            distinctCount++;
        }
        freq[nums[right]]++;

        // If distinct elements exceed k, shrink window from the left
        while (distinctCount > k) {
            freq[nums[left]]--;
            if (freq[nums[left]] == 0) {
                distinctCount--;
            }
            left++;
        }

        // All subarrays ending at 'right' and starting anywhere from 'left' to 'right'
        // have <= k distinct elements.
        count += (right - left + 1);
    }
    return count;
}

int findMedianUniqueness(vector<int> initialArray) {
    int n = initialArray.size();
    long long totalSubarrays = (long long)n * (n + 1) / 2;
    
    // We want the element at this 0-based index in the hypothetical sorted array
    // of uniqueness counts.
    // For even total length, problem asks for min(middle1, middle2), which is the lower one.
    long long targetIndex = (totalSubarrays - 1) / 2;
    // We want the k-th smallest value, where k is 1-based rank:
    long long targetRank = targetIndex + 1;

    // Binary Search on the Answer
    // The range of possible distinct elements is [1, N]
    int low = 1, high = n;
    int median = n;

    while (low <= high) {
        int mid = low + (high - low) / 2;
        
        // Count how many subarrays have <= mid distinct elements
        if (countSubarraysWithAtMost(mid, n, initialArray) >= targetRank) {
            // If we have enough subarrays, 'mid' could be the median,
            // or the median could be smaller.
            median = mid;
            high = mid - 1;
        } else {
            // Not enough subarrays with <= mid distinct elements.
            // The median must be larger.
            low = mid + 1;
        }
    }
    
    return median;
}

/// https://leetcode.com/discuss/post/6966898/amazon-oa-question-by-23o5-o5bo/

void minFlipsAndSegments(string s) {
    int n = s.length();
    int min_flips = 0;
    
    // This vector will store the 'value' of fixed segments.
    // '0' represents a "00" block, '1' represents a "11" block.
    vector<char> fixed_blocks;

    // Step 1: Process string in blocks of size 2
    for (int i = 0; i < n; i += 2) {
        char c1 = s[i];
        char c2 = s[i+1];

        if (c1 != c2) {
            // This is a "mixed" pair (01 or 10).
            // We must flip one char to make it valid.
            min_flips++;
            // We do NOT add this to fixed_blocks because it acts as a wildcard
            // that can bridge the gap between other blocks.
        } else {
            // This is a "fixed" pair (00 or 11).
            // It constrains the segment structure.
            fixed_blocks.push_back(c1);
        }
    }

    // Step 2: Calculate minimum segments based on fixed blocks
    int min_segments = 0;

    if (fixed_blocks.empty()) {
        // If the entire string consisted of mixed pairs (e.g., "0101"),
        // we can flip them all to "00" (or "11"), resulting in just 1 segment.
        min_segments = 1;
    } else {
        // Start with 1 segment for the first fixed block
        min_segments = 1;
        
        // Count transitions: whenever the current fixed block differs from the previous one,
        // a new segment is forced to start.
        for (size_t i = 1; i < fixed_blocks.size(); ++i) {
            if (fixed_blocks[i] != fixed_blocks[i-1]) {
                min_segments++;
            }
        }
    }

    // Output the results
    cout << "Minimum Flips: " << min_flips << endl;
    cout << "Minimum Segments: " << min_segments << endl;
}


int getDistinctPairs(vector<int> stocksProfit, long target) {
    // Step 1: Sort the array to handle duplicates and use two pointers
    sort(stocksProfit.begin(), stocksProfit.end());

    int count = 0;
    int left = 0;
    int right = stocksProfit.size() - 1;

    // Step 2: Iterate with two pointers
    while (left < right) {
        // Use long long to prevent overflow during addition
        long long currentSum = (long long)stocksProfit[left] + stocksProfit[right];

        if (currentSum == target) {
            // Found a valid pair
            count++;
            
            // Move pointers inward
            left++;
            right--;

            // Step 3: Skip duplicates to ensure pairs are DISTINCT
            // While left is still valid and current value is same as previous, skip it
            while (left < right && stocksProfit[left] == stocksProfit[left - 1]) {
                left++;
            }
            // While right is still valid and current value is same as previous, skip it
            while (left < right && stocksProfit[right] == stocksProfit[right + 1]) {
                right--;
            }
        } 
        else if (currentSum < target) {
            // Sum is too small, need larger numbers -> move left pointer
            left++;
        } 
        else {
            // Sum is too big, need smaller numbers -> move right pointer
            right--;
        }
    }

    return count;
}

/// https://www.desiqna.in/18929/amazon-oa-august-2025-segment-tree-string-update-kumar-k

/// Fenwick Tree or Binary Indexed Tree (Prefix sum)
/// Space Complexity - O(2 * n - 1) 
/// Time Complexity - O(nlogn)
class FenwickTree 
{
public:
    // Helper to create an empty tree of size n
    vector<int> InitTree(int n) {
        return vector<int>(n + 1, 0);
    }

    void updateBinaryIndexedTree(vector<int>& IndexTree, int val, int idx) 
    {
        while(idx < IndexTree.size())
        {
            IndexTree[idx] += val;
            idx = getNext(idx);
        }
    }

    // Note: This function expects a 0-based index and internally converts to 1-based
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

// --- Solution Function ---

vector<int> getDistinctCharacterCounts(string data, vector<vector<int>> queries) {
    int n = data.length();
    FenwickTree ft;
    
    // Create 26 Fenwick Trees, one for each character 'a' - 'z'
    vector<vector<int>> bitTrees(26);
    for(int i = 0; i < 26; i++) {
        bitTrees[i] = ft.InitTree(n);
    }

    // 1. Build the initial trees based on the input string
    for (int i = 0; i < n; ++i) {
        int charIndex = data[i] - 'a';
        // updateBinaryIndexedTree expects 1-based index
        ft.updateBinaryIndexedTree(bitTrees[charIndex], 1, i + 1);
    }

    vector<int> results;

    // 2. Process queries
    for (const auto& q : queries) {
        int type = q[0];

        if (type == 1) {
            // [1, i, x] -> Update index i to x-th character
            int idx = q[1]; // 1-based index
            int x = q[2];
            
            int oldCharIndex = data[idx - 1] - 'a';
            int newCharIndex = x - 1; // 'x' is 1-based in the problem

            if (oldCharIndex != newCharIndex) {
                // Remove old character (-1)
                ft.updateBinaryIndexedTree(bitTrees[oldCharIndex], -1, idx);
                
                // Add new character (+1)
                ft.updateBinaryIndexedTree(bitTrees[newCharIndex], 1, idx);
                
                // Update the actual string
                data[idx - 1] = (char)('a' + newCharIndex);
            }

        } else {
            // [2, l, r] -> Count distinct chars in range [l, r]
            int l = q[1];
            int r = q[2];
            int distinctCount = 0;

            for (int c = 0; c < 26; ++c) {
                // Check if character 'c' exists in range [l, r]
                // getSum expects 0-based index. 
                // Sum(l...r) = getSum(r-1) - getSum(l-2)
                int countInRange = ft.getSum(bitTrees[c], r - 1) - ft.getSum(bitTrees[c], l - 2);
                
                if (countInRange > 0) {
                    distinctCount++;
                }
            }
            results.push_back(distinctCount);
        }
    }

    return results;
}

/// https://www.desiqna.in/18885/amazon-summerschool-65lpa-strings-previous-problem-coding
string getSmallestString(string s) {
    int n = s.length();
    
    // Step 1: Precompute the minimum character remaining from index i to the end.
    // min_suffix[i] will store the smallest char in s[i...n-1]
    vector<char> min_suffix(n + 1);
    
    // Initialize the last element to a value larger than 'z' so it doesn't interfere
    min_suffix[n] = '{'; 
    
    for (int i = n - 1; i >= 0; i--) {
        min_suffix[i] = min(s[i], min_suffix[i+1]);
    }
    
    stack<char> ben; // The robot Ben acts as a stack
    string kevin = ""; // The robot Kevin collects the result
    
    // Step 2: Simulate the process
    for (int i = 0; i < n; i++) {
        // Move 1: Ray gives char to Ben
        ben.push(s[i]);
        
        // Move 2 Check: Can Ben give char to Kevin?
        // We pop from Ben if the top of the stack is smaller than or equal to
        // the smallest character remaining in Ray (which is min_suffix[i+1]).
        while (!ben.empty() && ben.top() <= min_suffix[i+1]) {
            kevin += ben.top();
            ben.pop();
        }
    }
    
    // Step 3: Empty whatever is left in Ben's stack to Kevin
    while (!ben.empty()) {
        kevin += ben.top();
        ben.pop();
    }
    
    return kevin;
}

/// http://www.desiqna.in/18874/amazon-ml-summerschool-2024-last-chocolate-kumar-k
long long combinations(int n, int r) {
    if (r < 0 || r > n) {
        return 0;
    }
    
    // Optimization: C(n, r) == C(n, n-r)
    if (r > n / 2) {
        r = n - r;
    }

    long long res = 1;
    
    // Iterative calculation: res = res * (n-i+1) / i
    // Example C(4, 2) = (4/1) * (3/2) = 6
    for (int i = 1; i <= r; ++i) {
        res = res * (n - i + 1);
        res = res / i;
    }
    
    return res;
}

/*
 * Main Solver Function
 */
long long countWaysToLastChocolate(int n, int k) {
    // We need to make a total of n-1 moves.
    // Specifically, we need to remove 'k' items from the left.
    // The number of ways is C(n-1, k).
    
    return combinations(n - 1, k);
}

/// https://www.desiqna.in/18936/amazon-oa-product-variant-august-2025-kumar-k
/*
 * Function to calculate the minimum cost to convert all 1s to 0s.
 */
long long getMinimumCost(vector<int> product, int k) 
{
    // Step 1: Store the indices of all products of type B (value 1)
    vector<int> ones_indices;
    for (int i = 0; i < product.size(); ++i) 
    {
        if (product[i] == 1) 
        {
            ones_indices.push_back(i);
        }
    }

    long long total_cost = 0;
    int n_ones = ones_indices.size();
    
    // Step 2: Use a sliding window on the 'ones_indices' array
    // 'right' pointer tracks the furthest '1' that fits in the current window of size k
    int right = 0;

    for (int i = 0; i < n_ones; ++i) {
        // The current 1 we are removing is at ones_indices[i].
        // The operation window covers the range [ones_indices[i], ones_indices[i] + k - 1].
        // We need to count how many *future* 1s fall into this range.
        
        // Move 'right' pointer forward to include all valid ones
        while (right < n_ones && ones_indices[right] <= ones_indices[i] + k - 1) {
            right++;
        }
        
        // The number of 1s in the current window is (right - i).
        // Note: 'right' is strictly past the last valid element, so the count is correct.
        total_cost += (right - i);
    }

    return total_cost;
}



/// https://www.desiqna.in/18873/amazon-ml-summer-school-2024-sum-gcd-of-array-july-kumar-k
int findGCD(int a, int b) {
    while (b != 0) {
        int temp = b;
        b = a % b;
        a = temp;
    }
    return a;
}

// Main function to solve the problem
long long getSumOfArray(int n, vector<int> A) {
    if (n == 0) return 0;

    // Step 1: Update elements with GCD of (self, max_prefix)
    int current_max = A[0];
    for (int i = 0; i < n; ++i) {
        // Update the running maximum
        if (A[i] > current_max) {
            current_max = A[i];
        }
        
        // Update the current element
        A[i] = findGCD(A[i], current_max);
    }

    // Step 2: Sort the array to group largest with smallest
    sort(A.begin(), A.end());

    // Step 3: Find GCD of pairs and sum them up
    long long total_sum = 0;
    int left = 0;
    int right = n - 1;

    // We process pairs from outside in (smallest with largest)
    while (left < right) {
        int pair_gcd = findGCD(A[left], A[right]);
        total_sum += pair_gcd;
        
        left++;
        right--;
    }

    return total_sum;
}

/// https://www.desiqna.in/18872/amazon-ml-summer-school-2024-numeric-string-july-kumar-k
int minKeyPresses(string s) {
    int n = s.length();
    int presses = 0;
    
    for (int i = 0; i < n; ) {
        if (s[i] == '0') {
            // Check if we can use the "00" key
            // We need a next character and it must also be '0'
            if (i + 1 < n && s[i+1] == '0') {
                presses++; // Press "00"
                i += 2;    // Skip both zeros
            } else {
                presses++; // Press "0"
                i++;       // Skip one zero
            }
        } else {
            // For any non-zero digit (1-9), simply press that key
            presses++;
            i++;
        }
    }
    
    return presses;
}

/// https://leetcode.com/discuss/post/6923364/amazon-sde-1-oa-5-july-2025-by-anonymous-wm8o (1)
vector<int> getStaleSkillCount(int numSkills, int timeWindow, vector<vector<int>> requestLogs, vector<int> queryTimes) {
    // 1. Sort the request logs by timestamp
    // Each log is [skill_ID, timeStamp]
    // We assume logs might not be sorted.
    sort(requestLogs.begin(), requestLogs.end(), [](const vector<int>& a, const vector<int>& b) {
        return a[1] < b[1];
    });

    // 2. Pair queries with their original indices so we can restore order later
    int q = queryTimes.size();
    vector<pair<int, int>> sortedQueries(q);
    for (int i = 0; i < q; ++i) {
        sortedQueries[i] = {queryTimes[i], i};
    }
    // Sort queries by time
    sort(sortedQueries.begin(), sortedQueries.end());

    vector<int> results(q);
    
    // 3. Sliding Window variables
    // freqMap stores: Skill_ID -> Count of requests in current window
    map<int, int> freqMap; 
    int activeSkills = 0;
    
    int leftLog = 0;  // Pointer for requests leaving the window
    int rightLog = 0; // Pointer for requests entering the window
    int nLogs = requestLogs.size();

    // 4. Process each query
    for (int i = 0; i < q; ++i) {
        int currentTime = sortedQueries[i].first;
        int originalIndex = sortedQueries[i].second;
        
        // Define the current valid window: [windowStart, currentTime]
        int windowStart = currentTime - timeWindow;

        // A. Add new requests that fall into the window (<= currentTime)
        while (rightLog < nLogs && requestLogs[rightLog][1] <= currentTime) {
            int skill = requestLogs[rightLog][0];
            
            // If this skill was not active, increment active count
            if (freqMap[skill] == 0) {
                activeSkills++;
            }
            freqMap[skill]++;
            rightLog++;
        }

        // B. Remove old requests that fall out of the window (< windowStart)
        while (leftLog < rightLog && requestLogs[leftLog][1] < windowStart) {
            int skill = requestLogs[leftLog][0];
            
            freqMap[skill]--;
            // If count becomes 0, this skill is no longer active
            if (freqMap[skill] == 0) {
                activeSkills--;
            }
            leftLog++;
        }

        // C. Calculate stale skills
        // Stale = Total - Active
        results[originalIndex] = numSkills - activeSkills;
    }

    return results;
}

/// https://leetcode.com/discuss/post/6923364/amazon-sde-1-oa-5-july-2025-by-anonymous-wm8o (2)
long long getMinRequests(int n, vector<int> request, vector<int> health, int k) {
    // We need to pair request[i] with health[i] to sort them together.
    // Let's create a vector of pairs: {request_value, health_value}
    vector<pair<int, int>> servers(n);
    long long current_sum_requests = 0;

    for (int i = 0; i < n; ++i) {
        servers[i] = {request[i], health[i]};
        current_sum_requests += request[i];
    }

    // Sort descending based on request capacity.
    // If request capacities are equal, the order doesn't strictly matter for optimality,
    // but usually sorting by health ascending might be a secondary tie-breaker (not strictly needed here).
    sort(servers.begin(), servers.end(), [](const pair<int, int>& a, const pair<int, int>& b) {
        return a.first > b.first;
    });

    long long total_requests_sent = 0;

    // Iterate through sorted servers and take them down one by one
    for (int i = 0; i < n; ++i) {
        int req = servers[i].first;
        int hp = servers[i].second;

        // Calculate steps needed to bring this server down
        // Formula for ceil(a/b) using integers is (a + b - 1) / b
        long long steps = (hp + k - 1) / k;

        // During these 'steps', ALL currently active servers receive requests.
        // So we add (steps * current_total_load) to the answer.
        total_requests_sent += (steps * current_sum_requests);

        // After these steps, this specific server dies.
        // Remove its contribution from the daily load.
        current_sum_requests -= req;
    }

    // The problem states: "After all the servers are down... send one more request"
    return total_requests_sent + 1;
}

/// https://leetcode.com/discuss/post/6984731/amazon-oa-by-anonymous_user-hjtx/ (1)
long long getMaximumRewardPoints(int n, vector<int> pointValues) {
    // Step 1: Sort the point values in descending order.
    // We want to pick the largest values as early as possible to minimize decay.
    sort(pointValues.rbegin(), pointValues.rend());

    long long maxPoints = 0;

    // Step 2: Iterate through the sorted items.
    for (int i = 0; i < n; ++i) {
        // The i-th item picked (0-indexed) has 'i' subtracted from its value.
        // Effectively: current_value = initial_value - number_of_previous_picks
        int currentValue = pointValues[i] - i;

        // If the value is positive, add it to our total.
        if (currentValue > 0) {
            maxPoints += currentValue;
        } else {
            // If the value becomes 0 or negative, we stop.
            // Since the array is sorted descending, all subsequent items 
            // will also result in <= 0 points (smaller value, larger penalty).
            break;
        }
    }

    return maxPoints;
}

/// https://leetcode.com/discuss/post/6984731/amazon-oa-by-anonymous_user-hjtx/ (2)
long countPromotionalPeriods(vector<int> orders) {
    int n = orders.size();
    if (n < 3) return 0; // A period needs at least 3 days (start, middle, end)

    // Vectors to store the index of the Previous Greater Element and Next Greater Element
    vector<int> left_bound(n, -1);
    vector<int> right_bound(n, -1);
    
    // Monotonic Stack for finding Previous Greater Element
    stack<int> s;
    for (int i = 0; i < n; ++i) {
        // Pop elements that are smaller than the current one
        while (!s.empty() && orders[s.top()] < orders[i]) {
            s.pop();
        }
        // If stack is not empty, the top is the nearest greater element to the left
        if (!s.empty()) {
            left_bound[i] = s.top();
        }
        s.push(i);
    }

    // Clear stack to reuse for finding Next Greater Element
    while (!s.empty()) s.pop();

    // Monotonic Stack for finding Next Greater Element (iterate backwards)
    for (int i = n - 1; i >= 0; --i) {
        // Pop elements that are smaller than the current one
        while (!s.empty() && orders[s.top()] < orders[i]) {
            s.pop();
        }
        // If stack is not empty, the top is the nearest greater element to the right
        if (!s.empty()) {
            right_bound[i] = s.top();
        }
        s.push(i);
    }

    long count = 0;
    // For each element, check if it can serve as the "inner maximum"
    for (int i = 0; i < n; ++i) {
        // If an element has both a Left Greater and a Right Greater neighbor,
        // it creates exactly one valid offer period bounded by those two neighbors.
        if (left_bound[i] != -1 && right_bound[i] != -1) {
            count++;
        }
    }

    return count;
}