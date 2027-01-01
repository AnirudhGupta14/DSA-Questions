#include<bits/stdc++.h>
using namespace std;

/// Uncommon Words Of Two Sentences

/// Time Complexity - O(n)
/// Space Complexity - O(n)
vector<string> uncommonFromSentences(string s1, string s2) {
    unordered_map<string, int> mp;

    string temp = s1 + " " + s2;
    stringstream ss(temp);
    while (getline(ss, temp, ' ')) {
        mp[temp]++;
    }

    vector<string> res;
    auto it = mp.begin();
    while (it != mp.end()) {
        if (it->second == 1) {
            res.push_back(it->first);
        }
        it++;
    }
    return res;
}

/// Remove Sub-Folders From The File System

/// Time Complexity - O(n * L * logn) where L = max folder length
/// Space Complexity - O(n * L)
unordered_set<string> st;

bool Check_For_Sub_Folder(string& str) {
    string temp = "";
    for (int i = 0; i < str.size(); i++) {
        if (str[i] == '/') {
            if (st.find(temp) != st.end()) {
                return false;
            }
            temp += str[i];
        } else {
            temp += str[i];
        }
    }
    st.insert(str);
    return true;
}

vector<string> removeSubfolders(vector<string>& folder) {
    st.clear();
    sort(folder.begin(), folder.end());
    vector<string> ans;
    for (auto it : folder) {
        if (Check_For_Sub_Folder(it) == true) {
            ans.push_back(it);
        }
    }
    return ans;
}

/// Check If One String Swap Can Make Strings Equal

/// Time Complexity - O(n)
/// Space Complexity - O(1)
bool areAlmostEqual(const string& s1, const string& s2) {
    int len1 = s1.size();
    int len2 = s2.size();
    int count = 0;

    char ch1;
    char ch2;

    if (len1 != len2) {
        return false;
    }

    for (int i = 0; i < len1; i++) {
        if (s1[i] != s2[i] && count == 0) {
            count++;
            ch1 = s1[i];
            ch2 = s2[i];
        } else if (s1[i] != s2[i] && count == 1) {
            if (s1[i] == ch2 && s2[i] == ch1) {
                count++;
            } else {
                return false;
            }
        } else if (s1[i] != s2[i] && count == 2) {
            return false;
        }
    }
    if (count == 2 || count == 0) {
        return true;
    }
    return false;
}

/// Count Binary Strings

/// Time Complexity - O(n)
/// Space Complexity - O(n)
int countBinarySubstrings(string s) {
    vector<int> runs;
    int count = 1;

    for (int i = 1; i < (int)s.size(); i++) {
        if (s[i] == s[i-1]) {
            count++;
        } else {
            runs.push_back(count);
            count = 1;
        }
    }
    runs.push_back(count);   // push the final run

    int total = 0;
    for (int i = 1; i < (int)runs.size(); i++) {
        total += min(runs[i-1], runs[i]);
    }
    return total;
}

/// Count Occurrences Of Anagrams

/// Time Complexity - O(n * 256)
/// Space Complexity - O(1)
int search(const string& pat, const string& txt) {
    int m = pat.size();
    int n = txt.size();
    if (m == 0 || m > n) {
        return 0;
    }

    vector<int> need(256, 0);
    vector<int> window(256, 0);
    for (unsigned char c : pat) {
        need[c]++;
    }

    int count = 0;
    for (int i = 0; i < n; i++) {
        window[(unsigned char)txt[i]]++;
        if (i >= m) {
            window[(unsigned char)txt[i - m]]--;
        }
        if (i >= m - 1 && window == need) {
            count++;
        }
    }
    return count;
}

/// Maximum Length Of A Concatenated String With Unique Characters

/// Time Complexity - O(2^n * 26)
/// Space Complexity - O(n)
bool Check_If_Possible(string str) {
    vector<int> count_char(26, 0);
    for (int i = 0; i < str.size(); i++) {
        if (count_char[str[i] - 97] == 0) {
            count_char[str[i] - 97]++;
        } else {
            return false;
        }
    }
    return true;
}

int res = 0;
void Get_Concatenated_String(vector<string>& arr, int idx, string str) {
    int size = str.size();
    res = max(res, size);

    for (int i = idx; i < arr.size(); i++) {
        if (Check_If_Possible(str + arr[i]) == true) {
            Get_Concatenated_String(arr, i + 1, str + arr[i]);
        }
    }
}

int maxLength(vector<string>& arr) {
    res = 0;
    Get_Concatenated_String(arr, 0, "");
    return res;
}

/// Count Of Substrings Containing Every Vowel And K Consonants II

/// Time Complexity - O(n)
/// Space Complexity - O(1)
bool isVowel(char c) {
    return c == 'a' || c == 'e' || c == 'i' || c == 'o' || c == 'u';
}

long long atLeastK(string& word, int k) {
    int n = word.size();
    long long ans = 0;
    int consonants = 0;
    int left = 0;
    unordered_map<char, int> vowel_map;

    for (int right = 0; right < n; right++) {
        if (isVowel(word[right])) {
            vowel_map[word[right]]++;
        } else {
            consonants++;
        }

        while (vowel_map.size() == 5 && consonants >= k) {
            ans += n - right;
            if (isVowel(word[left])) {
                vowel_map[word[left]]--;
                if (vowel_map[word[left]] == 0) {
                    vowel_map.erase(word[left]);
                }
            } else {
                consonants--;
            }
            left++;
        }
    }
    return ans;
}

long long countOfSubstrings(string word, int k) {
    return atLeastK(word, k) - atLeastK(word, k + 1);
}

/// Longest Nice Substring

/// Time Complexity - O(n * S) where S = distinct characters (at most 52)
/// Space Complexity - O(n * S)
string longestNiceSubstring(string str) {
    if (str.size() < 2) {
        return "";
    }
    unordered_set<char> st(str.begin(), str.end());

    for (int i = 0; i < str.size(); i++) {
        if (st.find(toupper(str[i])) == st.end() || st.find(tolower(str[i])) == st.end()) {
            string s1 = longestNiceSubstring(str.substr(0, i));
            string s2 = longestNiceSubstring(str.substr(i + 1));
            if (s1.size() >= s2.size()) {
                return s1;
            } else {
                return s2;
            }
        }
    }
    return str;
}

/// Unique Length-3 Palindromic Subsequences

/// Time Complexity - O(26 * n)
/// Space Complexity - O(n)
int countPalindromicSubsequence(string s) {
    unordered_map<char, vector<int>> mp;
    for (int i = 0; i < s.size(); i++) {
        mp[s[i]].push_back(i);
    }

    int ans = 0;
    for (auto it : mp) {
        if (it.second.size() >= 2) {
            int fi = it.second[0];
            int li = it.second[it.second.size() - 1];
            unordered_set<char> nst;

            for (int i = fi+1; i < li; i++) {
                nst.insert(s[i]);
            }
            ans += nst.size();
        }
    }
    return ans;
}

/// Longest String Chain

/// Time Complexity - O(n * logn + n^2 * L) where L = word length
/// Space Complexity - O(n)
bool compare_length(string& str1, string& str2) {
    return (str1.size() < str2.size());
}

bool Compare_Strings(string& str2, string& str1) {
    if (str2.size() + 1 != str1.size()) {
        return false;
    }
    int i = 0;
    int j = 0;

    int n = str1.size();
    int m = str2.size();

    while (i < n && j < m) {
        if (str1[i] != str2[j]) {
            i++;
        } else {
            i++;
            j++;
        }
    }
    if ((i == n && j == m) || (i == n - 1 && j == m)) {
        return true;
    }
    return false;
}

int longestStrChain(vector<string>& words) {
    sort(words.begin(), words.end(), compare_length);
    int ans = 1;
    int n = words.size();
    vector<int> dp(n, 1);

    for (int i = 0; i < n; i++) {
        for (int j = 0; j < i; j++) {
            if ((Compare_Strings(words[j], words[i]) == true) && (dp[j] + 1 > dp[i])) {
                dp[i] = dp[j] + 1;
            }
        }
        ans = max(ans, dp[i]);
    }
    return ans;
}

/// Swap For Longest Repeated Character Substring

/// Time Complexity - O(n)
/// Space Complexity - O(n)
int maxRepOpt1(string str) {
    vector<vector<int>> idx(26);
    for (int i = 0; i < str.size(); i++) {
        idx[str[i] - 'a'].push_back(i);
    }

    int res = 0;
    for (int ch = 0; ch < 26; ch++) {
        int curr = 1;
        int prev = 0;
        int max_len = 0;
        for (int i = 1; i < idx[ch].size(); i++) {
            if (idx[ch][i] == idx[ch][i - 1] + 1) {
                curr++;
            } else {
                prev = idx[ch][i] == idx[ch][i - 1] + 2 ? curr : 0;
                curr = 1;
            }
            max_len = max(max_len, curr + prev);
        }
        res = max(res, max_len + (idx[ch].size() > max_len ? 1 : 0));
    }
    return res;
}

/// Minimum Deletions To Make String Balanced

/// Time Complexity - O(n)
/// Space Complexity - O(1)
int minimumDeletions(string str) {
    int a_count = 0;
    for (int i = 0; i < str.size(); i++) {
        if (str[i] == 'a') {
            a_count++;
        }
    }

    int b_count = 0;
    int ans = INT_MAX;

    for (int i = 0; i < str.size(); i++) {
        if (str[i] == 'a') {
            a_count--;
        }
        ans = min(ans, a_count + b_count);
        if (str[i] == 'b') {
            b_count++;
        }
    }
    return ans;
}

/// Shortest Common Supersequence

/// Time Complexity - O(n * m)
/// Space Complexity - O(n * m)
string LongestCommonSubsequence(const string& s1, const string& s2) {
    int m = s1.size();
    int n = s2.size();
    vector<vector<int>> dp(m + 1, vector<int>(n + 1, 0));
    for (int i = 1; i <= m; i++) {
        for (int j = 1; j <= n; j++) {
            if (s1[i - 1] == s2[j - 1]) {
                dp[i][j] = dp[i - 1][j - 1] + 1;
            } else {
                dp[i][j] = max(dp[i - 1][j], dp[i][j - 1]);
            }
        }
    }

    string lcs = "";
    int i = m;
    int j = n;
    while (i > 0 && j > 0) {
        if (s1[i - 1] == s2[j - 1]) {
            lcs += s1[i - 1];
            i--;
            j--;
        } else if (dp[i - 1][j] >= dp[i][j - 1]) {
            i--;
        } else {
            j--;
        }
    }
    reverse(lcs.begin(), lcs.end());
    return lcs;
}

string shortestCommonSupersequence(string X, string Y, int m, int n) {
    string LCS = LongestCommonSubsequence(X, Y);
    string res = "";
    int i = 0;
    int j = 0;
    for (char ch : LCS) {
        while (X[i] != ch) {
            res += X[i];
            i++;
        }
        while (Y[j] != ch) {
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

/// Longest Common Subsequence Of 3 Strings

/// Time Complexity - O(m * n * o)
/// Space Complexity - O(m * n * o)
int LCSof3(string A, string B, string C) {
    int m = A.size();
    int n = B.size();
    int o = C.size();
    vector<vector<vector<int>>> dp(m + 1, vector<vector<int>>(n + 1, vector<int>(o + 1, 0)));
    for (int i = 1; i <= m; i++) {
        for (int j = 1; j <= n; j++) {
            for (int k = 1; k <= o; k++) {
                if (A[i - 1] == B[j - 1] && B[j - 1] == C[k - 1]) {
                    dp[i][j][k] = 1 + dp[i - 1][j - 1][k - 1];
                } else {
                    dp[i][j][k] = max(dp[i - 1][j][k], max(dp[i][j - 1][k], dp[i][j][k - 1]));
                }
            }
        }
    }
    return dp[m][n][o];
}

/// Longest Repeating Subsequence (Indices Must Not Overlap)

/// Time Complexity - O(n^2)
/// Space Complexity - O(n^2)
int Longest_Repeating_Subsequence(string str) {
    int n = str.size();
    vector<vector<int>> dp(n + 1, vector<int>(n + 1, 0));
    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= n; j++) {
            if (str[i - 1] == str[j - 1] && i != j) {
                dp[i][j] = dp[i - 1][j - 1] + 1;
            } else {
                dp[i][j] = max(dp[i][j - 1], dp[i - 1][j]);
            }
        }
    }
    return dp[n][n];
}

/// Extra Characters In A String

/// Time Complexity - O(n^3) including the substring hashing
/// Space Complexity - O(n + D) where D = dictionary size

/// Memoization
unordered_set<string> dict;
vector<int> memo;

int solveExtraChars(string& s, int i) {
    int n = s.size();

    if (i == n) {
        return 0;   // reached the end, no extra characters left to account for
    }

    if (memo[i] != -1) {
        return memo[i];   // already solved this subproblem before, reuse it
    }

    // Option 1: treat s[i] as an extra character, move forward by 1
    int best = 1 + solveExtraChars(s, i + 1);

    // Option 2: try every possible dictionary word STARTING at i
    for (int j = i + 1; j <= n; j++) {
        string sub = s.substr(i, j - i);
        if (dict.count(sub)) {
            best = min(best, solveExtraChars(s, j));
        }
    }

    return memo[i] = best;
}

int minExtraCharMemo(string s, vector<string>& dictionary) {
    dict = unordered_set<string>(dictionary.begin(), dictionary.end());
    memo.assign(s.size(), -1);
    return solveExtraChars(s, 0);
}

/// DP
int minExtraChar(string s, vector<string>& dictionary) {
    int n = s.size();
    unordered_set<string> dict(dictionary.begin(), dictionary.end());

    vector<int> dp(n + 1, 0);

    for (int i = 1; i <= n; i++) {
        dp[i] = dp[i-1] + 1;   // treat s[i-1] as an extra character

        for (int j = 0; j < i; j++) {
            string sub = s.substr(j, i - j);
            if (dict.count(sub)) {
                dp[i] = min(dp[i], dp[j]);
            }
        }
    }

    return dp[n];
}

/// Longest Repeating Sub-String (No Overlapping)

/// Time Complexity - O(n^2)
/// Space Complexity - O(n^2)

/// Recursive Solution
int findSuffix(int i, int j, string &s, vector<vector<int>> &memo) {
    if (j == s.length()) {
        return 0;
    }

    if (memo[i][j] != -1) {
        return memo[i][j];
    }

    if (s[i] == s[j]) {
        memo[i][j] = 1 + min(findSuffix(i + 1, j + 1, s, memo), j - i - 1);
    } else {
        memo[i][j] = 0;
    }

    return memo[i][j];
}

string longestSubstringMemo(string s) {
    int n = s.length();
    vector<vector<int>> memo(n, vector<int>(n, -1));

    // find length of non-overlapping
    // substrings for all pairs (i,j)
    for (int i = 0; i < n; i++) {
        for (int j = i + 1; j < n; j++) {
            findSuffix(i, j, s, memo);
        }
    }

    string ans = "";
    int ansLen = 0;

    for (int i = 0; i < n; i++) {
        for (int j = i + 1; j < n; j++) {
            if (memo[i][j] > ansLen) {
                ansLen = memo[i][j];
                ans = s.substr(i, ansLen);
            }
        }
    }

    return ansLen > 0 ? ans : "-1";
}

/// DP Solution
string longestSubstringDp(string str) {
    int n = str.length();
    vector<vector<int>> dp(n + 1, vector<int>(n + 1, 0));

    string ans = "";
    int ansLen = 0;

    for (int i = n-1; i >= 0; i--) {
        for (int j = n-1; j > i; j--) {
            if (str[i] == str[j]) {
                dp[i][j] = 1 + min(dp[i + 1][j + 1], j - i - 1);

                if (dp[i][j] >= ansLen) {
                    ansLen = dp[i][j];
                    ans = str.substr(i, ansLen);
                }
            }
        }
    }

    return ansLen > 0 ? ans : "-1";
}

/// Longest Harmonious Subsequence

/// Time Complexity - O(n)
/// Space Complexity - O(n)
int findLHS(vector<int>& arr) {
    int n = arr.size();
    int maxx = 0;
    unordered_map<int, int> mp;
    for (int i = 0; i < n; i++) {
        mp[arr[i]]++;
    }

    for (auto it : mp) {
        int x = it.first;
        if (mp.find(x + 1) != mp.end()) {
            maxx = max(maxx, it.second + mp[x + 1]);
        }
        if (mp.find(x - 1) != mp.end()) {
            maxx = max(maxx, it.second + mp[x - 1]);
        }
    }
    return maxx;
}

/// Count Times String 2 Appears As Subsequence In String 1

/// Time Complexity - O(n * m)
/// Space Complexity - O(n * m)
int countWays(const string& str1, const string& str2) {
    const int MOD = 1000000007;
    int n = str1.size();
    int m = str2.size();
    vector<vector<int>> dp(n + 1, vector<int>(m + 1, 0));
    for (int i = 0; i <= n; i++) {
        for (int j = 0; j <= m; j++) {
            if (j == 0) {
                dp[i][j] = 1;
            } else if (i == 0) {
                dp[i][j] = 0;
            } else if (str1[i - 1] == str2[j - 1]) {
                dp[i][j] = (dp[i - 1][j - 1] + dp[i - 1][j]) % MOD;
            } else {
                dp[i][j] = dp[i - 1][j];
            }
        }
    }
    return dp[n][m];
}

/// Count Of Substrings With At Most K Distinct Characters

/// Time Complexity - O(n)
/// Space Complexity - O(1)
int Count_Substring_At_Most_K(string str, int k) {
    vector<int> count_char(26, 0);
    int res = 0;
    int i = 0;
    int j = 0;
    while (i < str.size()) {
        if (count_char[str[i] - 97] == 0) {
            k--;
        }
        count_char[str[i] - 97]++;
        while (k < 0) {
            count_char[str[j] - 97]--;
            if (count_char[str[j] - 97] == 0) {
                k++;
            }
            j++;
        }
        res += (i - j + 1);
        i++;
    }
    return res;
}

/// Count Of Substrings With Exactly K Distinct Characters

/// Time Complexity - O(n)
/// Space Complexity - O(1)
int substrCount(string str, int k) {
    int first = Count_Substring_At_Most_K(str, k);
    int second = Count_Substring_At_Most_K(str, k - 1);
    return (first - second);
}

/// Longest Substring Of All Vowels In Order

/// Time Complexity - O(n)
/// Space Complexity - O(1)
int longestBeautifulSubstring(string str) {
    int n = str.size();
    int count = 1;
    int len = 1;
    int max_len = 0;
    for (int i = 1; i < n; i++) {
        if (str[i - 1] == str[i]) {
            len++;
        } else if (str[i - 1] < str[i]) {
            len++;
            count++;
        } else {
            count = 1;
            len = 1;
        }
        if (count == 5) {
            max_len = max(max_len, len);
        }
    }
    return max_len;
}

/// Count Vowel Substrings Of A String

/// Time Complexity - O(n)
/// Space Complexity - O(1)
int Count_Vowels_At_Most_Times(string str, int k) {
    unordered_set<char> vowel = {'a', 'e', 'i', 'o', 'u'};
    unordered_map<char, int> mp;

    int count = 0;
    int i = 0;

    for (int j = 0; j < str.size(); j++) {
        if (vowel.find(str[j]) == vowel.end()) {
            mp.clear();
            i = j + 1;
            continue;
        } else {
            mp[str[j]]++;
            while (i <= j && mp.size() > k) {
                mp[str[i]]--;
                if (mp[str[i]] == 0) {
                    mp.erase(str[i]);
                }
                i++;
            }
        }
        count += (j - i + 1);
    }
    return count;
}

int countVowelSubstrings(string word) {
    return (Count_Vowels_At_Most_Times(word, 5) - Count_Vowels_At_Most_Times(word, 4));
}

/// Longest Substring Without Repeating Characters

/// Time Complexity - O(n)
/// Space Complexity - O(min(n, 256))
int longestUniqueSubsttr(string str) {
    unordered_map<char, int> mp;
    int length = 0;
    int n = str.size();
    int start = 0;
    int end = 0;
    while (end < n) {
        if (mp.find(str[end]) == mp.end()) {
            mp[str[end]] = end;
        } else {
            start = max(start, mp[str[end]] + 1);
            mp[str[end]] = end;
        }
        length = max(length, end - start + 1);
        end++;
    }
    return length;
}

/// Longest Repeating Character Replacement

/// Time Complexity - O(n)
/// Space Complexity - O(26)
int characterReplacement(string str, int k) {
    int res = 0;
    int n = str.size();
    unordered_map<char, int> mp;

    int max_freq = 0;
    int j = 0;
    for (int i = 0; i < n; i++) {
        mp[str[i]]++;
        max_freq = max(max_freq, mp[str[i]]);
        while ((i - j + 1) - max_freq > k) {
            mp[str[j]]--;
            j++;
        }
        res = max(res, i - j + 1);
    }
    return res;
}

/// Smallest Window In A String Containing All Characters Of Another String

/// Time Complexity - O(n + m)
/// Space Complexity - O(256)
string minWindow(const string& s, const string& p) {
    int n = s.size();
    int m = p.size();
    if (m == 0 || n < m) {
        return ""; // use "-1" here if an older judge requires "-1"
    }

    // Fixed 256-slot balance table covers lowercase, uppercase, and ASCII symbols
    int need[256] = {0};
    for (int i = 0; i < m; i++) {
        unsigned char ch = p[i];
        need[ch]++;
    }

    int missing = m;      // total required character instances not yet covered
    int left = 0;
    int bestLen = n + 1;  // sentinel larger than any valid window length
    int bestStart = 0;

    for (int right = 0; right < n; right++) {
        unsigned char inChar = s[right];
        if (need[inChar] > 0) {
            missing--;    // satisfied one needed character
        }
        need[inChar]--;

        // Shrink as far as possible while every character of p stays covered
        while (missing == 0) {
            int curLen = right - left + 1;
            if (curLen < bestLen) { // strict '<' keeps the earliest window on ties
                bestLen = curLen;
                bestStart = left;
            }

            unsigned char outChar = s[left];
            need[outChar]++;
            if (need[outChar] > 0) {
                missing++; // dropped a needed character, not a surplus one
            }
            left++;
        }
    }

    return bestLen > n ? "" : s.substr(bestStart, bestLen);
}

/// Smallest Distinct Window Containing All Unique Characters Of The String Itself

/// Time Complexity - O(n)
/// Space Complexity - O(256)
string findSubString(string arr) {
    string output;
    int ans = INT_MAX;
    int n = arr.size();
    int count = 0;
    unordered_set<char> s;
    for (int i = 0; i < n; i++) {
        s.insert(arr[i]);
    }
    int unique = s.size();
    vector<int> temp(256, 0);
    int j = 0;
    for (int i = 0; i < n; i++) {
        temp[(unsigned char)arr[i]]++;
        if (temp[(unsigned char)arr[i]] == 1) {
            count++;
        }
        if (count == unique) {
            while (temp[(unsigned char)arr[j]] >= 2) {
                temp[(unsigned char)arr[j]]--;
                j++;
            }
            int size = i - j + 1;
            if (ans > size) {
                ans = size;
                output = arr.substr(j, size);
            }
        }
    }
    return output;
}

/// Verify Alien Dictionary

/// Time Complexity - O(n * maxLen)
/// Space Complexity - O(1)
bool Compare_Words(string& str1, string& str2, string& order) {
    int i = 0;
    // special case for prefix: str1 = app and str2 = apple
    while (i < str1.size() && i < str2.size() && str1[i] == str2[i]) {
        i++;
    }
    if (str1.size() == i) {
        return true;
    } else if (str2.size() == i) {
        return false;
    }
    return (order.find(str1[i]) < order.find(str2[i]));
}

bool isAlienSorted(vector<string>& words, string order) {
    int n = words.size();
    for (int i = 0; i < n-1; i++) {
        if (Compare_Words(words[i], words[i + 1], order) == false) {
            return false;
        }
    }
    return true;
}

/// Delete Columns To Make Sorted II

/// Time Complexity - O(n * m)
/// Space Complexity - O(n)
int minDeletionSize(vector<string>& strs) {
    int n = strs.size(), m = strs[0].size(), deletions = 0;
    vector<bool> decided(n - 1, false);              // decided[i] = true when strs[i] < strs[i + 1] is already settled by a kept column
    for (int c = 0; c < m; c++) {
        bool bad = false;
        for (int i = 0; i + 1 < n; i++) {
            if (!decided[i] && strs[i][c] > strs[i + 1][c]) { bad = true; break; }   // this column breaks an undecided pair
        }
        if (bad) { deletions++; continue; }          // delete this column
        for (int i = 0; i + 1 < n; i++)
            if (strs[i][c] < strs[i + 1][c]) decided[i] = true;   // this kept column settles the pair for good
    }
    return deletions;
}

/// Delete Columns To Make Sorted III

/// Time Complexity - O(m^2 * n)
/// Space Complexity - O(m)
int minDeletionSizeIII(vector<string>& strs) {
    int n = strs.size();
    int m = strs[0].size();

    vector<int> dp(m, 1);  // LIS on columns

    for (int i = 0; i < m; i++) {
        for (int j = 0; j < i; j++) {
            bool valid = true;
            for (int r = 0; r < n; r++) {
                if (strs[r][j] > strs[r][i]) {
                    valid = false;
                    break;
                }
            }

            if (valid) {
                dp[i] = max(dp[i], dp[j] + 1);
            }
        }
    }

    int maxKept = *max_element(dp.begin(), dp.end());
    return m - maxKept;
}

/// Vowels Of All Substrings

/// Time Complexity - O(n)
/// Space Complexity - O(1)
bool Check_Vowel(char ch) {
    if (ch == 'a' || ch == 'i' || ch == 'e' || ch == 'o' || ch == 'u') {
        return true;
    }
    return false;
}

long long countVowels(string word) {
    int n = word.size();
    long long ans = 0;
    for (int i = 0; i < n; i++) {
        if (Check_Vowel(word[i]) == true) {
            ans += 1ll * (n - i) * (i + 1);
        }
    }
    return ans;
}

/// Longest Binary Subsequence Less Than Or Equal To K

/// Time Complexity - O(n)
/// Space Complexity - O(1)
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

/// Longest Palindrome By Concatenating Two Letter Words

/// Time Complexity - O(n)
/// Space Complexity - O(n)
int longestPalindrome(vector<string>& words) {
    unordered_map<string, int> mp;
    int res = 0;

    for (auto str : words) {
        string cur = str;
        reverse(cur.begin(), cur.end());
        if (mp[cur] >= 1) {
            mp[cur]--;
            res += 4;
        } else {
            mp[str]++;
        }
    }

    for (auto it : mp) {
        if (it.second >= 1 && it.first[0] == it.first[1]) {
            res += 2;
            break;
        }
    }
    return res;
}

/// Push Dominoes

/// Time Complexity - O(n)
/// Space Complexity - O(n)
string pushDominoes(string str) {
    str = 'L' + str + 'R';
    int n = str.size();

    int p_idx = 0;

    for (int i = 1; i < n; i++) {
        if (str[i] == 'L') {
            if (str[p_idx] == 'L') {
                for (int j = p_idx+1; j < i; j++) {
                    str[j] = 'L';
                }
            } else if (str[p_idx] == 'R') {
                int left = p_idx + 1;
                int right = i - 1;
                while (left < right) {
                    str[left] = 'R';
                    str[right] = 'L';
                    left++;
                    right--;
                }
            }
            p_idx = i;
        } else if (str[i] == 'R') {
            if (str[p_idx] == 'R') {
                for (int j = p_idx+1; j < i; j++) {
                    str[j] = 'R';
                }
            }
            // else if(str[p_idx] == 'L')
            // { }
            p_idx = i;
        }
    }

    string res = "";
    for (int i = 1; i < n-1; i++) {
        res += str[i];
    }
    return res;
}

/// Decoded String At Index

/// Time Complexity - O(n)
/// Space Complexity - O(1)
string decodeAtIndex(string str, int k) {
    long long int size = 0;
    int n = str.size();

    for (int i = 0; i < n; i++) {
        if (str[i] >= '0' && str[i] <= '9') {
            size = size * (str[i] - '0');
        } else {
            size++;
        }
    }

    string res = "";
    for (int i = n-1; i >= 0; i--) {
        k = k % size;
        if (k == 0 && (str[i] >= 'a' && str[i] <= 'z')) {
            res += str[i];
            return res;
        }
        if (str[i] >= '0' && str[i] <= '9') {
            size = size / (str[i] - '0');
        } else {
            size--;
        }
    }
    return res;
}

/// Transform One String To Another Using Minimum Number Of Operations

/// Time Complexity - O(n)
/// Space Complexity - O(1)
int transform(string A, string B) {
    if (A.size() != B.size()) {
        return -1;
    }

    unordered_map<char, int> mp;

    for (int i = 0; i < A.size(); i++) {
        mp[A[i]]++;
    }
    for (int i = 0; i < B.size(); i++) {
        mp[B[i]]--;
    }

    for (auto it : mp) {
        if (it.second != 0) {
            return -1;
        }
    }

    int i = A.size() - 1;
    int j = B.size() - 1;
    int res = 0;
    while (i >= 0 && j >= 0) {
        while (i >= 0 && A[i] != B[j]) {
            res++;
            i--;
        }
        i--;
        j--;
    }
    return res;
}

/// Colorful Strings

/// Time Complexity - O(L^2) where L = n - (r + g + b)
/// Space Complexity - O(n)
int possibleStrings(int n, int r, int b, int g) {
    long long sum = 0;
    vector<long long> fact(n + 1);
    fact[0] = 1;
    for (int i = 1; i <= n; i++) {
        fact[i] = fact[i - 1] * i;
    }
    int left = n - (r + g + b);
    for (int i = 0; i <= left; i++) {
        for (int j = 0; j <= left - i; j++) {
            int k = left - (i + j);
            long long temp = fact[i + r] * fact[j + b] * fact[k + g];
            sum = sum + (fact[n] / temp);
        }
    }
    return sum;
}

/// String Concatenation Problem 

/// Time Complexity - O((n - W * w) * W * w) where W = number of words, w = word length
/// Space Complexity - O(W * w)
vector<int> Find_Substring(const string& str, const vector<string>& word) {
    int size_word = word[0].size();
    int word_count = word.size();
    int total_char = size_word * word_count;

    vector<int> res;

    if (total_char > str.size()) {
        return res;
    }

    unordered_map<string, int> mp;
    for (int i = 0; i < word_count; i++) {
        mp[word[i]]++;
    }

    int len = str.size() - total_char;
    for (int i = 0; i <= len; i++) {
        unordered_map<string, int> seen;
        int k = 0;
        for (; k < word_count; k++) {
            string temp_word = str.substr(i + k * size_word, size_word);
            auto it = mp.find(temp_word);
            if (it == mp.end() || ++seen[temp_word] > it->second) {
                break;
            }
        }
        if (k == word_count) {
            res.push_back(i);
        }
    }
    return res;
}

/// Design A Food Rating System

/// Time Complexity - constructor O(n * logn), changeRating O(logn), highestRated O(1)
/// Space Complexity - O(n)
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
    private:
    unordered_map<string, set<pair<int, string>, CompareValues>> cuisineMap;
    unordered_map<string, pair<int, string>> foodMap;

    public:
    FoodRatings(vector<string>& foods, vector<string>& cuisines, vector<int>& ratings)
    {
        for(int i=0; i<foods.size(); i++)
        {
            string food = foods[i];
            string cuisine = cuisines[i];
            int rating = ratings[i];

            cuisineMap[cuisine].insert({rating, food});
            foodMap[food] = {rating, cuisine};
        }
    }

    void changeRating(string food, int newRating)
    {
        string cuisine = foodMap[food].second;
        int currentRating = foodMap[food].first;

        foodMap[food].first = newRating;

        // Update the rating in the cuisineMap
        auto& cuisineSet = cuisineMap[cuisine];
         cuisineMap[cuisine].erase({currentRating, food});
         cuisineMap[cuisine].insert({newRating, food});  
    }

    string highestRated(string cuisine)
    {
        return cuisineMap[cuisine].begin()->second;
    }
};

/// Word Subsets

/// Time Complexity - O(L1 + L2 + 26 * (n1 + n2)) where L = total characters of each word list
/// Space Complexity - O(26)
vector<int> giveMeFreq(const string& word) {
    vector<int> freq(26, 0);
    for (int i = 0; i < word.size(); i++) {
        freq[word[i] - 'a']++;
    }
    return freq;
}

vector<string> wordSubsets(vector<string>& words1, vector<string>& words2) {
    vector<string> ans;
    vector<int> max_Freq_w2(26, 0);

    for (const auto& x : words2) {
        vector<int> freq = giveMeFreq(x);
        for (int i = 0; i < 26; i++) {
            max_Freq_w2[i] = max(freq[i], max_Freq_w2[i]);
        }
    }

    for (const auto& x : words1) {
        vector<int> freq = giveMeFreq(x);
        bool flag = true;
        for (int i = 0; i < 26; i++) {
            if (freq[i] < max_Freq_w2[i]) {
                flag = false;
                break;
            }
        }
        if (flag == true) {
            ans.push_back(x);
        }
    }
    return ans;
}

/// Longest Substring With At Least K Repeating Characters

/// Time Complexity - O(26 * n)
/// Space Complexity - O(26) recursion stack
int longestKRepeatingHelper(const string& s, int l, int r, int k) {
    if (r - l < k) {
        return 0;
    }
    int cnt[26] = {0};
    for (int i = l; i < r; i++) {
        cnt[s[i] - 'a']++;
    }

    bool split = false;
    int start = l;
    int best = 0;
    for (int i = l; i < r; i++) {
        if (cnt[s[i] - 'a'] < k) {   // this character can never be part of the answer
            split = true;
            best = max(best, longestKRepeatingHelper(s, start, i, k));
            start = i + 1;
        }
    }
    if (!split) {
        return r - l;
    }
    return max(best, longestKRepeatingHelper(s, start, r, k));
}

int longestSubstringKRepeatingCharacter(string str, int k) {
    if (k <= 1) {
        return str.size();
    }
    return longestKRepeatingHelper(str, 0, str.size(), k);
}

/// Count Palindromic Sub-Strings

/// Time Complexity - O(n^2)
/// Space Complexity - O(n^2)
int count_palindromic_sub_strings(string str) {
    int count = 0;
    int n = str.size();
    vector<vector<int>> dp(n, vector<int>(n, 0));
    int k = n;
    for (int g = 0; g < n; g++) {
        int j = g;
        for (int i = 0; i < k; i++) {
            if (i == j) {
                dp[i][j] = 1;
            } else if (j - i == 1) {
                if (str[i] == str[j]) {
                    dp[i][j] = 1;
                }
            } else {
                if (str[i] == str[j]) {
                    dp[i][j] = dp[i + 1][j - 1]; // mid part
                } else {
                    dp[i][j] = 0;
                }
            }
            if (dp[i][j] == 1) {
                count++;
            }
            j++;
        }
        k--;
    }
    return count;
}

/// Count Palindromic Sub-Sequences

/// Time Complexity - O(n^2)
/// Space Complexity - O(n^2)
long long countPS(string s) {
    int n = s.size();
    vector<vector<long long>> dp(n, vector<long long>(n, 0));

    for (int i = 0; i < n; i++) {
        dp[i][i] = 1;
    }

    for (int gap = 1; gap < n; gap++) {
        for (int i = 0, j = gap; j < n; i++, j++) {
            if (s[i] == s[j]) {
                dp[i][j] = dp[i+1][j] + dp[i][j-1] + 1;
            } else {
                dp[i][j] = dp[i+1][j] + dp[i][j-1] - dp[i+1][j-1];
            }
        }
    }

    return dp[0][n-1];
}

/// Count Distinct Palindromic Sub-Sequences

/// Time Complexity - O(n^2)
/// Space Complexity - O(n^2)
int count_palindromic_subsequence(string str) {
    const long long MOD = 1000000007;
    int n = str.size();
    if (n == 0) {
        return 0;
    }

    vector<int> prev(n, -1);
    unordered_map<char, int> mp;
    for (int i = 0; i < n; i++) {
        if (mp.find(str[i]) != mp.end()) {
            prev[i] = mp[str[i]];
        }
        mp[str[i]] = i;
    }

    mp.clear();
    vector<int> nxt(n, n);
    for (int i = n - 1; i >= 0; i--) {
        if (mp.find(str[i]) != mp.end()) {
            nxt[i] = mp[str[i]];
        }
        mp[str[i]] = i;
    }

    vector<vector<long long>> dp(n, vector<long long>(n, 0));

    for (int g = 0; g < n; g++) {
        for (int i = 0, j = g; j < n; i++, j++) {
            if (i == j) {
                dp[i][j] = 1;
            } else if (j - i == 1) {
                dp[i][j] = 2;
            } else if (str[i] != str[j]) {
                // prefix + suffix - mid part
                dp[i][j] = (dp[i][j - 1] + dp[i + 1][j] - dp[i + 1][j - 1] + MOD) % MOD;
            } else {
                int prev_idx = prev[j];
                int nxt_idx = nxt[i];
                if (prev_idx == nxt_idx) {          // exactly 1 same character in the middle
                    dp[i][j] = (2 * dp[i + 1][j - 1] + 1) % MOD;
                } else if (nxt_idx > prev_idx) {    // no same character in the middle
                    dp[i][j] = (2 * dp[i + 1][j - 1] + 2) % MOD;
                } else {                            // 2 or more same characters in the middle
                    dp[i][j] = (2 * dp[i + 1][j - 1] - dp[nxt_idx + 1][prev_idx - 1] + MOD) % MOD;
                }
            }
        }
    }
    return dp[0][n - 1];
}

/// Longest Substring That Can Be Converted Into A Palindrome By Rearranging Its Characters

/// Time Complexity - O(26 * n)
/// Space Complexity - O(n)
int longestSubstringPalindrome(string str, int n) {
    int res = 0;
    int mask = 0;

    unordered_map<int, int> index;
    index[mask] = -1;

    for (int i = 0; i < n; i++) {
        int temp = str[i] - 'a';
        mask = mask ^ (1 << temp);

        if (index.find(mask) != index.end()) {
            res = max(res, i - index[mask]);
        } else {
            index[mask] = i;
        }

        for (int j = 0; j < 26; j++) {
            int temp_mask = mask ^ (1 << j);
            if (index.find(temp_mask) != index.end()) {
                res = max(res, i - index[temp_mask]);
            }
        }
    }
    return res;
}

/// Longest Balanced Substring II

/// Time Complexity - O(n)
/// Space Complexity - O(n)
int solveTwoChars(const string& s, char c1, char c2);
int solveThreeChars(const string& s);

int longestBalancedSubstring(string s) {
    int maxLen = 0;
    int n = s.length();

    // Case 1: Single character runs
    for (int i = 0; i < n; ) {
        int j = i;
        while (j < n && s[j] == s[i]) {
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

int solveTwoChars(const string &s, char c1, char c2) {
    int maxLen = 0;
    unordered_map<int, int> mp;
    mp[0] = -1;

    int diff = 0;

    for (int i = 0; i < s.length(); i++) {
        char ch = s[i];

        if (ch == c1) diff++;
        else if (ch == c2) diff--;
        else {
            mp.clear();
            mp[0] = i;
            diff = 0;
            continue;
        }

        if (mp.count(diff)) {
            maxLen = max(maxLen, i - mp[diff]);
        } else {
            mp[diff] = i;
        }
    }

    return maxLen;
}

int solveThreeChars(const string &s) {
    int maxLen = 0;
    unordered_map<string, int> mp;
    mp["0,0"] = -1;

    vector<int> count(3, 0); // a, b, c

    for (int i = 0; i < s.length(); i++) {
        count[s[i] - 'a']++;

        int diffB = count[1] - count[0];
        int diffC = count[2] - count[0];

        string key = to_string(diffB) + "," + to_string(diffC);

        if (mp.count(key)) {
            maxLen = max(maxLen, i - mp[key]);
        } else {
            mp[key] = i;
        }
    }

    return maxLen;
}

/// Palindrome Pairs

/// Time Complexity - O(n * L^2) where n = words, L = max word length
/// Space Complexity - O(n * L)
bool Is_Palindrome(const string& s, int l, int r) {  // is s[l .. r - 1] a palindrome
    r--;
    while (l < r) {
        if (s[l] != s[r]) return false;
        l++; r--;
    }
    return true;
}

vector<vector<int>> palindromePairs(vector<string>& words) {
    unordered_map<string,int> index;                 // word -> its index
    for (int i = 0; i < (int)words.size(); i++) index[words[i]] = i;

    vector<vector<int>> ans;
    for (int i = 0; i < (int)words.size(); i++) {
        string& w = words[i];
        int len = w.size();
        for (int cut = 0; cut <= len; cut++) {       // w = prefix (w[0 .. cut - 1]) + suffix (w[cut .. len - 1])
            if (Is_Palindrome(w, 0, cut)) {          // prefix is a palindrome: reverse(suffix) + w is a palindrome
                string rev = w.substr(cut);
                reverse(rev.begin(), rev.end());
                auto it = index.find(rev);
                if (it != index.end() && it->second != i) ans.push_back({it->second, i});
            }
            if (cut < len && Is_Palindrome(w, cut, len)) {   // suffix is a palindrome: w + reverse(prefix) is a palindrome (cut < len avoids a double count)
                string rev = w.substr(0, cut);
                reverse(rev.begin(), rev.end());
                auto it = index.find(rev);
                if (it != index.end() && it->second != i) ans.push_back({i, it->second});
            }
        }
    }
    return ans;
}

/// Longest Duplicate Substring

/// Time Complexity - O(n^2)
/// Space Complexity - O(n^2)
string longestDupSubstring_2D(string s) {
    int n = s.size(), bestLen = 0, bestEnd = 0;
    vector<vector<int>> dp(n + 1, vector<int>(n + 1, 0));    // dp[i][j] = longest common suffix of s[0 .. i - 1] and s[0 .. j - 1]
    for (int i = 1; i <= n; i++) {
        for (int j = i + 1; j <= n; j++) {                   // j > i, so the two substrings end at different places
            if (s[i - 1] == s[j - 1]) {
                dp[i][j] = dp[i - 1][j - 1] + 1;
                if (dp[i][j] > bestLen) { bestLen = dp[i][j]; bestEnd = j; }   // the substring ends at position j
            }
        }
    }
    return s.substr(bestEnd - bestLen, bestLen);
}

/// Time Complexity - O(n^2)
/// Space Complexity - O(n)
string longestDupSubstring_PrevCurr(string s) {
    int n = s.size(), bestLen = 0, bestEnd = 0;
    vector<int> prev(n + 1, 0);                      // row i - 1
    for (int i = 1; i <= n; i++) {
        vector<int> curr(n + 1, 0);                  // row i (all zeros to start)
        for (int j = i + 1; j <= n; j++) {
            if (s[i - 1] == s[j - 1]) {
                curr[j] = prev[j - 1] + 1;           // dp[i][j] = dp[i - 1][j - 1] + 1
                if (curr[j] > bestLen) { bestLen = curr[j]; bestEnd = j; }
            }                                        // no match: curr[j] stays 0
        }
        prev = curr;                                 // row i becomes the previous row for row i + 1
    }
    return s.substr(bestEnd - bestLen, bestLen);
}

string longestDupSubstring_1D(string s) {
    int n = s.size(), bestLen = 0, bestEnd = 0;
    vector<int> dp(n + 1, 0);
    for (int i = 1; i <= n; i++) {
        for (int j = n; j > i; j--) {                // right to left, so dp[j - 1] is still the old row
            if (s[i - 1] == s[j - 1]) {
                dp[j] = dp[j - 1] + 1;
                if (dp[j] > bestLen) { bestLen = dp[j]; bestEnd = j; }
            } else {
                dp[j] = 0;                           // must reset, the old value is still here
            }
        }
    }
    return s.substr(bestEnd - bestLen, bestLen);
}

/// Count Number Of Distinct Subsequences

/// Time Complexity - O(n)
/// Space Complexity - O(n)
int distinctSubsequences(string str) {
    const int MOD = 1000000007;
    int n = str.size();
    unordered_map<char, int> mp;
    vector<int> dp(n + 1, 0);
    dp[0] = 1;
    for (int i = 1; i <= n; i++) {
        dp[i] = (2LL * dp[i - 1]) % MOD;
        if (mp.find(str[i - 1]) != mp.end()) {
            int j = mp[str[i - 1]];
            dp[i] = (dp[i] - dp[j - 1] + MOD) % MOD;
        }
        mp[str[i - 1]] = i;
    }
    return dp[n];
}

/// Count Number Of Distinct Substrings

/// Time Complexity - O(n^2)
/// Space Complexity - O(n^2)
class TrieNode {
public:
    TrieNode* child[26];
    bool isTerminal;

    TrieNode() {
        isTerminal = false;
        for (int i = 0; i < 26; i++) {
            child[i] = NULL;
        }
    }

    ~TrieNode() {
        for (int i = 0; i < 26; i++) {
            delete child[i];
        }
    }
};

int countDistinctSubstring(string str) {
    TrieNode* mainroot = new TrieNode();
    int n = str.size();
    int count = 0;
    for (int i = 0; i < n; i++) {
        TrieNode* root = mainroot;
        for (int j = i; j < n; j++) {
            if (root->child[str[j] - 97] == NULL) {
                count++;
                root->child[str[j] - 97] = new TrieNode();
            }
            root = root->child[str[j] - 97];
        }
    }
    delete mainroot;
    return count + 1;
}

/// Count Special Palindromes In A String

/// Time Complexity - O(n)
/// Space Complexity - O(n)
long long CountSpecialPalindrome(string str) {
    long long result = 0;
    vector<long long> sameChar(str.size(), 0);

    int i = 0;
    while (i < str.size()) {
        long long sameCharCount = 1;
        int j = i + 1;
        while (j < str.size() && str[i] == str[j]) {
            sameCharCount++;
            j++;
        }
        result += (sameCharCount * (sameCharCount + 1) / 2);
        sameChar[i] = sameCharCount;
        i = j;
    }

    for (int i = 1; i < str.size(); i++) {
        if (str[i] == str[i - 1]) {
            sameChar[i] = sameChar[i - 1];
        }

        if (i > 0 && i < (str.size() - 1) && (str[i - 1] == str[i + 1] && str[i] != str[i - 1])) {
            result += min(sameChar[i - 1], sameChar[i + 1]);
        }
    }

    return result - str.size();
}

/// Minimum Number Of Moves To Make Palindrome

/// Time Complexity - O(n^2)
/// Space Complexity - O(n) for the working copy
int minMovesToMakePalindrome(string s) {
    int moves = 0;
    int left = 0, right = s.size() - 1;

    while (left < right) {
        if (s[left] == s[right]) {
            left++;
            right--;
            continue;
        }

        int k = right;
        while (k > left && s[k] != s[left]) {
            k--;
        }

        if (k == left) {
            // No match found -- nudge this character one step right and retry
            swap(s[left], s[left + 1]);
            moves++;
        } else {
            // Bring s[k] to position 'right' via adjacent swaps
            moves += (right - k);
            for (int i = k; i < right; i++) {
                swap(s[i], s[i+1]);
            }
            left++;
            right--;
        }
    }

    return moves;
}

/// Match Specific Pattern

/// Time Complexity - O(n * L) where n = words, L = word length
/// Space Complexity - O(L)
string Encode_The_String(const string& str) {
    unordered_map<char, int> mp;
    string res = "";
    int n = str.size();
    int j = 1;
    for (int i = 0; i < n; i++) {
        if (mp.find(str[i]) == mp.end()) {
            mp[str[i]] = j;
            j++;
        }
        res = res + to_string(mp[str[i]]) + ",";
    }
    return res;
}

vector<string> findMatchedWords(const vector<string>& dict, const string& patt) {
    vector<string> output;
    string hash = Encode_The_String(patt);
    for (int i = 0; i < dict.size(); i++) {
        if (dict[i].size() == patt.size() && Encode_The_String(dict[i]) == hash) {
            output.push_back(dict[i]);
        }
    }
    return output;
}

/// Maximum Product Of Word Lengths

/// Time Complexity - O(L + n^2) where L = total characters of all words
/// Space Complexity - O(n)
int maxProduct(vector<string>& words) {
    int n = words.size();
    vector<int> arr(n, 0);
    int ans = 0;

    for (int i = 0; i < n; i++) {
        for (int j = 0; j < words[i].size(); j++) {
            arr[i] |= (1<<(words[i][j] - 'a'));
        }
    }

    for (int i = 0; i < n; i++) {
        for (int j = i+1; j < n; j++) {
            if ((arr[i] & arr[j]) == 0) {
                int num1 =  words[i].size();
                int num2 =  words[j].size();
                ans = max(ans, num1 * num2);
            }
        }
    }
    return ans;
}

/// Additive Sequence

/// Time Complexity - O(n^3)
/// Space Complexity - O(n)
string addStrings(const string& a, const string& b) {
    string res = "";
    int i = a.size() - 1;
    int j = b.size() - 1;
    int carry = 0;
    while (i >= 0 || j >= 0 || carry > 0) {
        int sum = carry;
        if (i >= 0) sum += a[i--] - '0';
        if (j >= 0) sum += b[j--] - '0';
        res += char('0' + sum % 10);
        carry = sum / 10;
    }
    reverse(res.begin(), res.end());
    return res;
}

bool isAdditiveSequence(string str) {
    int n = str.size();
    for (int i = 1; i <= n / 2; i++) {
        if (str[0] == '0' && i > 1) {
            break;
        }
        for (int j = 1; max(i, j) <= n - i - j; j++) {
            if (str[i] == '0' && j > 1) {
                continue;
            }
            string a = str.substr(0, i);
            string b = str.substr(i, j);
            int pos = i + j;
            bool ok = true;
            while (pos < n) {
                string c = addStrings(a, b);
                if (str.compare(pos, c.size(), c) != 0) {
                    ok = false;
                    break;
                }
                pos += c.size();
                a = b;
                b = c;
            }
            if (ok && pos == n) {
                return true;
            }
        }
    }
    return false;
}

/// Short Encoding Of Words

/// Time Complexity - O(L) where L = total characters of all words
/// Space Complexity - O(L)
int ans = 0;
void insertInTrie(TrieNode* root, string& word) {
    TrieNode* crawler = root;
    for (int i = word.size()-1; i >= 0; i--) {
        int idx = word[i] - 'a';
        if (crawler->child[idx] == NULL) {
            crawler->child[idx] = new TrieNode();
        }
        crawler = crawler->child[idx];
    }
}

void SearchEncodedString(TrieNode* root, int depth) {
    bool isLeaf = true;
    for (int i = 0; i < 26; i++) {
        if (root->child[i] != NULL) {
            isLeaf = false;
            SearchEncodedString(root->child[i], depth + 1);
        }
    }

    if (isLeaf == true) {
        ans += depth + 1;
    }
}

int minimumLengthEncoding(vector<string>& words) {
    ans = 0;

    // create root
    TrieNode* root = new TrieNode();

    // insert all words of array in reverse fashion
    for (string& word : words) {
        insertInTrie(root, word);
    }

    // dfs call and consider deapth of only lead
    SearchEncodedString(root, 0);

    delete root;
    return ans;
}

/// Concatenated Words

/// Time Complexity - O(W * L^3) where W = words, L = max word length
/// Space Complexity - O(W * L)
bool Find_Concatenated_Word(unordered_set<string>& dict, const string& str) {
    int n = str.size();
    if (n == 0) {
        return false;
    }
    vector<bool> dp(n + 1, false);   // dp[i] = prefix of length i can be split into dictionary words
    dp[0] = true;
    for (int i = 1; i <= n; i++) {
        for (int j = 0; j < i; j++) {
            if (dp[j] && dict.find(str.substr(j, i - j)) != dict.end()) {
                dp[i] = true;
                break;
            }
        }
    }
    return dp[n];
}

vector<string> findAllConcatenatedWordsInADict(vector<string>& arr) {
    unordered_set<string> dict;
    for (int i = 0; i < arr.size(); i++) {
        dict.insert(arr[i]);
    }
    vector<string> res;
    for (int i = 0; i < arr.size(); i++) {
        dict.erase(arr[i]);
        if (Find_Concatenated_Word(dict, arr[i]) == true) {
            res.push_back(arr[i]);
        }
        dict.insert(arr[i]);
    }
    return res;
}

/// Length Of The Longest Valid Substring

/// Time Complexity - O(n * L^2) where L = 10 (max forbidden length)
/// Space Complexity - O(F * L) where F = forbidden words
int longestValidSubstring(string word, vector<string>& forbidden) {
    unordered_set<string> st(forbidden.begin(), forbidden.end());

    int len = 0;
    int si = 0;

    for (int ei = 0; ei < word.size(); ei++) {
        for (int i = ei; i >= si && i > ei - 10; i--) {
            string temp = word.substr(i, ei - i + 1);
            if (st.find(temp) != st.end()) {
                si = i + 1;
                break;
            }
        }
        len = max(len, ei - si + 1);
    }
    return len;
}

/// Move Pieces To Obtain A String

/// Time Complexity - O(n)
/// Space Complexity - O(1)
bool canChange(string start, string target) {
    int indexS = 0;
    int indexT = 0;
    while (indexS < start.size() || indexT < target.size()) {
        while (indexS < start.size() && start[indexS] == '_') {
            indexS++;
        }
        while (indexT < target.size() && target[indexT] == '_') {
            indexT++;
        }
        if (indexS == start.size() && indexT == target.size()) {
            return true;
        }
        if (start[indexS] != target[indexT]) {
            return false;
        }
        if (target[indexT] == 'L' && indexS < indexT) {
            return false;
        }
        if (target[indexT] == 'R' && indexS > indexT) {
            return false;
        }
        indexS++;
        indexT++;
    }
    return true;
}

/// Largest Number In K Swaps

/// Time Complexity - O(n^k)
/// Space Complexity - O(n) recursion stack
void findMaximumNum_Helper(string& str, int n, int k, int i, string& ans) {
    if (k == 0 || i == n) {
        return;
    }
    char maxch = str[i];
    for (int j = i+1; j < n; j++) {
        if (str[j] > maxch) {
            maxch = str[j];
        }
    }
    if (maxch != str[i]) {
        k--;
    }
    for (int j = n-1; j >= i; j--) {
        if (str[j] == maxch) {
            swap(str[i], str[j]);
            if (str > ans) {
                ans = str;
            }
            findMaximumNum_Helper(str, n, k, i + 1, ans);
            swap(str[j], str[i]);
        }
    }
}

/// Maximize The Confusion Of An Exam

/// Time Complexity - O(n)
/// Space Complexity - O(1)
int maxConsecutiveAnswers(string str, int k) {
    int max_res = 0;
    int count = 0;
    int si = 0;
    int n = str.size();
    for (int ei = 0; ei < n; ei++) {
        if (str[ei] == 'F') {
            count++;
        }
        while (count > k) {
            if (str[si] == 'F') {
                count--;
            }
            si++;
        }
        max_res = max(max_res, ei - si + 1);
    }

    si = 0;
    count = 0;

    for (int ei = 0; ei < n; ei++) {
        if (str[ei] == 'T') {
            count++;
        }
        while (count > k) {
            if (str[si] == 'T') {
                count--;
            }
            si++;
        }
        max_res = max(max_res, ei - si + 1);
    }
    return max_res;
}

/// Maximize Number Of Subsequences In A String

/// Time Complexity - O(n)
/// Space Complexity - O(n)
long long maximumSubsequenceCount(const string& text, const string& pat) {
    int n = text.size();
    long long cnt0 = 0;
    long long cnt1 = 0;
    long long base = 0;

    for (int i = 0; i < n; i++) {
        if (text[i] == pat[1]) {
            base += cnt0; // must come BEFORE cnt0++ for the pat[0] == pat[1] case
            cnt1++;
        }
        if (text[i] == pat[0]) {
            cnt0++;
        }
    }

    return base + max(cnt0, cnt1);
}

/// Take K Characters From Each Character Present In String

/// Time Complexity - O(n)
/// Space Complexity - O(1)
int takeCharacters(string str, int k) {
    int countA = 0;
    int countB = 0;
    int countC = 0;
    for (int i = 0; i < str.size(); i++) {
        if (str[i] == 'a') {
            countA++;
        } else if (str[i] == 'b') {
            countB++;
        } else {
            countC++;
        }
    }

    if (countA < k || countB < k || countC < k) {
        return -1;
    }

    int ei = 0;
    int si = 0;
    int notDeletedWindowSize = 0;
    while (ei < str.size()) {
        if (str[ei] == 'a') {
            countA--;
        } else if (str[ei] == 'b') {
            countB--;
        } else {
            countC--;
        }

        while (si <= ei && (countA < k || countB < k || countC < k)) {
            if (str[si] == 'a') {
                countA++;
            } else if (str[si] == 'b') {
                countB++;
            } else {
                countC++;
            }
            si++;
        }
        notDeletedWindowSize = max(notDeletedWindowSize, ei - si + 1);
        ei++;
    }
    return str.size() - notDeletedWindowSize;
}

/// Can Make Palindrome From Substring

/// Time Complexity - O(26 * (n + q))
/// Space Complexity - O(26 * n)
vector<bool> canMakePaliQueries(string s, vector<vector<int>>& queries) {
    int n = s.size();

    // prefix[i][j] = count of char ('a' + j) in s[0..i-1]
    vector<vector<int>> prefix(n + 1, vector<int>(26, 0));

    for (int i = 0; i < n; i++) {
        prefix[i + 1] = prefix[i];          // copy previous counts
        prefix[i + 1][s[i] - 'a']++;         // increment current char
    }

    vector<bool> result;

    for (auto &q : queries) {
        int left = q[0];
        int right = q[1];
        int k = q[2];

        int oddCount = 0;

        // Count characters with odd frequency in range [left, right]
        for (int j = 0; j < 26; j++) {
            int cnt = prefix[right + 1][j] - prefix[left][j];
            if (cnt % 2 != 0) oddCount++;
        }

        // Each replacement can fix 2 odd counts
        result.push_back(oddCount / 2 <= k);
    }

    return result;
}

/// Number Of Subsequences Of Type a^i b^j c^k

/// Time Complexity - O(n)
/// Space Complexity - O(1)
int fun(string str) {
    const int MOD = 1000000007;
    int enda = 0;
    int endb = 0;
    int endc = 0;
    int n = str.size();
    for (int i = 0; i < n; i++) {
        if (str[i] == 'a') {
            enda = (2LL * enda + 1) % MOD;
        } else if (str[i] == 'b') {
            endb = (2LL * endb + enda) % MOD;
        } else if (str[i] == 'c') {
            endc = (2LL * endc + endb) % MOD;
        }
    }
    return endc;
}

/// Find The Rank Of The Word Among All Its Permutations

/// Time Complexity - O(n^2)
/// Space Complexity - O(n)
long long Find_Factorial(int n) {
    if (n == 1 || n == 0) {
        return 1;
    }
    return n * Find_Factorial(n - 1);
}

int Get_Small_Characters(string& str, int i) {
    int count = 0;
    for (int j = i+1; j < str.size(); j++) {
        if (str[i] > str[j]) {
            count++;
        }
    }
    return count;
}

long long findRank(string str) {
    long long ans = 1;
    int n = str.size();
    long long empty = Find_Factorial(n);
    for (int i = 0; i < n; i++) {
        long long count = Get_Small_Characters(str, i);
        empty = empty / (n - i);
        ans = ans + (empty * count);
    }
    return ans;
}

/// Number Of Matching Subsequences

/// Time Complexity - O(n + L * logn) where L = total characters of all words
/// Space Complexity - O(n)
int numMatchingSubseq(string str, vector<string>& words) {
    unordered_map<char, vector<int>> mp;
    for (int i = 0; i < str.size(); i++) {
        mp[str[i]].push_back(i);
    }

    int ans = 0;
    for (int i = 0; i < words.size(); i++) {
        bool flag = true;
        int idx = -1;
        for (int j = 0; j < words[i].size(); j++) {
            auto it = upper_bound(mp[words[i][j]].begin(), mp[words[i][j]].end(), idx);
            if (it == mp[words[i][j]].end()) {
                flag = false;
                break;
            } else {
                idx = *it;
            }
        }
        if (flag == true) {
            ans++;
        }
    }
    return ans;
}

/// Maximum Score From Removing Substrings

/// Time Complexity - O(n)
/// Space Complexity - O(n)
int Get_Maximum_Score(char ch1, char ch2, string& temp, string& str, int cost) {
    int ans = 0;
    int n = str.size();
    for (int i = 0; i < n; i++) {
        if (temp == "") {
            temp.push_back(str[i]);
        } else {
            if (temp.back() == ch1 && str[i] == ch2) {
                ans += cost;
                temp.pop_back();
            } else {
                temp.push_back(str[i]);
            }
        }
    }
    return ans;
}

int maximumGain(string str, int x, int y) {
    string temp1 = "";
    string temp2 = "";
    int res = 0;
    if (x < y) {
        res += Get_Maximum_Score('b', 'a', temp1, str, y);
        res += Get_Maximum_Score('a', 'b', temp2, temp1, x);
    } else {
        res += Get_Maximum_Score('a', 'b', temp1, str, x);
        res += Get_Maximum_Score('b', 'a', temp2, temp1, y);
    }
    return res;
}

/// Minimum Deletions To Make String K-Special

/// Time Complexity - O(n + 26^2)
/// Space Complexity - O(26)
int minimumDeletions(string word, int k) {
    // Count frequencies of each character
    unordered_map<char, int> countMap;
    for (char c : word) {
        countMap[c]++;
    }

    // Extract just the frequencies
    vector<int> freqs;
    for (auto& pair : countMap) {
        freqs.push_back(pair.second);
    }

    int min_deletions = INT_MAX;

    // Assume 'x' is the minimum frequency in our final string
    for (int x : freqs) {
        int current_deletions = 0;

        for (int y : freqs) {
            if (y < x) {
                // Delete entirely
                current_deletions += y;
            } else if (y > x + k) {
                // Trim down to the maximum allowed (x + k)
                current_deletions += y - (x + k);
            }
        }

        // Keep track of the lowest deletions needed
        min_deletions = min(min_deletions, current_deletions);
    }

    return min_deletions;
}

/// Find The K-th Character In String Game II

/// Time Complexity - O(log^2 k)
/// Space Complexity - O(logk) recursion stack
char kthCharacter(long long k, vector<int>& operations) {
    // Base case
    if (k == 1) {
        return 'a';
    }

    long long len = 1;
    int opType = 0;
    long long newK = k;

    // Find which operation block contains k
    for (int i = 0; i < operations.size(); i++) {
        len *= 2;

        if (len >= k) {
            opType = operations[i];
            newK = k - len / 2;
            break;
        }
    }

    // Recursive call
    char res = kthCharacter(newK, operations);

    // Apply operation
    if (opType == 0) {
        return res;
    }

    // Shift character by 1
    return char('a' + (res - 'a' + 1) % 26);
}

/// Find Longest Special Substring That Occurs Thrice

/// Time Complexity - O(26 * n)
/// Space Complexity - O(26 * n)
int maximumLength(string str) {
    vector<vector<int>> matrix(26, vector<int>(str.size() + 1, 0));

    char prev_char = str[0];
    int length = 0;

    for (int i = 0; i < str.size(); i++) {
        char curr_char = str[i];
        if (curr_char == prev_char) {
            length += 1;
            matrix[curr_char - 'a'][length] += 1;
        } else {
            length = 1;
            matrix[curr_char - 'a'][length] += 1;
            prev_char = curr_char;
        }
    }

    int result = 0;
    for (int i = 0; i < 26; i++) {
        int cumSum = 0;
        for (int j = str.size(); j >= 1; j--) {
            cumSum += matrix[i][j];
            if (cumSum >= 3) {
                result = max(result, j);
                break;
            }
        }
    }
    return result;
}

/// Word Break Problem

/// Time Complexity - O(W * L + n * L) where W = words, L = longest word
/// Space Complexity - O(W * L + n)
void Insert_In_Trie(TrieNode* root, const string& word) {
    TrieNode* curr = root;
    for (char c : word) {
        int ch = c - 'a';
        if (curr->child[ch] == NULL) {
            curr->child[ch] = new TrieNode();
        }
        curr = curr->child[ch];
    }
    curr->isTerminal = true;
}

int wordBreak(string A, vector<string>& arr) {
    TrieNode* root = new TrieNode();
    for (int i = 0; i < arr.size(); i++) {
        Insert_In_Trie(root, arr[i]);
    }

    int n = A.size();
    vector<bool> dp(n + 1, false);   // dp[i] = prefix of length i can be segmented
    dp[0] = true;
    for (int i = 0; i < n; i++) {
        if (!dp[i]) {
            continue;
        }
        TrieNode* curr = root;
        for (int j = i; j < n; j++) {
            curr = curr->child[A[j] - 'a'];
            if (curr == NULL) {
                break;
            }
            if (curr->isTerminal) {
                dp[j + 1] = true;
            }
        }
    }
    delete root;
    return dp[n];
}

/// Longest Palindromic Substring (Manacher's Algorithm)

/// Time Complexity - O(n)
/// Space Complexity - O(n)
string longestPalindromeManacher(string s) {
    if (s.empty()) return "";

    string t = "#";
    for (char c : s) {
        t += c;
        t += '#';
    }

    int n = t.size();
    vector<int> P(n, 0);
    int center = 0, right = 0;

    for (int i = 0; i < n; i++) {
        if (i < right) {
            int mirror = center - (i - center);
            P[i] = min(right - i, P[mirror]);
        }

        int a = i + (P[i] + 1);
        int b = i - (P[i] + 1);
        while (a < n && b >= 0 && t[a] == t[b]) {
            P[i]++;
            a++;
            b--;
        }

        if (i + P[i] > right) {
            center = i;
            right = i + P[i];
        }
    }

    int maxLen = 0, centerIndex = 0;
    for (int i = 0; i < n; i++) {
        if (P[i] > maxLen) {
            maxLen = P[i];
            centerIndex = i;
        }
    }

    int start = (centerIndex - maxLen) / 2;
    return s.substr(start, maxLen);
}

/// Search Pattern (Rabin-Karp Algorithm)

/// Time Complexity - O(n + m) on average, O(n * m) in the worst case
/// Space Complexity - O(1) excluding the output
vector<int> Rabin_Karp_Algo(string pat, string txt) {
    vector<int> output;
    int pattern = 0;
    int text = 0;

    int d = 256;
    int q = 101;
    int h = 1;

    for(int i=1; i<pat.size(); i++) {
        h = (h * d) % q;
    }
    for(int i=0; i<pat.size(); i++) {
        pattern = ((pattern * d) + pat[i]) % q;
        text = ((text * d) + txt[i]) % q;
    }

    int j = 0;
    for(int i=pat.size(); i<txt.size(); i++) {
        if(pattern == text) {

            bool flag = true;

            for(int k=0; k<pat.size(); k++) {
                if(txt[i - pat.size() + k] != pat[k]) {
                    flag = false;
                    break;
                }
            }
            if(flag == true) {
                output.push_back(i + 1);
            }
        }
        text = ((d * (text - (txt[j] * h))) + txt[i]) % q;
        if(text < 0) {
            text = text + q;
        }
        j++;
    }
    
    if(output.size() == 0) {
        output.push_back(-1);
    }
    return output;
}

/// Search Pattern (KMP Algorithm)
/// LPS = length of the longest proper prefix which is also a proper suffix

/// Time Complexity - O(n + m)
/// Space Complexity - O(n + m)
void Get_Prefix_And_Suffix(const string& str, vector<int>& LPS) {
    int len = 0;
    int i = 1;
    while (i < str.size()) {
        if (str[i] == str[len]) {
            len++;
            LPS[i] = len;
            i++;
        } else if (len > 0) {
            len = LPS[len - 1];
        } else {
            LPS[i] = 0;
            i++;
        }
    }
}

vector<int> KMP_Algorithm(const string& pat, const string& txt) {
    vector<int> output;
    string concat = pat + "#" + txt;

    vector<int> LPS(concat.size(), 0);
    Get_Prefix_And_Suffix(concat, LPS);

    for (int i = 1; i < concat.size(); i++) {
        if (LPS[i] == pat.size()) {
            output.push_back(i + 1 - 2 * pat.size());
        }
    }
    return output;
}

/// Shortest Palindrome

/// Time Complexity - O(n)
/// Space Complexity - O(n)
string shortestPalindrome(string s) {
    string rev = s;
    reverse(rev.begin(), rev.end());

    string temp = s + "#" + rev;

    int n = temp.size();
    vector<int> LPS(n, 0);
    Get_Prefix_And_Suffix(temp, LPS);

    int longestPalPrefix = LPS.back();

    string add = rev.substr(0, s.size() - longestPalPrefix);
    return add + s;
}

/// String Formation From A Repeating Substring

/// Time Complexity - O(n)
/// Space Complexity - O(n)
int isRepeat(string str) {
    int n = str.size();
    if (n == 0) {
        return 0;
    }
    vector<int> LPS(n, 0);
    Get_Prefix_And_Suffix(str, LPS);
    if (LPS[n - 1] == 0) {
        return 0;
    }
    if (n % (n - LPS[n - 1]) == 0) {
        return 1;
    }
    return 0;
}

/// Search Pattern (Z Algorithm)
/// Z[i] = length of the longest substring starting at i which is also a prefix

/// Time Complexity - O(n + m)
/// Space Complexity - O(n + m)
vector<int> computeZ(const string& s) {
    int n = s.size();
    vector<int> Z(n, 0);
    int L = 0, R = 0;   // [L, R) is the rightmost known "Z-box" -- a window
    // already confirmed to match the prefix of s

    for (int i = 1; i < n; i++) {
        if (i < R) {
            // We're inside a known Z-box -- borrow info from the mirrored position
            int mirrorPos = i - L;
            Z[i] = min(R - i, Z[mirrorPos]);
        }

        // Try to extend further with direct comparison
        while (i + Z[i] < n && s[Z[i]] == s[i + Z[i]]) {
            Z[i]++;
        }

        // If this extends past R, update our rightmost known Z-box
        if (i + Z[i] > R) {
            L = i;
            R = i + Z[i];
        }
    }

    return Z;
}

vector<int> Z_Algorithm(const string& text, const string& pattern) {
    vector<int> result;

    string combined = pattern + "$" + text;
    int patternLen = pattern.size();

    vector<int> Z = computeZ(combined);

    for (int i = 0; i < (int)Z.size(); i++) {
        if (Z[i] == patternLen) {
            result.push_back(i - patternLen - 1);
        }
    }

    return result;
}
