#include<bits/stdc++.h>
using namespace std;

/// Uncommon words of two sentences

/// Space Complexity - O(n) 
/// Time Complexity - O(n)
vector<string> uncommonFromSentences(string s1, string s2) 
{
    unordered_map<string,int> mp;

    string temp = s1 + " " + s2;
    stringstream ss(temp);
    while(getline(ss, temp, ' '))
    {
        mp[temp]++;
    }

    vector<string> res;
    auto it = mp.begin();
    while(it != mp.end())
    {
        if(it->second == 1)
        {
            res.push_back(it->first);
        }
        it++;
    }
    return res;
}

/// Remove Sub-Folders from the File System

/// Space Complexity - O(n) 
/// Time Complexity - O(n * maxLength + nlogn)
unordered_set<string> st;

bool Check_For_Sub_Folder(string& str)
{
    string temp = "";
    for(int i=0; i<str.size(); i++)
    {
        if(str[i] == '/')
        {
            if(st.find(temp) != st.end())
            {
                return false;
            }
            temp += str[i];
        }
        else
        {
            temp += str[i];
        }
    }
    st.insert(str);
    return true;
}

vector<string> removeSubfolders(vector<string>& folder)
{
    sort(folder.begin(), folder.end());
    vector<string>ans;
    for(auto it : folder)
    {
        if(Check_For_Sub_Folder(it) == true)
        {
            ans.push_back(it);
        }
    }
    return ans;
}

/// Check if One String Swap Can Make Strings Equal

/// Space Complexity - O(n) 
/// Time Complexity - O(n)
bool areAlmostEqual(string s1, string s2)
{
    int len1 = s1.size();
    int len2 = s2.size();
    int count = 0;

    char ch1;
    char ch2;

    if(len1 != len2)
    {
        return false;
    }

    for(int i=0; i<len1; i++)
    {
        if(s1[i] != s2[i] && count == 0)
        {
            count++;
            ch1 = s1[i];
            ch2 = s2[i];
        }
        else if(s1[i] != s2[i] && count == 1)
        {
            if(s1[i] == ch2 && s2[i] == ch1)
            {
                count++;
            }
            else
            {
                return false;
            }
        }
        else if(s1[i] != s2[i] && count == 2)
        {
            return false;
        }
    }
    if(count == 2 || count == 0)
    {
        return true;
    }
    return false;
}

/// Count Binary Strings

/// Space Complexity - O(1) 
/// Time Complexity - O(n)
int countBinarySubstrings(string str)
{
    int prev = 0;
    int cur = 1;

    int res = 0;
    int n = str.size();
    for(int i=1; i<n; i++)
    {
        if(str[i] == str[i - 1])
        {
            cur++;
        }
        else
        {
            res += min(cur, prev);
            prev = cur;
            cur = 1;
        }
    }
    res += min(cur, prev);
    return res;
}

/// Count Occurrences of Anagrams

/// Space Complexity - O(m) 
/// Time Complexity - O(n * m)
int search(string pat, string txt)
{
    unordered_map<char,int> mp;
    unordered_map<char,int> out;
    for(int i=0; i<pat.size(); i++)
    {
        mp[pat[i]]++;
    }
    for(int i=0; i<pat.size(); i++)
    {
        out[txt[i]]++;
    }
    int count = 0;
    int k = 0;
    for(int i=pat.size(); i<=txt.size(); i++)
    {
        auto it = mp.begin();
        bool check = true;
        while(it != mp.end())
        {
            if(out.find(it->first) == out.end() || out[it->first] != it->second)
            {
                check = false;
                break;
            }
            it++;
        }
        if(check == true)
        {
            count++;
        }
        out[txt[k]]--;
        k++;
        out[txt[i]]++;
    }
    return count;
}

/// Maximum Length of a Concatenated String with Unique Characters

/// Space Complexity - O(1) 
/// Time Complexity - O(2^n)
bool Check_If_Possible(string str)
{
    vector<int> count_char(26, 0);
    for(int i=0; i<str.size(); i++)
    {
        if(count_char[str[i] - 97] == 0)
        {
            count_char[str[i] - 97]++;
        }
        else
        {
            return false;
        }
    }
    return true;
}

int res = 0;
void Get_Concatenated_String(vector<string>& arr, int idx, string str)
{
    int size = str.size();
    res = max(res, size);

    for(int i=idx; i<arr.size(); i++)
    {
        if(Check_If_Possible(str + arr[i]) == true)
        {
            Get_Concatenated_String(arr, i + 1, str + arr[i]);
        }
    }
}

int maxLength(vector<string>& arr) 
{
    Get_Concatenated_String(arr, 0, "");
    return res;
}

/// Count Of Substrings Containing Every Vowel And K Consonants II

/// Space Complexity - O(1) 
/// Time Complexity - O(n)
bool isVowel(char c) 
{
    return c == 'a' || c == 'e' || c == 'i' || c == 'o' || c == 'u';
}

long long atLeastK(string& word, int k) 
{
    int n = word.size();
    long long ans = 0;
    int consonants = 0;
    int left = 0;
    unordered_map<char, int> vowel_map;

    for (int right = 0; right < n; right++) 
    {
        if (isVowel(word[right])) 
        {
            vowel_map[word[right]]++;
        } 
        else 
        {
            consonants++;
        }

        while (vowel_map.size() == 5 && consonants >= k)
        {
            ans += n - right;
            if (isVowel(word[left])) 
            {
                vowel_map[word[left]]--;
                if (vowel_map[word[left]] == 0) 
                {
                    vowel_map.erase(word[left]);
                }
            } 
            else 
            {
                consonants--;
            }
            left++;
        }
    }
    return ans;
}

long long countOfSubstrings(string word, int k)
{
    return atLeastK(word, k) - atLeastK(word, k + 1);
}

/// Longest Nice Substring

/// Space Complexity - O(n) 
/// Time Complexity - O(n^2)
string longestNiceSubstring(string str)
{
    if(str.size() < 2)
    {
        return "";
    }
    unordered_set<char> st(str.begin(), str.end());

    for(int i=0; i<str.size(); i++)
    {
        if(st.find(toupper(str[i])) == st.end() || st.find(tolower(str[i])) == st.end())
        {
            string s1 = longestNiceSubstring(str.substr(0, i));
            string s2 = longestNiceSubstring(str.substr(i + 1));
            if(s1.size() >= s2.size())
            {
                return s1;
            }
            else
            {
                return s2;
            }
        }
    }
    return str;
}

/// Unique Length-3 Palindromic Subsequences

/// Space Complexity - O(n) 
/// Time Complexity - O(mapLength * n)
int countPalindromicSubsequence(string s)
{
    unordered_map<char, vector<int>> mp;
    for(int i=0; i<s.size(); i++)
    {
        mp[s[i]].push_back(i);
    }

    int ans = 0;
    for(auto it : mp)
    {
        char ch = it.first;
        if(it.second.size() >= 2)
        {
            int fi = it.second[0];
            int li = it.second[it.second.size() - 1];
            unordered_set<char> nst;

            for(int i=fi+1; i<li; i++)
            {
                nst.insert(s[i]);
            }
            ans += nst.size();
        }
    }
    return ans;
}

/// Longest String Chain

/// Space Complexity - O(n) 
/// Time Complexity - O(nlogn + n^2)
bool compare_length(string& str1, string& str2)
{
    return (str1.size() < str2.size());
}

bool Compare_Strings(string& str2, string& str1)
{
    if(str2.size() + 1 != str1.size())
    {
        return false;
    }
    int i = 0;
    int j = 0;

    int n = str1.size();
    int m = str2.size();

    while(i < n && j < m)
    {
        if(str1[i] != str2[j])
        {
            i++;
        }
        else
        {
            i++;
            j++;
        }
    }
    if((i == n && j == m) || (i == n - 1 && j == m))
    {
        return true;
    }
    return false;
}

int longestStrChain(vector<string>& words)
{
    sort(words.begin(), words.end(), compare_length);
    int ans = 1;
    int n = words.size();
    vector<int> dp(n, 1);

    for(int i=0; i<n; i++)
    {
        for(int j=0; j<i; j++)
        {
            if((Compare_Strings(words[j], words[i]) == true) && (dp[j] + 1 > dp[i]))
            {
                dp[i] = dp[j] + 1;
            }
        }
        ans = max(ans, dp[i]);
    }
    return ans;
}

/// Swap For Longest Repeated Character Substring

/// Space Complexity - O(n * 26) 
/// Time Complexity - O(n * 26)
int maxRepOpt1(string str)
{
    vector<vector<int>> idx(26);
    for(int i=0; i<str.size(); i++)
    {
        idx[str[i] - 'a'].push_back(i);
    }

    int res = 0;
    for(int ch=0; ch<26; ch++)
    {
        int curr = 1;
        int prev = 0;
        int max_len = 0;
        for(int i=1; i<idx[ch].size(); i++)
        {
            if(idx[ch][i] == idx[ch][i - 1] + 1)
            {
                curr++;
            }
            else
            {
                prev = idx[ch][i] == idx[ch][i - 1] + 2 ? curr : 0;
                curr = 1;
            }
            max_len = max(max_len, curr + prev);
        }
        res = max(res, max_len + (idx[ch].size() > max_len ? 1 : 0));
    }
    return res;
}

/// Minimum Deletions to Make String Balanced

/// Space Complexity - O(n) 
/// Time Complexity - O(n)
int minimumDeletions(string str)
{
    int a_count = 0;
    for(int i=0; i<str.size(); i++)
    {
        if(str[i] == 'a')
        {
            a_count++;
        }
    }

    int b_count = 0;
    int ans = INT_MAX;

    for(int i=0; i<str.size(); i++)
    {
        if(str[i] == 'a')
        {
            a_count--;
        }
        ans = min(ans, a_count + b_count);
        if(str[i] == 'b')
        {
            b_count++;
        }
    }
    return ans;
}

/// Shortest Common Super Sequence

/// Space Complexity - O(n * m) 
/// Time Complexity - O(n * m)
string LongestCommonSubsequence(string s1, string s2)
{
    int m = s1.size();
    int n = s2.size();
    string arr[m + 1][n + 1];
    for (int i=0; i<=m; i++)
    {
        for (int j=0; j<=n; j++)
        {
            if(i == 0 || j == 0)
            {
                arr[i][j] = "";
            }
            if(s1[i - 1] == s2[j - 1])
            {
                arr[i][j] = arr[i - 1][j - 1] + s1[i - 1];
            }
            else
            {
                arr[i][j] = max(arr[i - 1][j], arr[i][j - 1]);
            }
        }
    }
    return arr[m][n];
}

string shortestCommonSupersequence(string X, string Y, int m, int n)
{
    string LCS = LongestCommonSubsequence(X, Y);
    string res = "";
    int i = 0;
    int j = 0;
    for(char ch : LCS)
    {
        while(X[i] != ch)
        {
            res += X[i];
            i++;
        }
        while(Y[j] != ch)
        {
            res += Y[j];
            j++;
        }
        res += ch;
        i++;
        j++;
    }
    res += X.substr(i) + Y.substr(j);
    return res;
}

/// Longest Common Sub Sequence of 3 Sequences

/// Space Complexity - O(n^3) 
/// Time Complexity - O(n^3)
int LCSof3(string A, string B, string C)
{
    int m = A.size();
    int n = B.size();
    int o = C.size();
    int dp[m + 1][n + 1][o + 1];
    memset(dp, 0, sizeof(dp));
    for (int i=1; i<=m; i++)
    {
        for (int j=1; j<=n; j++)
        {
            for(int k=1; k<=o; k++)
            {
                if(A[i - 1] == B[j - 1] && B[j - 1] == C[k - 1])
                {
                    dp[i][j][k] = 1 + dp[i - 1][j - 1][k - 1];
                }
                else
                {
                    dp[i][j][k] = max(dp[i - 1][j][k], max(dp[i][j - 1][k], dp[i][j][k - 1]));
                }
            }
        }
    }
    return dp[m][n][o];
}

/// Longest Repeating Subsequence & No Over Lapping

/// Space Complexity - O(n^2) 
/// Time Complexity - O(n^2)
int Longest_Repeating_Subsequence(string str)
{
    int n = str.size();
    int dp[n + 1][n + 1];
    memset(dp, 0, sizeof(dp));
    for (int i=1; i<=n; i++)
    {
        for (int j=1; j<=n; j++)
        {
            if(str[i - 1] == str[j - 1] && i != j)
            {
                dp[i][j] = dp[i - 1][j - 1] + 1;
            }
            else
            {
                dp[i][j] = max(dp[i][j - 1], dp[i - 1][j]);
            }
        }
    }
    return dp[n][n];
}

/// Extra Characters in a String 

/// Space Complexity - O(n) 
/// Time Complexity - O(n * n)

/// Memoization
int Find_Substring(string str, unordered_set<string>& st, vector<int>& dp, int idx)
{
    int res = INT_MAX;
    if(str.size() == idx)
    {
        return 0;
    }
    if(dp[idx] != -1)
    {
        return dp[idx];
    }
    string temp = "";
    for(int i=idx; i<str.size(); i++)
    {
        temp += str[i];
        int temp_res = Find_Substring(str, st, dp, i + 1);
        if(st.find(temp) != st.end())
        {
            res = min(res, temp_res);

        }
        else
        {
            res = min(res, (i - idx + 1) + temp_res);
        }
    }
    return dp[idx] = res;
}

/// DP
int minExtraChar(string str, vector<string>& dict) 
{
    vector<int> dp(str.size(), INT_MAX);
    unordered_set<string> st(dict.begin(), dict.end());

    for(int i=0; i<str.size(); i++)
    {
        dp[i] = i > 0 ? dp[i - 1] + 1 : 1;
        for(int j=i; j>=0; j--)
        {
            if(st.find(str.substr(j, i - j + 1)) != st.end())
            {
                int val = j > 0 ? dp[j - 1] : 0;
                dp[i] = min(dp[i], val);
            }
        }
    }
    return dp[str.size() - 1];
}

/// Longest Repeating Sub-String & No Over Lapping

/// Space Complexity - O(n^2) 
/// Time Complexity - O(n^2)

/// Recursive Solution
int findSuffix(int i, int j, string &s, vector<vector<int>> &memo) 
{
    if (j == s.length()) 
    {
        return 0;
    }

    if (memo[i][j] != -1) 
    {
        return memo[i][j];
    }
        
    if (s[i] == s[j]) 
    {
        memo[i][j] = 1 + min(findSuffix(i + 1, j + 1, s, memo), j - i - 1);
    }
    else 
    {
        memo[i][j] = 0;
    }

    return memo[i][j];
}

string longestSubstring(string s) 
{

    int n = s.length();
    vector<vector<int>> memo(n, vector<int>(n, -1));

    // find length of non-overlapping
    // substrings for all pairs (i,j)
    for (int i = 0; i < n; i++) 
    {
        for (int j = i + 1; j < n; j++) 
        {
            findSuffix(i, j, s, memo);
        }
    }

    string ans = "";
    int ansLen = 0;

    for (int i = 0; i < n; i++) 
    {
        for (int j = i + 1; j < n; j++) 
        {
            if (memo[i][j] > ansLen) 
            {
                ansLen = memo[i][j];
                ans = s.substr(i, ansLen);
            }
        }
    }

    return ansLen > 0 ? ans : "-1";
}

/// DP Solution
string longestSubstring(string str) 
{
    int n = str.length();
    vector<vector<int>> dp(n + 1, vector<int>(n + 1, 0));
    
    string ans = "";
    int ansLen = 0;
    
    for (int i=n-1; i>=0; i--) 
    {
        for (int j=n-1; j>i; j--) 
        {
            if (str[i] == str[j]) 
            { 
                dp[i][j] = 1 + min(dp[i + 1][j + 1], j - i - 1);
                
                if (dp[i][j] >= ansLen) 
                {
                    ansLen = dp[i][j];
                    ans = str.substr(i, ansLen);
                }
            }
        }
    }
    
    return ansLen > 0 ? ans : "-1";
}

/// Longest Harmonious Subsequence

/// Space Complexity - O(n) 
/// Time Complexity - O(n)
int findLHS(vector<int>& arr)
{
    int n = arr.size();
    int maxx = 0;
    unordered_map<int,int> mp;
    for(int i=0; i<n; i++)
    {
        mp[arr[i]]++;
    }

    for(auto it : mp)
    {
        int x = it.first;
        if(mp.find(x + 1) != mp.end())
        {
            maxx = max(maxx , it.second + mp[x + 1]);
        }
        if(mp.find(x - 1) != mp.end())
        {
            maxx = max(maxx , it.second + mp[x - 1]);
        }
    }
    return maxx;
}

/// Number of Times string-2 appear as subsequence/substring in string-1

/// Space Complexity - O(n * m) 
/// Time Complexity - O(n * m) 
int countWays(string str1, string str2)
{
    int dp[str1.size() + 1][str2.size() + 1];
    for(int i=0; i<=str1.size(); i++)
    {
        for(int j=0; j<=str2.size(); j++)
        {
            if(j == 0)
            {
                dp[i][j] = 1;
            }
            else if(i == 0)
            {
                dp[i][j] = 0;
            }
            else if(str1[i - 1] == str2[j - 1])
            {
                dp[i][j] = dp[i - 1][j - 1] + dp[i - 1][j];
            }
            else
            {
                dp[i][j] = dp[i - 1][j];
            }
        }
    }
    return dp[str1.size()][str2.size()];
}

/// Count of Substrings with at-most K Distinct Characters

/// Space Complexity - O(n) 
/// Time Complexity - O(n)
int Count_Substring_At_Most_K(string str, int k)
{
    vector<int> count_char(26, 0);
    int res = 0;
    int i = 0;
    int j = 0;
    while(i < str.size())
    {
        if(count_char[str[i] - 97] == 0)
        {
            k--;
        }
        count_char[str[i] - 97]++;
        while(k < 0)
        {
            count_char[str[j] - 97]--;
            if(count_char[str[j] - 97] == 0)
            {
                k++;
            }
            j++;
        }
        res += (i - j + 1);
        i++;
    }
    return res;
}

/// Count number of substrings with distinct k characters

/// Space Complexity - O(n) 
/// Time Complexity - O(n)
int substrCount(string str, int k)
{
    int first = Count_Substring_At_Most_K(str, k);
    int second = Count_Substring_At_Most_K(str, k - 1);
    return (first - second);
}

/// Longest Substring Of All Vowels in Order

/// Space Complexity - O(n) 
/// Time Complexity - O(n)
int longestBeautifulSubstring(string str)
{
    int n = str.size();
    int count = 1;
    int len = 1;
    int max_len = 0;
    for (int i=1; i<n; i++)
    {
        if(str[i - 1] == str[i])
        {
            len++;
        }
        else if(str[i - 1] < str[i])
        {
            len++;
            count++;
        }
        else
        {
            count = 1;
            len = 1;
        }
        if(count == 5)
        {
            max_len = max(max_len, len);
        }
    }
    return max_len;
}

/// Count Vowel Substrings of a String

/// Space Complexity - O(n) 
/// Time Complexity - O(n)
int Count_Vowels_At_Most_Times(string str, int k)
{
    unordered_set<char> vowel = {'a', 'e', 'i', 'o', 'u'};
    unordered_map<char, int> mp;

    int count = 0;
    int i = 0;

    for(int j=0; j<str.size(); j++)
    {
        if(vowel.find(str[j]) == vowel.end())
        {
            mp.clear();
            i = j + 1;
            continue;
        }
        else
        {
            mp[str[j]]++;
            while(i <= j && mp.size() > k)
            {
                mp[str[i]]--;
                if(mp[str[i]] == 0)
                {
                    mp.erase(str[i]);
                }
                i++;
            }
        }
        count += (j - i + 1);
    }
    return count;
}

int countVowelSubstrings(string word)
{
    return (Count_Vowels_At_Most_Times(word, 5) - Count_Vowels_At_Most_Times(word, 4));
}

/// Length Of Longest Substring With Unique Characters (without repeating characters)

/// Space Complexity - O(n) 
/// Time Complexity - O(n)
int longestUniqueSubsttr(string str)
{
    unordered_map<char,int> mp;
    int length = 0;
    int n = str.size();
    int start = 0;
    int end = 0;
    while(end < n)
    {
        if(mp.find(str[end]) == mp.end())
        {
            mp[str[end]] = end;
        }
        else
        {
            start = max(start, mp[str[end]] + 1);
            mp[str[end]] = end;
        }
        length = max(length, end - start + 1);
        end++;
    }
    return length;
}

/// Longest Repeating Character Replacement

/// Space Complexity - O(n) 
/// Time Complexity - O(n)
int characterReplacement(string str, int k)
{
    int res = 0;
    int n = str.size();
    unordered_map<char, int> mp;

    int max_freq = 0;
    int j = 0;
    for(int i=0; i<n; i++)
    {
        mp[str[i]]++;
        max_freq = max(max_freq, mp[str[i]]);
        while((i - j + 1) - max_freq > k)
        {
            mp[str[j]]--;
            j++;
        }
        res = max(res, i - j + 1);
    }
    return res;
}

/// Smallest window in a string containing all the characters of another string

/// Space Complexity - O(n) 
/// Time Complexity - O(n)
string minWindow(string A, string B)
{
    int s_idx = 0;
    int len = A.size();
    bool check = false;

    unordered_map<char,int> mp;
    for(int i=0; i<B.size(); i++)
    {
        mp[B[i]]++;
    }

    int match_count = 0;
    int desire = B.size();

    int i = 0;
    int j = 0;

    while(i < A.size())
    {
        if(mp.find(A[i]) != mp.end())
        {
            if(mp[A[i]] >= 1)
            {
                match_count++;
            }
            mp[A[i]]--;
        }
        if(match_count == desire)
        {
            check = true;
            while(match_count == desire)
            {
                if(i - j + 1 < len)
                {
                    len = i - j + 1;
                    s_idx = j;
                }
                if(mp.find(A[j]) != mp.end())
                {
                    mp[A[j]]++;
                    if(mp[A[j]] >= 1)
                    {
                        match_count--;
                    }
                }
                j++;
            }
        }
        i++;
    }
    if(check == true)
    {
        return A.substr(s_idx, len);
    }
    return "";
}

/// Smallest Distinct Window Contain All Unique Character of String Itself

/// Space Complexity - O(n) 
/// Time Complexity - O(n)
string findSubString(string arr)
{
    string output;
    int ans = INT_MAX;
    int n = arr.size();
    int count = 0;
    unordered_set<char> s;
    for(int i=0; i<n; i++)
    {
        s.insert(arr[i]);
    }
    int unique = s.size();
    int* temp = new int[256];
    for(int i=0; i<256; i++)
    {
        temp[i] = 0;
    }
    int j = 0;
    for(int i=0; i<n; i++)
    {
        temp[arr[i]]++;
        if(temp[arr[i]] == 1)
        {
            count++;
        }
        if(count == unique)
        {
            while(temp[arr[j]] >= 2)
            {
                temp[arr[j]]--;
                j++;
            }
            int size = i - j + 1;
            if(ans > size)
            {
                ans = size;
                output = arr.substr(j, size);
            }
        }
    }
    return output;
}

/// Verify Alien Dictionary

/// Space Complexity - O(1) 
/// Time Complexity - O(n * maxLen)
bool Compare_Words(string& str1, string& str2, string& order)
{
    int i = 0;
    while(i < str1.size() && str1[i] == str2[i]) /// special case for prefix str1 = app and str2 = apple
    {
        i++;
    }
    if(str1.size() == i)
    {
        return true;
    }
    else if(str2.size() == i)
    {
        return false;
    }
    return (order.find(str1[i]) < order.find(str2[i]));
}

bool isAlienSorted(vector<string>& words, string order)
{
    int n = words.size();
    for(int i=0; i<n-1; i++)
    {
        if(Compare_Words(words[i], words[i + 1], order) == false)
        {
            return false;
        }
    }
    return true;
}

/// Delete Columns to Make Sorted II

/// Space Complexity - O(n) 
/// Time Complexity - O(n * m)
int minDeletionSize(vector<string>& strs) 
{
    int n = strs.size();
    int m = strs[0].size();
    
    vector<bool> sorted(n - 1, false);
    int deletions = 0;

    for (int col = 0; col < m; col++) 
    {
        bool bad = false;

        for (int i = 0; i < n - 1; i++) 
        {
            if (!sorted[i] && strs[i][col] > strs[i + 1][col]) 
            {
                bad = true;
                break;
            }
        }

        if (bad) 
        {
            deletions++;
            continue;
        }

        for (int i = 0; i < n - 1; i++) 
        {
            if (!sorted[i] && strs[i][col] < strs[i + 1][col]) 
            {
                sorted[i] = true;
            }
        }
    }

    return deletions;
}

/// Delete Columns to Make Sorted III

/// Space Complexity - O(n) 
/// Time Complexity - O(n * m * n)
int minDeletionSize(vector<string>& strs) 
{
    int n = strs.size();
    int m = strs[0].size();

    vector<int> dp(m, 1);  // LIS on columns

    for (int i = 0; i < m; i++) 
    {
        for (int j = 0; j < i; j++) 
        {
            bool valid = true;
            for (int r = 0; r < n; r++) 
            {
                if (strs[r][j] > strs[r][i]) 
                {
                    valid = false;
                    break;
                }
            }

            if (valid) 
            {
                dp[i] = max(dp[i], dp[j] + 1);
            }
        }
    }

    int maxKept = *max_element(dp.begin(), dp.end());
    return m - maxKept;
}

/// Vowels of All Substrings

/// Space Complexity - O(n) 
/// Time Complexity - O(n)
bool Check_Vowel(char ch)
{
    if(ch == 'a' || ch == 'i' || ch == 'e' || ch == 'o' || ch == 'u')
    {
        return true;
    }
    return false;
}

long long countVowels(string word)
{
    int n = word.size();
    long long ans = 0;
    for(int i=0; i<n; i++)
    {
        if(Check_Vowel(word[i]) == true)
        {
            ans += 1ll * (n - i) * (i + 1);
        }
    }
    return ans;
}

/// Longest Binary Subsequence Less Than or Equal to K

/// Space Complexity - O(1) 
/// Time Complexity - O(n)
int longestSubsequence(string str, int k)
{
    int maxLen = 0;
    int n = str.size();
    for(int i=0; i<n; i++)
    {
        if(str[i] == '0')
        {
            maxLen++;
        }
    }

    int val = 1;
    for(int i=n-1; i>=0; i--)
    {
        if(str[i] == '1')  
        {
            maxLen++;  
            k -= val;   
        }
        val = val * 2;
        if(val > k)
        {
            break;
        }
    }
    return maxLen;
}

/// Find the longest string

/// Space Complexity - O(n) 
/// Time Complexity - O(nlogn)
static bool compare_length(string& str1, string& str2)
{
    return (str1.size() < str2.size());
}
    
bool Compare_Strings(string& str2, string& str1)
{
    if(str2.size() + 1 != str1.size())
    {
        return false;
    }
    int i = 0;
    int j = 0;
    
    int n = str1.size();
    int m = str2.size();
    
    while(i < n && j < m)
    {
        if(str1[i] != str2[j])
        {
            i++;
        }
        else
        {
            i++;
            j++;
        }
    }
    if((i == n && j == m) || (i == n - 1 && j == m))
    {
        return true;
    }
    return false;
}
    
int longestStrChain(vector<string>& words)
{
    sort(words.begin(), words.end(), compare_length);
    int ans = 1;
    int n = words.size();
    vector<int> dp(n, 1);
    
    for(int i=0; i<n; i++)
    {
        for(int j=0; j<i; j++)
        {
            if((Compare_Strings(words[j], words[i]) == true) && (dp[j] + 1 > dp[i]))
            {
                dp[i] = dp[j] + 1;
            }
        }
        ans = max(ans, dp[i]);
    }
    return ans;
}

/// Longest Palindrome by Concatenating Two Letter Words

/// Space Complexity - O(n) 
/// Time Complexity - O(n)
int longestPalindrome(vector<string>& words)
{
    unordered_map<string,int> mp;
    int res = 0;

    for(auto str : words)
    {
        string cur = str;
        reverse(cur.begin(),cur.end());
        if(mp[cur] >= 1)
        {
            mp[cur]--;
            res += 4;
        }
        else
        {
            mp[str]++;
        }
    }

    for(auto it : mp)
    {
        if(it.second >= 1 && it.first[0] == it.first[1])
        {
            res += 2;
            break;
        }
    }
    return res;
}

/// Push Dominoes

/// Space Complexity - O(1) 
/// Time Complexity - O(n^2)
string pushDominoes(string str)
{
    str = 'L' + str + 'R';
    int n = str.size();

    int p_idx = 0;

    for(int i=1; i<n; i++)
    {
        if(str[i] == 'L')
        {
            if(str[p_idx] == 'L')
            {
                for(int j=p_idx+1; j<i; j++)
                {
                    str[j] = 'L';
                }
            }
            else if(str[p_idx] == 'R')
            {
                int left = p_idx + 1;
                int right = i - 1;
                while(left < right)
                {
                    str[left] = 'R';
                    str[right] = 'L';
                    left++;
                    right--;
                }
            }
            p_idx = i;
        }
        else if(str[i] == 'R')
        {
            if(str[p_idx] == 'R')
            {
                for(int j=p_idx+1; j<i; j++)
                {
                    str[j] = 'R';
                }
            }
            // else if(str[p_idx] == 'L')
            // { }
            p_idx = i;
        }
    }

    string res = "";
    for(int i=1; i<n-1; i++)
    {
        res += str[i];
    }
    return res;
}

/// Decoded String at Index

/// Space Complexity - O(n) 
/// Time Complexity - O(n)
string decodeAtIndex(string str, int k)
{
    long long int size = 0;
    int n = str.size();

    for(int i=0; i<n; i++)
    {
        if(str[i] >= '0' && str[i] <= '9')
        {
            size = size * (str[i] - '0');
        }
        else
        {
            size++;
        }
    }

    string res = "";
    for(int i=n-1; i>=0; i--)
    {
        k = k % size;
        if(k == 0 && (str[i] >= 'a' && str[i] <= 'z'))
        {
            res += str[i];
            return res;
        }
        if(str[i] >= '0' && str[i] <= '9')
        {
            size = size / (str[i] - '0');
        }
        else
        {
            size--;
        }
    }
    return res;
}

/// Transform One String to Another using Minimum Number of Given Operation

/// Space Complexity - O(n) 
/// Time Complexity - O(n)
int transform(string A, string B)
{
    if(A.size() != B.size())
    {
        return -1;
    }

    unordered_map<char, int> mp;

    for(int i=0; i<A.size(); i++)
    {
        mp[A[i]]++;
    }
    for(int i=0; i<B.size(); i++)
    {
        mp[B[i]]--;
    }

    for(auto it : mp)
    {
        if(it.second != 0)
        {
            return -1;
        }
    }

    int i = A.size() - 1;
    int j = B.size() - 1;
    int res = 0;
    while(i >= 0 && j >= 0)
    {
        while(i >= 0 && A[i] != B[j])
        {
            res++;
            i--;
        }
        i--;
        j--;
    }
    return res;
}

/// Colorful Strings

/// Space Complexity - O(n) 
/// Time Complexity - O(n^2)
int possibleStrings(int n, int r, int b, int g)
{
    int sum = 0;
    int fact[n + 1];
    fact[0] = 1;
    for(int i=1; i<=n; i++)
    {
        fact[i] = fact[i - 1] * i;
    }
    int left = n - (r + g + b);
    for(int i=0; i<=left; i++)
    {
        for(int j=0; j<=left-i; j++)
        {
            int k = left - (i + j);
            int temp = fact[i + r] * fact[j + b] * fact[k + g];
            sum = sum + (fact[n] / temp);
        }
    }
    return sum;
}

/// String Concatenation Problem

/// Space Complexity - O(n) 
/// Time Complexity - O(n^2)
vector<int> Fin_Substring(string str, const vector<string>& word)
{
    int size_word = word[0].size();
    int word_count = word.size();
    int total_char = size_word * word_count;

    vector<int> res;

    if(size_word * word_count > str.size())
    {
        return res;
    }

    unordered_map<string, int> mp;
    for(int i=0; i<word_count; i++)
    {
        mp[word[i]]++;
    }

    int len = str.size() - (size_word * word_count);
    for(int i=0; i<=len; i++)
    {
        unordered_map<string, int> temp_mp(mp);

        int j = i;
        int count = word_count;

        while(j + size_word <= str.size()) 
        {
            string temp_word = str.substr(j, size_word);
            if(mp.find(temp_word) == mp.end())
            {
                break;
            }
            else
            {
                temp_mp[temp_word]--;
                if(temp_mp[temp_word] == 0)
                {
                    temp_mp.erase(temp_word);
                }
            }
            j += size_word;
        }
        if(temp_mp.size() == 0)
        {
            res.push_back(i);
        }
    }
    return res;
}

/// Design a Food Rating System

/// Space Complexity - O(n) 
/// Time Complexity - O(nlogn)
struct CompareValues
{
    bool operator()(const pair<int, string>& obj1, const pair<int, string>& obj2) const
    {
        if (obj1.first == obj2.first)
        {
            return obj1.second < obj2.second;
        }
        return obj1.first > obj2.first;
    }
};

class FoodRatings
{
    public:
    unordered_map<string, set<pair<int, string>, CompareValues>> cuisineMap;
    unordered_map<string, pair<int, string>> foodMap;

    FoodRatings(vector<string>& foods, vector<string>& cuisines, vector<int>& ratings)
    {
        for(int i=0; i<foods.size(); i++)
        {
            cuisineMap[cuisines[i]].insert({ratings[i], foods[i]});
            foodMap[foods[i]] = {ratings[i], cuisines[i]};
        }
    }

    void changeRating(string food, int newRating)
    {
        string cuisine = foodMap[food].second;
        int currentRating = foodMap[food].first;

        foodMap[food].first = newRating;

        cuisineMap[cuisine].erase({currentRating, food});
        cuisineMap[cuisine].insert({newRating, food});  
    }

    string highestRated(string cuisine)
    {
        return cuisineMap[cuisine].begin()->second;
    }
};

/// Word Subsets

/// Space Complexity - O(26) 
/// Time Complexity - O(W2Len * W2maxLen * 26 + W1Len * W1maxLen * 26)
vector<int> giveMeFreq(string word)
{
    vector<int> freq(26, 0);
    for(int i=0; i<word.size(); i++)
    {
        freq[word[i] - 'a']++;
    }
    return freq;
}

vector<string> wordSubsets(vector<string>& words1, vector<string>& words2)
{
    vector<string> ans;
    vector<int> max_Freq_w2(26, 0);

    for(auto x : words2)
    {
        vector<int> freq = giveMeFreq(x);
        for(int i=0; i<26; i++)
        {
            max_Freq_w2[i] = max(freq[i], max_Freq_w2[i]);
        }
    }

    for(auto x : words1)
    {
        vector<int> freq = giveMeFreq(x);
        bool flag = true;
        for(int i=0; i<26; i++)
        {
            if(freq[i] < max_Freq_w2[i])
            {
                flag = false;
                break;
            }
        }
        if(flag == true)
        {
            ans.push_back(x);
        }
    }
    return ans;
}

/// Longest Substring with At Least K Repeating Characters

/// Space Complexity - O(n) 
/// Time Complexity - O(n^2)
int longestSubstringKRepeatingCharacter(string str, int k)
{
    unordered_map<char, int> mp;
    if(str.size() == 0 || str.size() < k)
    {
        return 0;
    }
    if(k <= 1)
    {
        return str.size();
    }
    for(int i=0; i<str.size(); i++)
    {
        mp[str[i]]++;
    }

    int i = 0;
    while(i < str.size() && mp[str[i]] >= k)
    {
        i++;
    }

    if(i >= str.size())
    {
        return i;
    }

    int len1 = longestSubstringKRepeatingCharacter(str.substr(0, i), k);
    while(i < str.size() && mp[str[i]] < k)
    {
        i++;
    }
    int len2 = longestSubstringKRepeatingCharacter(str.substr(i), k);

    return max(len1, len2);
}

/// Count Palindromic Sub-Strings

/// Space Complexity - O(n^2) 
/// Time Complexity - O(n^2)
int count_palindromic_sub_strings(string str)
{
    int count = 0;
    int n = str.size();
    int dp[n][n];
    memset(dp, 0, sizeof dp);
    int k = n;
    for(int g=0; g<n; g++)
    {
        int j = g;
        for(int i=0; i<k; i++)
        {
            if(i == j)
            {
                dp[i][j] = 1;
            }
            else if(j - i == 1)
            {
                if(str[i] == str[j])
                {
                    dp[i][j] = 1;
                }
            }
            else
            {
                if(str[i] == str[j])
                {
                    dp[i][j] = dp[i + 1][j - 1]; // mid part
                }
                else
                {
                    dp[i][j] = 0;
                }
            }
            if(dp[i][j] == 1)
            {
                count++;
            }
            j++;
        }
        k--;
    }
    return count;
}

/// Count Palindromic Sub-Sequences

/// Space Complexity - O(n^2) 
/// Time Complexity - O(n^2)
int count_palindromic_subsequence(string str)
{
    int count = 0;
    int n = str.size();
    int dp[n][n];
    memset(dp, 0, sizeof dp);
    int k = n;
    for(int g=0; g<n; g++)
    {
        int j = g;
        for(int i=0; i<k; i++)
        {
            if(i == j)
            {
                dp[i][j] = 1;
            }
            else if(j - i == 1)
            {
                if(str[i] == str[j])
                {
                    dp[i][j] = 3;
                }
                else
                {
                    dp[i][j] = 2;
                }
            }
            else
            {
                if(str[i] != str[j])
                {
                    dp[i][j] = dp[i][j - 1] + dp[i + 1][j] - dp[i + 1][j - 1];
                }         ///     prefix          suffix         mid part
                else
                {
                    dp[i][j] = dp[i][j - 1] + dp[i + 1][j] + 1;
                }       ///       prefix          suffix
            }
            count += dp[i][j];
            j++;
        }
        k--;
    }
    return count;
}

/// Count Distinct Palindromic Sub-Sequences

/// Space Complexity - O(n^2) 
/// Time Complexity - O(n^2)
int count_palindromic_subsequence(string str)
{
    int count = 0;
    vector<int> prev(str.size(), -1);

    unordered_map<char,int> mp;

    for(int i=0; i<str.size(); i++)
    {
        if(mp.find(str[i]) != mp.end())
        {
            prev[i] = mp[str[i]];
        }
        mp[str[i]] = i;
    }

    mp.clear();
    vector<int> nxt(str.size(), str.size());

    for(int i=str.size()-1; i>=0; i--)
    {
        if(mp.find(str[i]) != mp.end())
        {
            nxt[i] = mp[str[i]];
        }
        mp[str[i]] = i;
    }

    vector<vector<int>> dp(str.size(), vector<int>(str.size(), 0));
    int k = str.size();

    for(int g=0; g<str.size(); g++)
    {
        int j = g;
        for(int i=0; i<k; i++)
        {
            if(i == j)
            {
                dp[i][j] = 1;
            }
            else if(j - i == 1)
            {
                dp[i][j] = 2;
            }
            else
            {
                if(str[i] != str[j])
                {
                    dp[i][j] = dp[i][j - 1] + dp[i + 1][j] - dp[i + 1][j - 1];
                }         ///     prefix          suffix         mid part
                else
                {
                    int prev_idx = prev[j];
                    int nxt_idx = nxt[i];
                    if(prev_idx == nxt_idx)   /// 1 A in middle
                    {
                        dp[i][j] = 2 * dp[i + 1][j - 1] + 1;
                    }
                    else if(nxt_idx > prev_idx)  /// no A in middle
                    {
                        dp[i][j] = 2 * dp[i + 1][j - 1] + 2;
                    }
                    else /// More than 2 A in middle
                    {
                        dp[i][j] = 2 * dp[i + 1][j - 1] - dp[nxt_idx + 1][prev_idx - 1];
                    }
                }
            }
            count += dp[i][j];
            j++;
        }
        k--;
    }
    return count;
}

/// Longest Substring That can be Converted into Palindrome By Rearranging its Characters

/// Space Complexity - O(n) 
/// Time Complexity - O(n * 26) 
int longestSubstringPalindrome(string str, int n)
{
    int res = 0;
    int mask = 0;

    unordered_map<int, int> index;
    index[mask] = -1;

    for(int i=0; i<n; i++)
    {
        int temp = str[i] - 'a';
        mask = mask ^ (1 << temp);

        if(index.find(mask) != index.end())
        {
            res = max(res, i - index[mask]);
        }
        else
        {
            index[mask] = i;
        }

        for(int j=0; j<26; j++)
        {
            int temp_mask = mask ^ (1 << j);
            if(index.find(temp_mask) != index.end())
            {
                res = max(res, i - index[temp_mask]);
            }
        }
    }
    return res;
}

/// Longest Balanced SubString II

/// Space Complexity - O(n) 
/// Time Complexity - O(n ) 
int longestBalancedSubstring(string s) 
{
    int maxLen = 0;
    int n = s.length();

    // Case 1: Single character runs
    for (int i = 0; i < n; ) 
    {
        int j = i;
        while (j < n && s[j] == s[i]) 
        {
            j++;
        }
        maxLen = max(maxLen, j - i);
        i = j;
    }

    // Case 2: Two distinct characters
    maxLen = max(maxLen, solveTwoChars(s, 'a', 'b'));
    maxLen = max(maxLen, solveTwoChars(s, 'a', 'c'));
    maxLen = max(maxLen, solveTwoChars(s, 'b', 'c'));

    // Case 3: All three characters
    maxLen = max(maxLen, solveThreeChars(s));

    return maxLen;
}

int solveTwoChars(const string &s, char c1, char c2) 
{
    int maxLen = 0;
    unordered_map<int, int> mp;
    mp[0] = -1;

    int diff = 0;

    for (int i = 0; i < s.length(); i++) 
    {
        char ch = s[i];

        if (ch == c1) diff++;
        else if (ch == c2) diff--;
        else 
        {
            mp.clear();
            mp[0] = i;
            diff = 0;
            continue;
        }

        if (mp.count(diff)) 
        {
            maxLen = max(maxLen, i - mp[diff]);
        } 
        else 
        {
            mp[diff] = i;
        }
    }

    return maxLen;
}

int solveThreeChars(const string &s) 
{
    int maxLen = 0;
    unordered_map<string, int> mp;
    mp["0,0"] = -1;

    vector<int> count(3, 0); // a, b, c

    for (int i = 0; i < s.length(); i++) 
    {
        count[s[i] - 'a']++;

        int diffB = count[1] - count[0];
        int diffC = count[2] - count[0];

        string key = to_string(diffB) + "," + to_string(diffC);

        if (mp.count(key)) 
        {
            maxLen = max(maxLen, i - mp[key]);
        } 
        else 
        {
            mp[key] = i;
        }
    }

    return maxLen;
}

/// Palindrome Pairs

/// Space Complexity - O(n * L) 
/// Time Complexity - O(n * L^2)
bool Is_Palindrome(string str)
{
    int si = 0;
    int ei = str.size() - 1;
    while(si < ei)
    {
        if(str[si] != str[ei])
        {
            return false;
        }
        si++;
        ei--;
    }
    return true;
}

vector<vector<int>> palindromePairs(vector<string>& arr)
{
    vector<vector<int>> output;

    unordered_map<string, int> mp;
    for(int i=0; i<arr.size(); i++)
    {
        mp[arr[i]] = i;
    }

    if(mp.find("") != mp.end())
    {
        int idx = mp[""];
        for(int i=0; i<arr.size(); i++)
        {
            if(i != idx && Is_Palindrome(arr[i]) == true)
            {
                output.push_back({i, idx});
                output.push_back({idx, i});
            }
        }
    }

    for(int i=0; i<arr.size(); i++)
    {
        string rev_str = arr[i];
        reverse(rev_str.begin(), rev_str.end());
        if(mp.find(rev_str) != mp.end())
        {
            int idx = mp[rev_str];
            if(idx != i)
            {
                output.push_back({i, idx});
            }
        }
    }

    for(int i=0; i<arr.size(); i++)
    {
        string str = arr[i];
        for(int j=1; j<str.size(); j++)
        {
            string left_str = str.substr(0, j);
            string right_str = str.substr(j);
            if(Is_Palindrome(left_str) == true)
            {
                string rev_right_str = right_str;
                reverse(rev_right_str.begin(), rev_right_str.end());
                if(mp.find(rev_right_str) != mp.end())
                {
                    int idx = mp[rev_right_str];
                    output.push_back({idx, i});
                }
            }
            if(Is_Palindrome(right_str) == true)
            {
                string rev_left_str = left_str;
                reverse(rev_left_str.begin(), rev_left_str.end());
                if(mp.find(rev_left_str) != mp.end())
                {
                    int idx = mp[rev_left_str];
                    output.push_back({i, idx});
                }
            }
        }
    }

    return output;
}

/// Count number of distinct subsequence

/// Space Complexity - O(n) 
/// Time Complexity - O(n)
int distinctSubsequences(string str)
{
    int n = str.size();
    unordered_map<char,int> mp;
    int dp[n + 1];
    dp[0] = 1;
    for(int i=1; i<=n; i++)
    {
        if(mp.find(str[i - 1]) == mp.end())
        {
            dp[i] = dp[i - 1] * 2;
        }
        else
        {
            int j = mp[str[i - 1]];
            dp[i] = (dp[i - 1] * 2) - dp[j - 1];
        }
        mp[str[i - 1]] = i;
    }
    return dp[n];
}

/// Count number of distinct substrings

/// Space Complexity - O(n^2) 
/// Time Complexity - O(n^2)
class TrieNode
{
    public:
    TrieNode** child;

    TrieNode()
    {
        child = new TrieNode*[26];
        for (int i=0; i<26; i++)
        {
            child[i] = NULL;
        }
    }
};

int countDistinctSubstring(string str)
{
    TrieNode* mainroot = new TrieNode();
    int n = str.size();
    int count = 0;
    for(int i=0; i<n; i++)
    {
        TrieNode* root = mainroot;
        for(int j=i; j<n; j++)
        {
            if(root->child[str[j] - 97] == NULL)
            {
                count++;
                root->child[str[j] - 97] = new TrieNode();
            }
            root = root->child[str[j] - 97];
        }
    }
    return count + 1;
}

/// Count special palindromes in a String

/// Space Complexity - O(n) 
/// Time Complexity - O(n)
long long CountSpecialPalindrome(string str)
{
    long long result = 0;
    vector<long long> sameChar(str.size(), 0);

    int i = 0;
    while(i < str.size())
    {
        long long sameCharCount = 1;
        int j = i + 1;
        while(str[i] == str[j] && j < str.size())
        {
            sameCharCount++,
            j++;
        }
        result += (sameCharCount * (sameCharCount + 1) / 2);
        sameChar[i] = sameCharCount;
        i = j;
    }

    for(int i=1; i<str.size(); i++)
    {
        if(str[i] == str[i - 1])
        {
            sameChar[i] = sameChar[i - 1];
        }

        if(i > 0 && i < (str.size() - 1) && (str[i - 1] == str[i + 1] && str[i] != str[i - 1]))
        {
            result += min(sameChar[i - 1], sameChar[i + 1]);
        }
    }

    return result - str.size();
}

/// Minimum Number of Moves to Make Palindrome

/// Space Complexity - O(1) 
/// Time Complexity - O(n^2)
int minMovesToMakePalindrome(string str)
{
    int L = 0;
    int R = str.size() - 1;
    int count = 0;

    while(L < R)
    {
        int si = L;
        int ei = R;

        while(str[si] != str[ei])
        {
            ei--;
        }
        if(si == ei)
        {
            swap(str[ei], str[ei + 1]);
            count++;
            continue;
        }
        else
        {
            while(ei < R)
            {
                swap(str[ei], str[ei + 1]);
                ei++;
                count++;
            }
        }
        L++;
        R--;
    }
    return count;
}

/// Match specific pattern

/// Space Complexity - O(n) 
/// Time Complexity - O(n * maxLen)
string Encode_The_String(string str)
{
    unordered_map<char, int> mp;
    string res = "";
    int n = str.size();
    int j = 1;
    for(int i=0; i<n; i++)
    {
        if(mp.find(str[i]) == mp.end())
        {
            mp[str[i]] = j;
            j++;
        }
        res = res + to_string(mp[str[i]]);
    }
    return res;
}

vector<string> findMatchedWords(vector<string> dict, string patt)
{
    vector<string> output;
    string hash = Encode_The_String(patt);
    for(int i=0; i<dict.size(); i++)
    {
        if(dict[i].size() == patt.size() && Encode_The_String(dict[i]) == hash)
        {
            output.push_back(dict[i]);
        }
    }
    return output;
}

/// Maximum Product of Word Lengths

/// Space Complexity - O(n) 
/// Time Complexity - O(n^2)
int maxProduct(vector<string>& words)
{
    int n = words.size();
    vector<int> arr(n, 0);
	int ans = 0;

	for(int i=0; i<n; i++)
    {
		for(int j=0; j<words[i].size(); j++)
        {
			arr[i] |= (1<<(words[i][j] - 'a'));
		}
    }

    for(int i=0; i<n; i++)
    {
        for(int j=i+1; j<n; j++)
        {
            if((arr[i] & arr[j]) == 0)
            {
                int num1 =  words[i].size();
                int num2 =  words[j].size();
                ans = max(ans, num1 * num2);
            }
        }
    }
    return ans;
}

/// Additive sequence

/// Space Complexity - O(n) 
/// Time Complexity - O(n^3)
bool Find_Sum(string A, string B, string C, bool found)
{
    if(C.size() == 0 && found == true)
    {
        return true;
    }
    long long int num1 = stoll(A, nullptr, 10);
    long long int num2 = stoll(B, nullptr, 10);
    string temp = to_string(num1 + num2);
    int n = temp.size();
    if(n <= C.size() && (C.substr(0, n) == temp))
    {
        return Find_Sum(B, temp, C.substr(n), true);
    }
    else
    {
        return false;
    }
}

bool isAdditiveSequence(string str)
{
    int n = str.size();
    if(n < 3)
    {
        return false;
    }
    for(int i=1; i<(n-1); i++)
    {
        string A = str.substr(0, i);
        for(int j=i+1; j<n; j++)
        {
            string B = str.substr(i, j - i);
            if(Find_Sum(A, B, str.substr(j), false) == true)
            {
                return true;
            }
        }
    }
    return false;
}

/// Short Encoding of Words

/// Space Complexity - O(n) 
/// Time Complexity - O(n)
int ans = 0;
void insertInTrie(TrieNode* root, string& word)
{
    TrieNode* crawler = root;
    for(int i=word.size()-1; i>= 0; i--)
    {
        int idx = word[i] - 'a';
        if(crawler->child[idx] == NULL)
        {
            crawler->child[idx] = new TrieNode();
        }
        crawler = crawler->child[idx];
    }
}

void SearchEncodedString(TrieNode* root, int depth)
{
    bool isLeaf = true;
    for(int i=0; i<26; i++)
    {
        if(root->child[i] != NULL)
        {
            isLeaf = false;
            SearchEncodedString(root->child[i], depth + 1);
        }
    }
        
    if(isLeaf == true)
    {
        ans += depth + 1;
    }
}

int minimumLengthEncoding(vector<string>& words) 
{
    // create root
    trieNode* root = new trieNode();

    // insert all words of array in reverse fashion
    for(string& word : words)
    {
        insertInTrie(root, word);
    }

    // dfs call and consider deapth of only lead
    SearchEncodedString(root, 0);

    return ans;
}

/// Concatenated Words 

/// Space Complexity - O(n) 
/// Time Complexity - O(n * n * 2^maxLen)
bool Find_Concatenated_Word(unordered_set<string>& dict, string str)
{
    if(str.size() == 0)
    {
        return true;
    }
    int n = str.size();
    for(int i=0; i<n; i++)
    {
        if(dict.find(str.substr(0, i + 1)) != dict.end())
        {
            if(Find_Concatenated_Word(dict, str.substr(i + 1)) == true)
            {
                return true;
            }
        }
    }
    return false;
}

vector<string> findAllConcatenatedWordsInADict(vector<string>& arr)
{
    unordered_set<string> dict;
	for(int i=0; i<arr.size(); i++)
	{
		dict.insert(arr[i]);
	}
    vector<string> res;
    for(int i=0; i<arr.size(); i++)
    {
        dict.erase(arr[i]);
        if(Find_Concatenated_Word(dict, arr[i]) == true)
        {
            res.push_back(arr[i]);
        }
        dict.insert(arr[i]);
    }
	return res;
}

/// Length of the Longest Valid Substring

/// Space Complexity - O(n) 
/// Time Complexity - O(n^2)
int longestValidSubstring(string word, vector<string>& forbidden)
{
    unordered_set<string> st(forbidden.begin(), forbidden.end());

    int len = 0;
    int si = 0;
    int ei = 0;
    
    for(int ei=0; ei<word.size(); ei++)
    {
        for(int i=ei; i>=si & i>ei-10; i--)
        {
            string temp = word.substr(i, ei - i + 1);
            if(st.find(temp) != st.end())
            {
                si = i + 1;
                break;
            }
        }
        len = max(len, ei - si + 1);
    }
    return len;
}

/// Move Pieces to Obtain a String

/// Space Complexity - O(1) 
/// Time Complexity - O(n)
bool canChange(string start, string target)
{
    int indexS = 0;
    int indexT = 0;
    while(indexS < start.size() || indexT < target.size())
    {
        while(indexS < start.size() && start[indexS] == '_')
        {
            indexS++;
        }
        while(indexT < target.size() && target[indexT] == '_')
        {
            indexT++;
        }
        if(indexS == start.size() && indexT == target.size())
        {
            return true;
        }
        if(start[indexS] != target[indexT])
        {
            return false;
        }
        if(target[indexT] == 'L' && indexS < indexT)
        {
            return false;
        }
        if(target[indexT] == 'R' && indexS > indexT)
        {
            return false;
        }
        indexS++;
        indexT++;
    }
    return true;
}


/// Largest number in K swaps

/// Space Complexity - O(1) 
/// Time Complexity - O(n^k)
void findMaximumNum_Helper(string& str, int n, int k, int i, string& ans)
{
    if(k == 0 || i == n)
    {
        return;
    }
    char maxch = str[i];
    for(int j=i+1; j<n; j++)
    {
        if(str[j] > maxch)
        {
            maxch = str[j];
        }
    }
    if(maxch != str[i])
    {
        k--;
    }
    for(int j=n-1; j>=i; j--)
    {
        if(str[j] == maxch)
        {
            swap(str[i], str[j]);
            if(str > ans)
            {
                ans = str;
            }
            findMaximumNum_Helper(str, n, k, i + 1, ans);
            swap(str[j], str[i]);
        }
    }
}

/// Maximize the Confusion of an Exam

/// Space Complexity - O(1) 
/// Time Complexity - O(n)
int maxConsecutiveAnswers(string str, int k)
{
    int max_res = 0;
    int count = 0;
    int si = 0;
    int n = str.size();
    for(int ei=0; ei<n; ei++)
    {
        if(str[ei] == 'F')
        {
            count++;
        }
        while(count > k)
        {
            if(str[si] == 'F')
            {
                count--;
            }
            si++;
        }
        max_res = max(max_res, ei - si + 1);
    }

    si = 0;
    count = 0;

    for(int ei=0; ei<n; ei++)
    {
        if(str[ei] == 'T')
        {
            count++;
        }
        while(count > k)
        {
            if(str[si] == 'T')
            {
                count--;
            }
            si++;
        }
        max_res = max(max_res, ei - si + 1);
    }
    return max_res;
}

/// Maximize Number of Subsequences in a String

/// Space Complexity - O(n) 
/// Time Complexity - O(n)
long long maximumSubsequenceCount(string text, string pat)
{
    string temp1 = pat[0] + text;
    string temp2 = text + pat[1];
    long long count = 0;
    long long ans1 = 0;

    for(int i=0; i<temp1.size(); i++)
    {
        if(temp1[i] == pat[0])
        {
            count++;
        }
        else if(temp1[i] == pat[1])
        {
            ans1 += count;
        }
    }
    if(pat[0] == pat[1])
    {
        ans1 += (count * (count - 1)) / 2;
    }

    count = 0;
    long long ans2 = 0;
    for(int i=temp2.size()-1; i>=0; i--)
    {
        if(temp2[i] == pat[1])
        {
            count++;
        }
        else if(temp2[i] == pat[0])
        {
            ans2 += count;
        }
    }
    if(pat[0] == pat[1])
    {
        ans2 += (count * (count - 1)) / 2;
    }
    return max(ans1, ans2);
}

/// Take K characters From Each Character Present in String

/// Space Complexity - O(1) 
/// Time Complexity - O(n)
int takeCharacters(string str, int k) 
{
    int countA = 0; 
    int countB = 0; 
    int countC = 0; 
    for(int i=0; i<str.size(); i++)
    {
        if(str[i] == 'a')
        {
            countA++;
        } 
        else if(str[i] == 'b') 
        {
            countB++;
        } 
        else 
        {
            countC++;
        }
    }

    if(countA < k || countB < k || countC < k)
    {
        return -1;
    }
    
    int ei = 0;
    int si = 0;
    int notDeletedWindowSize = 0;
    while(ei < str.size())
    {
        if(str[ei] == 'a')
        {
            countA--;
        } 
        else if(str[ei] == 'b') 
        {
            countB--;
        } 
        else 
        {
            countC--;
        }

        while(si <= ei && (countA < k || countB < k || countC < k)) 
        {
            if(str[si] == 'a')
            {
                countA++;
            } 
            else if(str[si] == 'b') 
            {
                countB++;
            } 
            else 
            {
                countC++;
            }
            si++;
        }
        notDeletedWindowSize = max(notDeletedWindowSize, ei - si + 1);
        ei++;
    }
    return str.size() - notDeletedWindowSize; 
}

/// Can Make Palindrome from Substring

/// Space Complexity - O(n * 26) 
/// Time Complexity - O(n * 26 + queries.length * 26) 
vector<bool> canMakePaliQueries(string s, vector<vector<int>>& queries) 
{
    int n = s.size();

    // prefix[i][j] = count of char ('a' + j) in s[0..i-1]
    vector<vector<int>> prefix(n + 1, vector<int>(26, 0));

    for (int i = 0; i < n; i++) 
    {
        prefix[i + 1] = prefix[i];          // copy previous counts
        prefix[i + 1][s[i] - 'a']++;         // increment current char
    }

    vector<bool> result;

    for (auto &q : queries) 
    {
        int left = q[0];
        int right = q[1];
        int k = q[2];

        int oddCount = 0;

        // Count characters with odd frequency in range [left, right]
        for (int j = 0; j < 26; j++) 
        {
            int cnt = prefix[right + 1][j] - prefix[left][j];
            if (cnt % 2 != 0) oddCount++;
        }

        // Each replacement can fix 2 odd counts
        result.push_back(oddCount / 2 <= k);
    }

    return result;
}

/// Number of subsequence of type a^i b^j c^k

/// Space Complexity - O(1) 
/// Time Complexity - O(n)
int fun(string str)
{
    int enda = 0;
    int endb = 0;
    int endc = 0;
    int n = str.size();
    for(int i=0; i<n; i++)
    {
        if(str[i] == 'a')
        {
            enda = (2 * enda) + 1;
        }
        else if(str[i] == 'b')
        {
            endb = (2 * endb) + enda;
        }
        else if(str[i] == 'c')
        {
            endc = (2 * endc) + endb;
        }
    }
    return endc;
}

/// Find The Rank Of The Word among all its permutations

/// Space Complexity - O(n) 
/// Time Complexity - O(n)
int Find_Factorial(int n)
{
    if(n == 1 || n == 0)
    {
        return 1;
    }
    return n * Find_Factorial(n - 1);
}

int Get_Small_Characters(string& str, int i)
{
    int count = 0;
    for(int j=i+1; j<str.size(); j++)
    {
        if(str[i] > str[j])
        {
            count++;
        }
    }
    return count;
}

int findRank(string str)
{
    int ans = 1;
    int n = str.size();
    int empty = Find_Factorial(n);
    for(int i=0; i<n; i++)
    {
        long long count = Get_Small_Characters(str, i);
        empty = empty / (n - i);
        ans = ans + (empty * count);
    }
    return ans;
}

/// Number of Matching Subsequences

/// Space Complexity - O(strLen) 
/// Time Complexity - O(WordLen * WordLen * log(strLen))
int numMatchingSubseq(string str, vector<string>& words)
{
    unordered_map<char, vector<int>> mp;
    for(int i=0; i<str.size(); i++)
    {
        mp[str[i]].push_back(i);
    }

    int ans = 0;
    for(int i=0; i<words.size(); i++)
    {
        bool flag = true;
        int idx = -1;
        for(int j=0; j<words[i].size(); j++)
        {
            auto it = upper_bound(mp[words[i][j]].begin(), mp[words[i][j]].end(), idx);
            if(it == mp[words[i][j]].end())
            {
                flag = false;
                break;
            }
            else
            {
                idx = *it;
            }
        }
        if(flag == true)
        {
            ans++;
        }
    }
    return ans;
}


/// Maximum Score From Removing Substrings

/// Space Complexity - O(n) 
/// Time Complexity - O(n)
int Get_Maximum_Score(char ch1, char ch2, string& temp, string& str, int cost)
{
    int ans = 0;
    int n = str.size();
    for(int i=0; i<n; i++)
    {
        if(temp == "")
        {
            temp.push_back(str[i]);
        }
        else
        {
            if(temp.back() == ch1 && str[i] == ch2)
            {
                ans += cost;
                temp.pop_back();
            }
            else
            {
                temp.push_back(str[i]);
            }
        }
    }
    return ans;
}

int maximumGain(string str, int x, int y)
{
    string temp1 = "";
    string temp2 = "";
    int res = 0;
    if(x < y)
    {
        res += Get_Maximum_Score('b', 'a', temp1, str, y);
        res += Get_Maximum_Score('a', 'b', temp2, temp1, x);
    }
    else
    {
        res += Get_Maximum_Score('a', 'b', temp1, str, x);
        res += Get_Maximum_Score('b', 'a', temp2, temp1, y);
    }
    return res;
}

/// Minimum Deletions to Make String K-Special 

/// Space Complexity - O(n) 
/// Time Complexity - O(n) 
int minimumDeletions(string word, int k) 
{
    vector<int> freq(26, 0);
    for (char c : word) 
    {
        freq[c - 'a']++;
    }

    vector<int> freqList;
    for (int f : freq) 
    {
        if (f > 0) 
        {
            freqList.push_back(f);
        }
    }

    sort(freqList.begin(), freqList.end());

    int size = freqList.size();
    int minDeletions = INT_MAX;

    int totalSum = word.length();
    int deletedLeftSum = 0;
    int sumInWindow = 0;

    int j = 0;

    for (int i = 0; i < size; i++) 
    {
        int currentFreq = freqList[i];
        int maxAllowedFreq = currentFreq + k;

        // Expand window to the right
        while (j < size && freqList[j] <= maxAllowedFreq) 
        {
            sumInWindow += freqList[j];
            j++;
        }

        int countRight = size - j;
        int sumRight = totalSum - sumInWindow;

        int deletionsRight = sumRight - countRight * maxAllowedFreq;

        int totalDeletions = deletedLeftSum + deletionsRight;
        minDeletions = min(minDeletions, totalDeletions);

        // Move left pointer
        totalSum -= currentFreq;
        deletedLeftSum += currentFreq;
        sumInWindow -= currentFreq;
    }

    return minDeletions;
}


/// Find the K-th Character in String Game II

/// Space Complexity - O(logK) 
/// Time Complexity - O(logK)   
char kthCharacter(long long k, vector<int>& operations) 
{
    // Base case
    if (k == 1) 
    {
        return 'a';
    }

    long long len = 1;
    int opType = 0;
    long long newK = k;

    // Find which operation block contains k
    for (int i = 0; i < operations.size(); i++) 
    {
        len *= 2;

        if (len >= k) 
        {
            opType = operations[i];
            newK = k - len / 2;
            break;
        }
    }

    // Recursive call
    char res = kthCharacter(newK, operations);

    // Apply operation
    if (opType == 0) 
    {
        return res;
    }

    // Shift character by 1
    return char('a' + (res - 'a' + 1) % 26);
}

/// Find Longest Special Substring That Occurs Thrice

/// Space Complexity - O(n) 
/// Time Complexity - O(n)
int maximumLength(string str)
{
    vector<vector<int>> matrix(26, vector<int>(str.size() + 1, 0));
 
    char prev_char = str[0];
    int length = 0;

    for(int i=0; i<str.size(); i++)
    {
        char curr_char = str[i];
        if(curr_char == prev_char)
        {
            length += 1;
            matrix[curr_char - 'a'][length] += 1;
        } 
        else 
        {
            length = 1;
            matrix[curr_char - 'a'][length] += 1;
            prev_char = curr_char;
        }
    }

    int result = 0;
    for(int i=0; i<26; i++)
    {
        int cumSum = 0;
        for(int j=str.size(); j>=1; j--) 
        {
            cumSum += matrix[i][j];
            if(cumSum >= 3)
            {
                result = max(result, j);
                break;
            }
        }
    }
    return result;
}

/// Longest Palindromic Substring O(N) Manacher's Algorithm

/// Space Complexity - O(n) 
/// Time Complexity - O(n)
string LongestPalindromeSubString(string str)
{
    if(str.size() <= 1)
    {
        return str;
    }

    string text = "#";
    for(int i=0; i<str.size(); i++)
    {
        text = text + str[i] + "#";
    }
    text = "@" + text + "&";

    vector<int> LPS(0, text.size());

    int center = 0;
    int right = 0;

    for(int i=1; i<text.size()-1; i++)
    {
        int mirror = center - (i - center);
        if(i < right)
        {
            LPS[i] = min(LPS[mirror], right - i);
        }
        while(text[i - LPS[i] - 1] == text[i + LPS[i] + 1])
        {
            LPS[i]++;
        }
        if(i + LPS[i] > right)
        {
            center = i;
            right = i + LPS[i];
        }
    }
    
    int mx = 0;
    int idx;
    for(int i=1; i<text.size()-1; i++)
    {
        if(mx < LPS[i])
        {
            idx = i;
            mx = LPS[i];
        }
    }

    int Left = idx - mx;
    int Right = idx + mx;
    string temp = text.substr(Left, Right - Left + 1);

    string res = "";
    for(int i=0; i<temp.size(); i++)
    {
       if(temp[i] != '#')
       {
           res = res + temp[i];
       }
    }
    return res;
}

/// Search Pattern (Rabin - Karp Algorithm)

/// Space Complexity - O(n) 
/// Time Complexity - O(n)
vector<int> Rabin_Karp_Algo(string pat, string txt)
{
    vector<int> output;
    int pattern = 0;
    int text = 0;

    int d = 256;
    int q = 101;
    int h = 1;

    for(int i=1; i<pat.size(); i++)
    {
        h = (h * d) % q;
    }
    for(int i=0; i<pat.size(); i++)
    {
        pattern = ((pattern * d) + pat[i]) % q;
        text = ((text * d) + txt[i]) % q;
    }

    int j = 0;
    for(int i=pat.size(); i<txt.size(); i++)
    {
        if(pattern == text)
        {
            bool flag = true;
            for(int k=0; k<pat.size(); k++)
            {
                if(txt[i - pat.size() + k] != pat[k])
                {
                    flag = false;
                    break;
                }
            }
            if(flag == true)
            {
                output.push_back(i + 1);
            }
        }
        text = ((d * (text - (txt[j] * h))) + txt[i]) % q;
        if(text < 0)
        {
            text = text + q;
        }
        j++;
    }
    if(output.size() == 0)
    {
        output.push_back(-1);
    }
    return output;
}

/// Search Pattern (KMP Algorithm)
/// Length Of Longest Proper Prefix == Length Of Longest Proper Suffix

/// Space Complexity - O(n) 
/// Time Complexity - O(n)
void Get_Prefix_And_Suffix(string str, vector<int>& LPS)
{
    int len = 0;
    int i = 1;
    while(i < str.size())
    {
        if(str[i] == str[len])
        {
            len++;
            LPS[i] = len;
            i++;
        }
        else if(len > 0)
        {
            len = LPS[len - 1];
        }
        else
        {
            LPS[i] = 0;
            i++;
        }
    }
}

vector<int> KMP_Algorithm(string pat, string txt)
{
    vector<int> output;
    string concat = pat + "#" + txt;

    vector<int> LPS(concat.size(), 0);
    Get_Prefix_And_Suffix(concat, LPS);

    for(int i=1; i<concat.size(); i++)
    {
        if(LPS[i] ==  pat.size())
        {
            output.push_back(i + 1 - 2 *  pat.size());
        }
    }
    return output;
}


/// Shortest Palindrome

/// Space Complexity - O(n) 
/// Time Complexity - O(n)
string shortestPalindrome(string s) 
{
    string rev = s;
    reverse(rev.begin(), rev.end());

    string temp = s + "#" + rev;

    vector<int> LPS(n, 0);
    Get_Prefix_And_Suffix(temp, LPS);

    int longestPalPrefix = LPS.back();

    string add = rev.substr(0, s.size() - longestPalPrefix);
    return add + s;
}

/// String Formation From Substring Repeating Again n Again

/// Space Complexity - O(n) 
/// Time Complexity - O(n)
int isRepeat(string str)
{
    int n = str.size();
    vector<int> LPS(n, 0);
    Get_Prefix_And_Suffix(str, LPS);
    if(LPS[n - 1] == 0)
    {
        return 0;
    }
    if(n % (n - LPS[n - 1]) == 0)
    {
        return 1;
    }
    return 0;
}

/// Search Pattern (Z Algorithm)
/// ith idx store - length of longest substring which is also proper prefix

/// Space Complexity - O(n) 
/// Time Complexity - O(n)
void buildZArray(const string& s, vector<int>& Z)
{
    int n = s.size();
    Z.assign(n, 0);

    int L = 0, R = 0;

    for (int i = 1; i < n; i++)
    {
        if (i <= R)
        {
            Z[i] = min(R - i + 1, Z[i - L]);
        }

        while (i + Z[i] < n && s[Z[i]] == s[i + Z[i]])
        {
            Z[i]++;
        }

        if (i + Z[i] - 1 > R)
        {
            L = i;
            R = i + Z[i] - 1;
        }
    }
}

vector<int> Z_Algorithm(const string& text, const string& pattern)
{
    vector<int> result;

    string combined = pattern + "$" + text;
    int patternLen = pattern.size();

    vector<int> Z;
    buildZArray(combined, Z);

    for (int i = 0; i < (int)Z.size(); i++)
    {
        if (Z[i] == patternLen)
        {
            result.push_back(i - patternLen - 1);
        }
    }

    return result;
}

/// Word Break Problem

/// Space Complexity - O(n * m) 
/// Time Complexity - O(n * m) 
class TrieNode
{
    public:
    TrieNode** child;
    bool isTerminal;

    TrieNode()
    {
        this->child = new TrieNode*[26];
        for(int i=0; i<26; i++)
        {
            this->child[i] = NULL;
        }
        this->isTerminal = false;
    }
};

void Insert_In_Trie(TrieNode* root, string temp)
{
    if(temp.size() == 0)
    {
        root->isTerminal = true;
        return;
    }
    int ch = temp[0] - 'a';
    if(root->child[ch] == NULL)
    {
        root->child[ch] = new TrieNode();
    }
    Insert_In_Trie(root->child[ch], temp.substr(1));
}

bool Search_In_Trie(TrieNode* root, string temp)
{
    if(temp.size() == 0)
    {
        if(root->isTerminal == true)
        {
            return true;
        }
        return false;
    }
    int ch = temp[0] - 'a';
    if(root->child[ch] == NULL)
    {
        return false;
    }
    return Search_In_Trie(root->child[ch], temp.substr(1));
}

bool Get_Partition_String(TrieNode*& root, string A)
{
    if(A.size() == 0)
    {
        return true;
    }
    int n = A.size();
    for(int i=0; i<n; i++)
    {
        if(Search_In_Trie(root, A.substr(0, i + 1)) == true)
        {
            if(Get_Partition_String(root, A.substr(i + 1)) == true)
            {
                return true;
            }
        }
    }
    return false;
}

int wordBreak(string A, vector<string>& arr)
{
    TrieNode* root = new TrieNode();
    int n = arr.size();
    for(int i=0; i<n; i++)
    {
        Insert_In_Trie(root, arr[i]);
    }
    return Get_Partition_String(root, A);
}