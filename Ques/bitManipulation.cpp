#include<bits/stdc++.h>
using namespace std;

/// Find the Missing and Repeating Number

/// Space Complexity - O(1)
/// Time Complexity - O(n) 
vector<int> Find_Missing_Repeating(vector<int>& arr, int n)
{
    int totalxor = 0;
    int numxor = 0;

    for(int i=1; i<=n; i++)
    {
        totalxor = totalxor ^ i;
    }

    for(int i=0; i<n; i++)
    {
        numxor = numxor ^ arr[i];
    }

    int getxor = numxor ^ totalxor;

    int Right_Set_Bit = getxor & (-getxor);

    int x = 0;
    int y = 0;

    for(int i=0; i<n; i++)
    {
        if(Right_Set_Bit & arr[i] != 0)
        {
            x = x ^ arr[i];
        }
        else
        {
            y = y ^ arr[i];
        }
    }

    for(int i=1; i<=n; i++)
    {
        if(Right_Set_Bit & i != 0)
        {
            x = x ^ i;
        }
        else
        {
            y = y ^ i;
        }
    }
    vector<int> output;
    output.push_back(x);
    output.push_back(y);
    return output;
}

/// Two Unique Rest All Other Elements Occurred Twice

/// Space Complexity - O(1) 
/// Time Complexity - O(n)
vector<int> singleNumber(vector<int> arr)
{
    int n = arr.size();
    int value = 0;
    for(int i=0; i<n; i++)
    {
        value = value ^ arr[i];
    }
    int rmsb = (value & -value);
    int x = 0;
    int y = 0;
    for(int i=0; i<n; i++)
    {
        if((arr[i] & rmsb) == 0)
        {
            x = x ^ arr[i];
        }
        else
        {
            y = y ^ arr[i];
        }
    }
    vector<int> v;
    v.push_back(x);
    v.push_back(y);
    sort(v.begin(), v.end());
    return v;
}

/// Bitwise ORs of Subarrays

/// Space Complexity - O(n * countOfSubarrays) 
/// Time Complexity - O(n * countOfSubarrays)
int subarrayBitwiseORs(vector<int>& arr) 
{
    unordered_set<int> result_ors;
    unordered_set<int> current_ors;

    for (int x : arr) 
    {
        unordered_set<int> next_ors;
            
        next_ors.insert(x);

        for (int y : current_ors) 
        {
            next_ors.insert(x | y);
        }

        result_ors.insert(next_ors.begin(), next_ors.end());
            
        current_ors = next_ors;
    }

    return result_ors.size();
}

/// Smallest Subarrays With Maximum Bitwise OR

/// Space Complexity - O(n) 
/// Time Complexity - O(n * 30)
vector<int> smallestSubarrays(vector<int>& nums)
{
    int n = nums.size();
    vector<int> lastSeen(30, 0);
    vector<int> res(n, 1);
    
    for (int i = n - 1; i >= 0; --i) 
    {
        for (int bit = 0; bit < 30; ++bit) 
        {
            if ((nums[i] & (1 << bit)) > 0)
            {
                lastSeen[bit] = i;
            }
            res[i] = max(res[i], lastSeen[bit] - i + 1);
        }
    }
    
    return res;
}

/// Find XOR of First N natural Numbers

/// Space Complexity - O(1) 
/// Time Complexity - O(1)
int computeXOR(int n)
{
    if(n % 4 == 0)
    {
        return n;
    }
  	else if(n % 4 == 1)
    {
        return 1;
    }
  	else if(n % 4 == 2)
    {
        return n + 1;
    }
    else if(n % 4 == 3)
    {
        return 0;
    }
    return 0;
}

/// Longest Subarray With Maximum Bitwise AND

/// Space Complexity - O(1)
/// Time Complexity - O(n) 
int longestSubarray(vector<int>& arr) 
{
    int max_ele = *max_element(arr.begin(), arr.end());
    int count = 0;
    int len = 0;
    for(auto ele : arr)
    {
        if(ele == max_ele)
        {
            count++;
        }
        else
        {
            count = 0;
        }
        len = max(len, count);
    }
    return len;
}

/// Longest Nice Subarray

/// Space Complexity - O(1) 
/// Time Complexity - O(n)
int longestNiceSubarray(vector<int>& arr) 
{
    int l = 0;
    int r = 0;
    int mxRes = 1;
    long long sum = 0;
    long long bitnum = 0;
       
    while(r < arr.size()) 
    {
        if((bitnum | arr[r]) == sum + arr[r])
        {
            bitnum |= arr[r];
            sum += arr[r];
            r++;
        } 
        else 
        {
            bitnum &= ~arr[l];
            sum -= arr[l];
            l++;
        }
        mxRes = max(mxRes, r - l);
    }
    return mxRes;
}

/// Number Of Sub-array with XOR To Value K

/// Space Complexity - O(n) 
/// Time Complexity - O(n)
int Number_Subset_XOR_To_K(vector<int> arr, int n, int k)
{
    unordered_map<int,int> mp;
    mp[0] = 1;
    int count = 0;
    int prexor = 0;
    for(int i=0; i<n; i++)
    {
        prexor = prexor ^ arr[i];
        mp[prexor]++;
        if(prexor == k)
        {
            count++;
        }
        int tempxor = k ^ prexor;
        if(mp.find(tempxor) != mp.end())
        {
            count = count + mp[tempxor];
        }
    }
    return count;
}

/// Number Of Subsets with XOR To Value K

/// Space Complexity - O(n * max(xor_ele)) 
/// Time Complexity - O(n * max(xor_ele))
int Max_XOR_Value(int num)
{
    vector<int> temp;
    int carry = 0;
    while(num > 0)
    {
        carry = num % 2;
        num = num / 2;
        temp.push_back(carry);
    }
    int value = 0;
    int size = temp.size();
    for(int i=0; i<size; i++)
    {
        value = value + pow(2, i);
    }
    return value;
}

int subsetXOR(vector<int> arr, int n, int k)
{
    if(n == 1)
    {
        if(k == n)
        {
            return 1;
        }
        else
        {
            return 0;
        }
    }
    int maxnum = *max_element(arr.begin(), arr.end());
    int m = Max_XOR_Value(maxnum);
    int dp[n + 1][m + 1];
    memset(dp, 0, sizeof(dp));
    dp[0][0] = 1;
    for(int i=1; i<=n; i++)
    {
        for(int j=0; j<=m; j++)
        {
            dp[i][j] = dp[i - 1][j] + dp[i - 1][j ^ arr[i - 1]];
        }
    }
    return dp[n][k];
}

/// Find element occurring once when all other are present thrice

/// Space Complexity - O(1) 
/// Time Complexity - O(n)
int singleNumber(vector<int>& nums)
{
        
    int result = 0;
    
    for(int i=0; i<32; i++) 
    {
        int temp = (1 << i);
        
        int countOne  = 0;
        int countZero = 0;
        
        for(int &num : nums) 
        {
            
            if((num&temp) == 0) 
            {
                countZero++;
            } 
            else 
            {
                countOne++;
            }
            
        }
        
        if(countOne % 3 == 1) 
        {
            result = (result | temp);
        }
        
    }
    
    return result;
}

/// Reordered Power of 2

/// Space Complexity - O(1) 
/// Time Complexity - O(nlogn)
bool reorderedPowerOf2(int n)
{
    string given = to_string(n);
    sort(given.begin(), given.end());

    for(int i=0; i<30; i++)
    {
        string temp = to_string(1 << i);
        sort(temp.begin(), temp.end());
        if(given == temp)
        {
            return true;
        }
    }
    return false;
}

/// Minimum XOR Of 2 Number In Array

/// Space Complexity - O(1) 
/// Time Complexity - O(nlogn)
int minxorpair(int n, int arr[])
{
    sort(arr, arr + n);
    int res = INT_MAX;
    for(int i=1; i<n; i++)
    {
        res = min(res, arr[i - 1] ^ arr[i]);
    }
    return res;
}

/// Maximum XOR Of 2 Number In Array

/// Space Complexity - O(32 * 2) 
/// Time Complexity - O(n * 32)
class TrieNode
{
    public:
    TrieNode* left;
    TrieNode* right;

    TrieNode()
    {
        this->left = NULL;
        this->right = NULL;
    }
};

void Insert_In_Trie(TrieNode* root, int num)
{
    TrieNode* curr = root;
    for(int i=31; i>=0; i--)
    {
        int bit = ((num>>i) & 1);
        if(bit == 0)
        {
            if(curr->left != NULL)
            {
                curr = curr->left;
            }
            else
            {
                TrieNode* temp = new TrieNode();
                curr->left = temp;
                curr = temp;
            }
        }
        else if(bit == 1)
        {
            if(curr->right != NULL)
            {
                curr = curr->right;
            }
            else
            {
                TrieNode* temp = new TrieNode();
                curr->right = temp;
                curr = temp;
            }
        }
    }
}

int Find_Max_XOR_Pair(TrieNode* root, int num)
{
    TrieNode* curr = root;
    int tempans = 0;
    for(int i=31; i>=0; i--)
    {
        int bit = ((num>>i) & 1);
        if(bit == 1)
        {
            if(curr->left != NULL)
            {
                curr = curr->left;
                tempans = tempans + pow(2, i);
            }
            else
            {
                curr = curr->right;
            }
        }
        else if(bit == 0)
        {
            if(curr->right != NULL)
            {
                curr = curr->right;
                tempans = tempans + pow(2, i);
            }
            else
            {
                curr = curr->left;
            }
        }
    }
    return tempans;
}

int Get_Pair(TrieNode* root, int n, int arr[])
{
    int res = INT_MIN;
    for(int i=0; i<n; i++)
    {
        int ans = Find_Max_XOR_Pair(root, arr[i]);
        res = max(res, ans);
    }
    return res;
}

int max_xor(int arr[], int n)
{
    TrieNode* root = new TrieNode();
    for(int i=0; i<n; i++)
    {
        Insert_In_Trie(root, arr[i]);
    }
    return Get_Pair(root, n, arr);
}

/// Maximum XOR Subarray (Tries)

/// Space Complexity - O(n * 31) 
/// Time Complexity - O(n * n * n)
int maxSubarrayXOR(int n, int arr[])
{    
    int ans = 1;
    int temp = INT_MIN;
    for(int i=0; i<n; i++)
    {
        ans = max(arr[i], (ans ^ arr[i]));
        temp = max(temp, ans);
    }
    return temp;
}

int Max_XOR_Subarray(int* arr, int n)
{
    TrieNode* root = new TrieNode();
    int max_xor = 0;
    int prexor = 0;
    for(int i=0; i<n; i++)
    {
        prexor = prexor ^ arr[i];
        Insert_In_Trie(root, prexor);
        int temp_ans = Find_Max_XOR_Pair(root, prexor);
        max_xor = max(max_xor, temp_ans);
    }
    return max_xor;
}

/// Maximum XOR subset

/// Space Complexity - O(1) 
/// Time Complexity - O(n * 31)
int maxSubarrayXOR(int arr[], int n)
{
    int idx = 0;

    for(int i=31; i>=0; i--)
    {
        int max_idx = idx;
        int max_ele = INT_MIN;

        for(int j=idx; j<n; j++)
        {
            if((arr[j] & (1 << i)) != 0)
            {
                if(arr[j] > max_ele)
                {
                    max_ele = arr[j];
                    max_idx = j;
                }
            }
        }

        if(max_ele == INT_MIN)
        {
            continue;
        }

        swap(arr[idx], arr[max_idx]);
        max_idx = idx;

        for(int k=0; k<n; k++)
        {
            if(k != max_idx)
            {
                if((arr[k] & (1 << i)) != 0)
                {
                    arr[k] = arr[k] ^ arr[max_idx];
                }
            }
        }
        idx++;
    }

    int res = 0;
    for(int i=0; i<n; i++)
    {
        res = res ^ arr[i];
    }
    return res;
}

/// Maximum AND Of 2 Number In Array

/// Space Complexity - O(1) 
/// Time Complexity - O(n * 32)
int maxAND(int arr[], int n) 
{
    int res = 0;

    for (int bit = 31; bit >= 0; bit--) 
    {
        int count = 0;
        int temp = res | (1 << bit);

        for (int i = 0; i < n; i++) 
        {
            if ((arr[i] & temp) == temp)
                count++;
        }

        if (count >= 2)
            res = temp;
    }

    return res;
}

/// Swap all odd and even bits

/// Space Complexity - O(1) 
/// Time Complexity - O(31)
unsigned int swapBits(unsigned int n)
{
    for(int i=0; i<32; i=i+2)
    {
        unsigned int odd = (n & (1 << i));
        unsigned int even = (n & (1 << (i + 1)));
        if(odd == 0 && even != 0)
        {
            n = (n | (1 << i));
            n = (n ^ (1 << (i + 1)));
        }
        else if(odd != 0 && even == 0)
        {
            n = (n ^ (1 << i));
            n = (n | (1 << (i + 1)));
        }
    }
    return n;
}

/// Sum of XOR of all pairs

/// Space Complexity - O(1) 
/// Time Complexity - O(n * 32)
long long int sumXOR(int arr[], int n)
{
    long long int res = 0;
    for(int j=0; j<32; j++)
    {
        int ones = 0;
        int zeros = 0;
        for(int i=0; i<n; i++)
        {
            int bit = ((1<<j) & arr[i]);
            if(bit == 0)
            {
                zeros++;
            }
            else
            {
                ones++;
            }
        }
        res = res + (ones * zeros * pow(2, j));
    }
    return res;
}

/// Shortest Subarray With OR at Least K

/// Space Complexity - O(32) 
/// Time Complexity - O(n * 32)
int minimumSubarrayLength(vector<int>& arr, int k) 
{
    int res = INT_MAX;
    vector<int> vec(32, 0);

    int i = 0;
    int j = 0;

    int temp = 0;

    while (j < arr.size()) 
    {
        temp |= arr[j];
        int ele = arr[j];
        int idx = 0;
        while(ele != 0) 
        {
            if(ele & 1 != 0)
            {
                vec[idx]++;
            }
            idx++;
            ele = ele >> 1;
        }
        while(temp >= k)
        {
            res = min(res, j - i + 1);
            int ele = arr[i];
            int idx = 0;

            while(ele != 0)
            {
                if(ele & 1 != 0)
                {
                    vec[idx]--;
                    if(vec[idx] == 0)
                    {
                        temp ^= (1 << idx);
                    }
                }
                idx++;
                ele = ele >> 1;
            }
            i++;
        }
        j++;
    }
    return res == INT_MAX ? -1 : res;
}

/// Number of Wonderful Substrings

/// Space Complexity - O(2^10) 
/// Time Complexity - O(n * 10)
int wonderfulSubstrings(string str)
{
    int ans = 0;
    unordered_map<int, int> mp;
    mp[0] = 1;
    int mask = 0;
    for(auto it : str)
    {
        int val = it - 'a';
        mask ^= (1 << val);
        ans += mp[mask];
        for(int i=0; i<10; i++)
        {
            int temp_mask = mask ^ (1 << i);
            ans += mp[temp_mask];
        }
        mp[mask]++;
    }
    return ans;
}

/// Find the Longest Substring Containing Vowels in Even Counts

/// Space Complexity - O(n) 
/// Time Complexity - O(n)
int findTheLongestSubstring(string str)
{
    int temp = 0;
    unordered_map<int,int> mp;
    mp[0] = -1;
    int len = 0;

    for(int i=0; i<str.size(); i++)
    {
        if(str[i] == 'a' || str[i] == 'e' || str[i] == 'i' || str[i] == 'o' || str[i] == 'u')
        {
            temp = temp ^ (str[i] - 'a' + 1);
            if(mp.find(temp) == mp.end())
            {
                mp[temp] = i;
            }
        }
        if(mp.find(temp) != mp.end())
        {
            len = max(len, i - mp[temp]);
        }
    }
    return len;
}

/// Check If a String Contains All Binary Codes of Size K

/// Space Complexity - O(n) 
/// Time Complexity - O(n)
bool hasAllCodes(string str, int k)
{
    if(str.size() < k)
    {
        return false;
    }
    unordered_set<long long> st;
    long long sum = 0;

    for(int i=0; i<k; i++)
    {
        if(str[i] == '1')
        {
            sum = sum * 2 + 1;
        }
        else
        {
            sum = sum * 2;
        }
    }
    st.insert(sum);

    int j = 0;
    for(int i=k; i<str.size(); i++)
    {
        if(str[j] == '1')
        {
            sum = sum - (1 << (k - 1));
        }
        if(str[i] == '1')
        {
            sum = sum * 2 + 1;
        }
        else
        {
            sum = sum * 2;
        }
        j++;
        st.insert(sum);
    }
    for(int i=0; i<(1<<k); i++)
    {
        if(st.find(i) == st.end())
        {
            return false;
        }
    }
    return true;
}

/// Sum of two numbers without using arithmetic operators

/// Space Complexity - O(1) 
/// Time Complexity - O(max(bits of a, bits of b))
int Sum_Of_Two_Numbers(int a, int b)
{
    int Xor = (a ^ b);
    int carry = (a & b);
    if(carry == 0)
    {
        return Xor;
    }
    return Sum_Of_Two_Numbers(Xor, carry << 1);
}

/// Division without using multiplication, division 

/// Space Complexity - O(1) 
/// Time Complexity - 0(logn)
int divide(int dividend, int divisor) 
{
    if (divisor == 0) return INT_MAX;   // division by zero
    if (dividend == INT_MIN && divisor == -1) return INT_MAX;

    // Determine sign
    bool negative = (dividend < 0) ^ (divisor < 0);

    long long dvd = abs(dividend);
    long long dvs = abs(divisor);

    long long quotient = 0;

    while (dvd >= dvs) 
    {
        long long temp = dvs;
        long long multiple = 1;

        // Find largest multiple of divisor
        while ((temp << 1) <= dvd) 
        {
            temp <<= 1;
            multiple <<= 1;
        }

        dvd -= temp;
        quotient += multiple;
    }

    return negative ? -quotient : quotient;
}

/// Calculate square of a number without using *, / and pow()

/// Space Complexity - O(1) 
/// Time Complexity - O(logn)
int square(int n) 
{
    n = abs(n);
    int result = 0;
    int temp = n;
    int shift = 0;

    while (temp > 0) 
    {
        if (temp & 1) 
        {
            result += (n << shift);
        }
        shift++;
        temp >>= 1;
    }
    return result;
}

/// Bitwise AND of Numbers Range

/// Space Complexity - O(1) 
/// Time Complexity - O(32)
int rangeBitwiseAnd(int m, int n)
{
    int count = 0;
    while(m != n)
    {
        m = (m >> 1);
        n = (n >> 1);
        count++;
    }
    int res = (m << count);
    return res;
}

/// Count Set Bits in First N natural numbers

/// Space Complexity - O(1) 
/// Time Complexity - O(logn)
int countSetBits(int n) 
{
    if (n == 0) return 0;

    int x = log2(n);
    int bitsUpTo2x = x * (1 << (x - 1));
    int msbBits = n - (1 << x) + 1;
    int rest = n - (1 << x);

    return bitsUpTo2x + msbBits + countSetBits(rest);
}

/// Construct minimum bitwise array 2

/// Space Complexity - O(n) 
/// Time Complexity - O(n * 31)
vector<int> minBitwiseArray(vector<int>& arr) 
{
    vector<int> res(arr.size(), -1);

    for(int i=0; i<arr.size(); i++)
    {
        bool found = false;
        int min_ans = INT_MAX;
        for(int bit=0; bit<=30; bit++)
        {
            if(((arr[i] >> bit) & 1) == 1)
            {
                int ans = (arr[i] ^ (1 << bit));
                if((ans | (ans + 1)) == arr[i])
                {
                    min_ans = min(min_ans, ans);
                    found = true;
                }
            }
        }
        if(found == true)
        {
            res[i] = min_ans;
        }
    }
    return res;    
}

/// Flip Columns For Maximum Number of Equal Rows

/// Space Complexity - O(n) 
/// Time Complexity - O(n^3)
int maxEqualRowsAfterFlips(vector<vector<int>>& matrix)
{
    unordered_map<string, int> freq;

    for (auto& row : matrix)
    {
        string key;
        bool flip = row[0] == 1;

        for (int bit : row)
        {
            if (flip)
                key.push_back((bit ^ 1) + '0');
            else
                key.push_back(bit + '0');
        }

        freq[key]++;
    }

    int ans = 0;
    for (auto& [_, count] : freq)
        ans = max(ans, count);

    return ans;
}

/// Concatenation of Consecutive Binary Numbers

/// Space Complexity - O(1) 
/// Time Complexity - O(n)
int concatenatedBinary(int n) 
{
    long long ans = 0;
    long long MOD = 1e9 + 7;
    int bit_length = 0;

    for (int i = 1; i <= n; i++) {
        // If 'i' is a power of 2, its binary representation needs 1 more bit.
        if ((i & (i - 1)) == 0) {
            bit_length++;
        }
        
        // Shift the current answer left by 'bit_length' spaces 
        // Then use bitwise OR (or addition) to append 'i'
        ans = ((ans << bit_length) | i) % MOD;
    }

    return ans;
}