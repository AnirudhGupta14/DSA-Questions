#include<bits/stdc++.h>
using namespace std;

/// Find The Missing And Repeating Number
/// Returns {repeating, missing}

/// Time Complexity - O(n)
/// Space Complexity - O(1)
vector<int> Find_Missing_Repeating(vector<int>& arr, int n) {
    int totalxor = 0;
    int numxor = 0;

    for (int i = 1; i <= n; i++) {
        totalxor = totalxor ^ i;
    }

    for (int i = 0; i < n; i++) {
        numxor = numxor ^ arr[i];
    }

    int getxor = numxor ^ totalxor;

    int Right_Set_Bit = getxor & (-getxor);

    int x = 0;
    int y = 0;

    for (int i = 0; i < n; i++) {
        if ((Right_Set_Bit & arr[i]) != 0) {
            x = x ^ arr[i];
        } else {
            y = y ^ arr[i];
        }
    }

    for (int i = 1; i <= n; i++) {
        if ((Right_Set_Bit & i) != 0) {
            x = x ^ i;
        } else {
            y = y ^ i;
        }
    }

    // x and y are the missing and repeating numbers (in some order), the one present in arr is repeating
    int xCount = 0;
    for (int i = 0; i < n; i++) {
        if (arr[i] == x) {
            xCount++;
        }
    }

    vector<int> output;
    if (xCount == 0) {
        output = {y, x};   // {repeating, missing}
    } else {
        output = {x, y};
    }
    return output;
}

/// Two Unique Numbers, All Others Occur Twice

/// Time Complexity - O(n)
/// Space Complexity - O(1)
vector<int> singleNumberTwoUnique(vector<int>& arr) {
    int n = arr.size();
    int value = 0;
    for (int i = 0; i < n; i++) {
        value = value ^ arr[i];
    }
    int rmsb = value & (-value);
    int x = 0;
    int y = 0;
    for (int i = 0; i < n; i++) {
        if ((arr[i] & rmsb) == 0) {
            x = x ^ arr[i];
        } else {
            y = y ^ arr[i];
        }
    }
    vector<int> v;
    v.push_back(x);
    v.push_back(y);
    sort(v.begin(), v.end());
    return v;
}

/// Bitwise ORs Of Subarrays

/// Time Complexity - O(n * 32)
/// Space Complexity - O(n * 32)
int subarrayBitwiseORs(vector<int>& arr) {
    unordered_set<int> result_ors;
    unordered_set<int> current_ors;

    for (int x : arr) {
        unordered_set<int> next_ors;

        next_ors.insert(x);

        for (int y : current_ors) {
            next_ors.insert(x | y);
        }

        result_ors.insert(next_ors.begin(), next_ors.end());

        current_ors = next_ors;
    }

    return result_ors.size();
}

/// Smallest Subarrays With Maximum Bitwise OR

/// Time Complexity - O(n * 30)
/// Space Complexity - O(n) for the output
vector<int> smallestSubarrays(vector<int>& nums) {
    int n = nums.size();
    vector<int> lastSeen(30, 0);
    vector<int> res(n, 1);

    for (int i = n - 1; i >= 0; --i) {
        for (int bit = 0; bit < 30; ++bit) {
            if ((nums[i] & (1 << bit)) > 0) {
                lastSeen[bit] = i;
            }
            res[i] = max(res[i], lastSeen[bit] - i + 1);
        }
    }

    return res;
}

/// Find XOR Of First N Natural Numbers

/// Time Complexity - O(1)
/// Space Complexity - O(1)
int computeXOR(int n) {
    if (n % 4 == 0) {
        return n;
    } else if (n % 4 == 1) {
        return 1;
    } else if (n % 4 == 2) {
        return n + 1;
    } else if (n % 4 == 3) {
        return 0;
    }
    return 0;
}

/// Longest Subarray With Maximum Bitwise AND

/// Time Complexity - O(n)
/// Space Complexity - O(1)
int longestSubarray(vector<int>& arr) {
    int max_ele = *max_element(arr.begin(), arr.end());
    int count = 0;
    int len = 0;
    for (auto ele : arr) {
        if (ele == max_ele) {
            count++;
        } else {
            count = 0;
        }
        len = max(len, count);
    }
    return len;
}

/// Longest Nice Subarray

/// Time Complexity - O(n)
/// Space Complexity - O(1)
int longestNiceSubarray(vector<int>& nums) {
    int left = 0;
    int used_bits = 0;
    int max_length = 0;

    for (int right = 0; right < nums.size(); ++right) {
        // While there is a bit collision
        while ((used_bits & nums[right]) != 0) {
            // Remove the leftmost number using XOR
            used_bits ^= nums[left];
            left++;
        }

        // Add the new number using OR
        used_bits |= nums[right];

        // Update max length
        max_length = max(max_length, right - left + 1);
    }

    return max_length;
}

/// Number Of Sub-Arrays With XOR To Value K

/// Time Complexity - O(n)
/// Space Complexity - O(n)
int Number_Subset_XOR_To_K(const vector<int>& arr, int n, int k) {
    unordered_map<int, int> mp;
    mp[0] = 1;
    int count = 0;
    int prexor = 0;
    for (int i = 0; i < n; i++) {
        prexor = prexor ^ arr[i];
        auto it = mp.find(prexor ^ k);
        if (it != mp.end()) {
            count += it->second;
        }
        mp[prexor]++;
    }
    return count;
}

/// Number Of Subsets With XOR To Value K

/// Time Complexity - O(n * M) where M = 2^(bits of max element)
/// Space Complexity - O(M)
int subsetXOR(const vector<int>& arr, int k) {
    if (k < 0) {
        return 0;
    }

    int n = arr.size();
    int maxVal = 0;
    for (int i = 0; i < n; i++) {
        if (arr[i] > maxVal) {
            maxVal = arr[i];
        }
    }

    // Smallest power of 2 strictly greater than maxVal
    int limit = 1;
    while (limit <= maxVal) {
        limit <<= 1;
    }

    // If k has a higher bit than every element in arr, it is unreachable
    if (k >= limit) {
        return 0;
    }

    vector<vector<int>> dp(n + 1, vector<int>(limit, 0));
    dp[0][0] = 1; // empty subset has XOR 0

    for (int i = 1; i <= n; i++) {
        int x = arr[i - 1];
        for (int j = 0; j < limit; j++) {
            int skip = dp[i - 1][j];
            int take = dp[i - 1][j ^ x];
            dp[i][j] = skip + take;
        }
    }

    return dp[n][k]; // subtract 1 if k == 0 and empty subset is excluded
}    

int countSubsetsWithXor(const vector<int>& arr, int k) {
    if (k < 0) {
        return 0;
    }

    int n = arr.size();
    int maxVal = 0;
    for (int i = 0; i < n; i++) {
        if (arr[i] > maxVal) {
            maxVal = arr[i];
        }
    }

    // Smallest power of 2 strictly greater than maxVal
    int limit = 1;
    while (limit <= maxVal) {
        limit <<= 1;
    }

    if (k >= limit) {
        return 0;
    }

    vector<int> dp(limit, 0);
    vector<int> next(limit, 0);
    dp[0] = 1; // empty subset has XOR 0

    for (int i = 0; i < n; i++) {
        int x = arr[i];
        for (int j = 0; j < limit; j++) {
            int skip = dp[j];
            int take = dp[j ^ x];
            next[j] = skip + take;
        }
        dp.swap(next); // reuse the same two buffers; no reallocation
    }

    return dp[k]; // subtract 1 if k == 0 and empty subset is excluded
}

/// Find Element Occurring Once When All Others Are Present Thrice

/// Time Complexity - O(32 * n)
/// Space Complexity - O(1)
int singleNumberThrice(vector<int>& nums) {
    unsigned result = 0;

    for (int i = 0; i < 32; i++) {
        unsigned temp = (1u << i);

        int countOne = 0;

        for (int& num : nums) {
            if (((unsigned)num & temp) != 0) {
                countOne++;
            }
        }

        if (countOne % 3 == 1) {
            result = (result | temp);
        }
    }

    return (int)result;
}

/// Reordered Power Of 2

/// Time Complexity - O(d * logd) where d = number of digits of n
/// Space Complexity - O(d)
bool reorderedPowerOf2(int n) {
    string given = to_string(n);
    sort(given.begin(), given.end());

    for (int i = 0; i < 30; i++) {
        string temp = to_string(1 << i);
        sort(temp.begin(), temp.end());
        if (given == temp) {
            return true;
        }
    }
    return false;
}

/// Minimum XOR Of 2 Numbers In Array

/// Time Complexity - O(n * logn)
/// Space Complexity - O(1)
int minxorpair(int n, int arr[]) {
    sort(arr, arr + n);
    int res = INT_MAX;
    for (int i = 1; i < n; i++) {
        res = min(res, arr[i - 1] ^ arr[i]);
    }
    return res;
}

/// Maximum XOR Of 2 Numbers In Array (Trie, Non-Negative Values)

/// Time Complexity - O(n * 31)
/// Space Complexity - O(n * 31) trie nodes
class TrieNode {
public:
    TrieNode* left;
    TrieNode* right;

    TrieNode() {
        this->left = NULL;
        this->right = NULL;
    }
};

void Insert_In_Trie(TrieNode* root, int num) {
    TrieNode* curr = root;
    for (int i = 30; i >= 0; i--) {
        int bit = ((num >> i) & 1);
        if (bit == 0) {
            if (curr->left != NULL) {
                curr = curr->left;
            } else {
                TrieNode* temp = new TrieNode();
                curr->left = temp;
                curr = temp;
            }
        } else if (bit == 1) {
            if (curr->right != NULL) {
                curr = curr->right;
            } else {
                TrieNode* temp = new TrieNode();
                curr->right = temp;
                curr = temp;
            }
        }
    }
}

int Find_Max_XOR_Pair(TrieNode* root, int num) {
    TrieNode* curr = root;
    int tempans = 0;
    for (int i = 30; i >= 0; i--) {
        int bit = ((num >> i) & 1);
        if (bit == 1) {
            if (curr->left != NULL) {
                curr = curr->left;
                tempans = tempans + (1 << i);
            } else {
                curr = curr->right;
            }
        } else if (bit == 0) {
            if (curr->right != NULL) {
                curr = curr->right;
                tempans = tempans + (1 << i);
            } else {
                curr = curr->left;
            }
        }
    }
    return tempans;
}

void Delete_Trie(TrieNode* root) {
    if (root == NULL) return;
    Delete_Trie(root->left);
    Delete_Trie(root->right);
    delete root;
}

int Get_Pair(TrieNode* root, int n, int arr[]) {
    int res = INT_MIN;
    for (int i = 0; i < n; i++) {
        int ans = Find_Max_XOR_Pair(root, arr[i]);
        res = max(res, ans);
    }
    return res;
}

int max_xor(int arr[], int n) {
    TrieNode* root = new TrieNode();
    for (int i = 0; i < n; i++) {
        Insert_In_Trie(root, arr[i]);
    }
    int res = Get_Pair(root, n, arr);
    Delete_Trie(root);
    return res;
}

/// Maximum XOR Subarray (Trie)

/// Time Complexity - O(n * 31)
/// Space Complexity - O(n * 31)
int Max_XOR_Subarray(int* arr, int n) {
    TrieNode* root = new TrieNode();
    Insert_In_Trie(root, 0);   // empty prefix
    int best = 0;
    int prexor = 0;
    for (int i = 0; i < n; i++) {
        prexor = prexor ^ arr[i];
        best = max(best, Find_Max_XOR_Pair(root, prexor));
        Insert_In_Trie(root, prexor);
    }
    Delete_Trie(root);
    return best;
}

/// Maximum XOR Subset 

/// Time Complexity - O(n * 30)
/// Space Complexity - O(30)
int maxSubsetXOR(const vector<int>& arr) {
    int n = arr.size();
    const int BITS = 31; // bits 0..30 cover non-negative signed 32-bit ints
    int basis[BITS] = {0};

    // Phase 1: Fill the basis table
    for (int i = 0; i < n; i++) {
        int cur = arr[i];
        for (int b = BITS - 1; b >= 0; b--) {
            if (((cur >> b) & 1) == 0) {
                continue;
            }
            if (basis[b] == 0) {
                basis[b] = cur;
                break;
            }
            cur ^= basis[b];
        }
    }

    // Phase 2: Greedily pick basis elements that increase ans
    int ans = 0;
    for (int b = BITS - 1; b >= 0; b--) {
        if (basis[b] != 0 && (ans ^ basis[b]) > ans) {
            ans ^= basis[b];
        }
    }

    return ans;
}

/// Sum of All Subset XOR Totals

/// Time Complexity - O(n)
/// Space Complexity - O(1)
int subsetXORSum(const vector<int>& nums) {
    int n = nums.size();
    if (n == 0) {
        return 0;
    }

    int orAll = 0;
    for (int i = 0; i < n; i++) {
        orAll |= nums[i];
    }

    // Each bit present in orAll is set in 2^(n - 1) subsets
    return orAll << (n - 1);
}

/// Maximum AND Of 2 Numbers In Array

/// Time Complexity - O(31 * n)
/// Space Complexity - O(1)
int maxAND(int arr[], int n) {
    int res = 0;

    for (int bit = 30; bit >= 0; bit--) {
        int count = 0;
        int temp = res | (1 << bit);

        for (int i = 0; i < n; i++) {
            if ((arr[i] & temp) == temp) {
                count++;
            }
        }

        if (count >= 2) {
            res = temp;
        }
    }

    return res;
}

/// Sum Of XOR Of All Pairs

/// Time Complexity - O(31 * n)
/// Space Complexity - O(1)
long long int sumXOR(int arr[], int n) {
    long long int res = 0;
    for (int j = 0; j < 31; j++) {
        long long ones = 0;
        for (int i = 0; i < n; i++) {
            if ((arr[i] >> j) & 1) {
                ones++;
            }
        }
        long long zeros = n - ones;
        res = res + (ones * zeros * (1 << j));
    }
    return res;
}

/// Shortest Subarray With OR At Least K

/// Time Complexity - O(n * 32)
/// Space Complexity - O(32)
static const int BITS = 31; // bits 0..30 cover non-negative signed 32-bit ints

void addNum(int bitCount[], int& curOr, int x) {
    for (int b = 0; b < BITS; b++) {
        if (((x >> b) & 1) != 0) {
            if (bitCount[b] == 0) {
                curOr |= (1 << b);
            }
            bitCount[b]++;
        }
    }
}

void removeNum(int bitCount[], int& curOr, int x) {
    for (int b = 0; b < BITS; b++) {
        if (((x >> b) & 1) != 0) {
            bitCount[b]--;
            if (bitCount[b] == 0) {
                curOr ^= (1 << b);
            }
        }
    }
}

int minimumSubarrayLength(const vector<int>& nums, int k) {
    int n = nums.size();
    if (n == 0) {
        return -1;
    }
    if (k == 0) {
        return 1; // any single non-negative element has OR >= 0
    }

    int bitCount[BITS] = {0};
    int curOr = 0;
    int l = 0;
    int minLen = n + 1;

    for (int r = 0; r < n; r++) {
        addNum(bitCount, curOr, nums[r]);

        while (l <= r && curOr >= k) {
            int len = r - l + 1;
            if (len < minLen) {
                minLen = len;
            }
            removeNum(bitCount, curOr, nums[l]);
            l++;
        }
    }

    return (minLen == n + 1) ? -1 : minLen;
}

/// Number Of Wonderful Substrings

/// Time Complexity - O(n * 10)
/// Space Complexity - O(2^10)
long long wonderfulSubstrings(string str) {
    long long ans = 0;
    unordered_map<int, int> mp;
    mp[0] = 1;
    int mask = 0;
    for (auto it : str) {
        int val = it - 'a';
        mask ^= (1 << val);
        ans += mp[mask];
        for (int i = 0; i < 10; i++) {
            int temp_mask = mask ^ (1 << i);
            ans += mp[temp_mask];
        }
        mp[mask]++;
    }
    return ans;
}

/// Find The Longest Substring Containing Vowels In Even Counts

/// Time Complexity - O(n)
/// Space Complexity - O(1)
int findTheLongestSubstring(string str) {
    string vowels = "aeiou";
    int mask = 0;
    vector<int> firstSeen(32, -2);   // firstSeen[mask] = first index where this parity mask appeared
    firstSeen[0] = -1;
    int len = 0;

    for (int i = 0; i < str.size(); i++) {
        size_t pos = vowels.find(str[i]);
        if (pos != string::npos) {
            mask ^= (1 << pos);
        }
        if (firstSeen[mask] == -2) {
            firstSeen[mask] = i;
        } else {
            len = max(len, i - firstSeen[mask]);
        }
    }
    return len;
}

/// Check If A String Contains All Binary Codes Of Size K

/// Time Complexity - O(n + 2^k)
/// Space Complexity - O(min(n, 2^k))
bool hasAllCodes(const string& str, int k) {
    if (str.size() < k) {
        return false;
    }
    unordered_set<long long> st;
    long long sum = 0;

    for (int i = 0; i < k; i++) {
        if (str[i] == '1') {
            sum = sum * 2 + 1;
        } else {
            sum = sum * 2;
        }
    }
    st.insert(sum);

    int j = 0;
    for (int i = k; i < str.size(); i++) {
        if (str[j] == '1') {
            sum = sum - (1 << (k - 1));
        }
        if (str[i] == '1') {
            sum = sum * 2 + 1;
        } else {
            sum = sum * 2;
        }
        j++;
        st.insert(sum);
    }
    for (int i = 0; i < (1 << k); i++) {
        if (st.find(i) == st.end()) {
            return false;
        }
    }
    return true;
}

/// Sum Of Two Numbers Without Using Arithmetic Operators

/// Time Complexity - O(32)
/// Space Complexity - O(1)
int Sum_Of_Two_Numbers(int a, int b) {
    unsigned x = a;
    unsigned y = b;
    while (y != 0) {
        unsigned carry = (x & y) << 1;
        x = x ^ y;
        y = carry;
    }
    return (int)x;
}

/// Division Without Using Multiplication Or Division

/// Time Complexity - O((logn)^2)
/// Space Complexity - O(1)
int divide(int dividend, int divisor) {
    if (dividend == INT_MIN && divisor == -1) return INT_MAX;    // the only overflow case
    bool negative = (dividend < 0) != (divisor < 0);             // the answer is negative if exactly one is negative
    long long a = llabs((long long)dividend);                    // work with positive long long numbers
    long long b = llabs((long long)divisor);
    long long quotient = 0;
    while (a >= b) {
        long long temp = b;
        long long multiple = 1;                                  // temp = b * multiple
        while (a >= (temp << 1)) {                               // double temp while it still fits into a
            temp <<= 1;
            multiple <<= 1;
        }
        a -= temp;                                               // take away the biggest chunk b * 2^k
        quotient += multiple;
    }
    return negative ? -quotient : quotient;
}

/// Square Of A Number Without Using *, / And pow()

/// Time Complexity - O(logn)
/// Space Complexity - O(1)
int square(int n) {
    if (n == 0) {
        return 0;
    }

    int x = (n < 0) ? -n : n; // (-n)^2 == n^2
    int temp = x;
    int res = 0;
    int shift = 0;

    while (temp > 0) {
        if ((temp & 1) != 0) {
            res += (x << shift);
        }
        temp >>= 1;
        shift++;
    }

    return res;
}

/// Bitwise AND Of Numbers Range

/// Time Complexity - O(32)
/// Space Complexity - O(1)
int rangeBitwiseAnd(int m, int n) {
    int count = 0;
    while (m != n) {
        m = (m >> 1);
        n = (n >> 1);
        count++;
    }
    int res = (m << count);
    return res;
}

/// Construct Minimum Bitwise Array II

/// Time Complexity - O(n * 31)
/// Space Complexity - O(n) for the output
vector<int> minBitwiseArray(vector<int>& arr) {
    vector<int> res(arr.size(), -1);

    for (int i = 0; i < arr.size(); i++) {
        bool found = false;
        int min_ans = INT_MAX;
        for (int bit = 0; bit <= 30; bit++) {
            if (((arr[i] >> bit) & 1) == 1) {
                int ans = (arr[i] ^ (1 << bit));
                if ((ans | (ans + 1)) == arr[i]) {
                    min_ans = min(min_ans, ans);
                    found = true;
                }
            }
        }
        if (found == true) {
            res[i] = min_ans;
        }
    }
    return res;
}

/// Flip Columns For Maximum Number Of Equal Rows

/// Time Complexity - O(n * m) where n = rows, m = columns
/// Space Complexity - O(n * m)
int maxEqualRowsAfterFlips(vector<vector<int>>& matrix) {
    int m = matrix.size();
    int n = matrix[0].size();
    unordered_map<string, int> mp; //O(m*n)

    for(auto &row : matrix) { //O(m)
        string rowKaNature = "";

        int firstVal = row[0];
        for(int col = 0; col < n; col++) { //O(n)
            rowKaNature += (row[col] == firstVal) ? "S" : "B";
        }

        mp[rowKaNature]++;
    }

    int maxRows = 0;
    for(auto &it : mp) {
        maxRows = max(maxRows, it.second);
    }

    return maxRows;
}

/// Largest Combination With Bitwise AND Greater Than Zero

/// Time Complexity - O(31 * n)
/// Space Complexity - O(1)
int largestCombination(vector<int>& arr) {
    int ans = 0;
    for (int i = 0; i < 31; i++) {
        int count = 0;
        for (auto ele : arr) {
            if ((ele & (1 << i)) != 0) {
                count++;
            }
        }
        ans = max(ans, count);
    }
    return ans;
}
