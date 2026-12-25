#include <bits/stdc++.h>
using namespace std;

/// Sort A Stack (Using Temporary Stack)

/// Time Complexity - O(n^2)
/// Space Complexity - O(n)
void sortStack(stack<int>& s) {
    stack<int> tempStack;

    while (!s.empty()) {
        int current = s.top();
        s.pop();

        // Move elements from tempStack back to s if they're greater than current
        while (!tempStack.empty() && tempStack.top() > current) {
            s.push(tempStack.top());
            tempStack.pop();
        }

        // Insert current in correct position
        tempStack.push(current);
    }

    // Transfer sorted elements back to original stack
    while (!tempStack.empty()) {
        s.push(tempStack.top());
        tempStack.pop();
    }
}

/// Next Greater Element II

/// Time Complexity - O(n)
/// Space Complexity - O(n)
vector<int> nextGreaterElements(vector<int>& nums) {
    int n = static_cast<int>(nums.size());
    vector<int> result(n, -1);
    stack<int> st;

    // Pre-load in reverse (n - 2 down to 0) so nums[0] sits on TOP
    for (int i = n - 2; i >= 0; --i) {
        st.push(nums[i]);
    }

    // Standard right-to-left NGE pass
    for (int i = n - 1; i >= 0; --i) {
        while (!st.empty() && st.top() <= nums[i]) {
            st.pop();
        }
        if (!st.empty()) {
            result[i] = st.top();
        }
        st.push(nums[i]);
    }

    return result;
}

/// Minimum Number Of Arrows To Burst Balloons

/// Time Complexity - O(nlogn)
/// Space Complexity - O(n)
int findMinArrowShots(vector<vector<int>>& arr) {
    sort(arr.begin(), arr.end());
    stack<pair<int, int>> st;
    for (int i = 0; i < arr.size(); i++) {
        if (st.size() != 0 && st.top().second >= arr[i][0]) {
            st.top().second = min(st.top().second, arr[i][1]);
        } else {
            st.push({arr[i][0], arr[i][1]});
        }
    }
    return st.size();
}

/// First Negative Integer In Every Window Of Size K

/// Time Complexity - O(n)
/// Space Complexity - O(k) for the queue, O(n) for the output
vector<int> printFirstNegativeInteger(vector<int> arr, int n, int k) {
    vector<int> v;
    queue<int> q;   // negative numbers of the current window

    for (int i = 0; i < k - 1; i++) {
        if (arr[i] < 0) {
            q.push(arr[i]);
        }
    }

    int j = 0;
    for (int i = k - 1; i < n; i++) {
        if (arr[i] < 0) {
            q.push(arr[i]);
        }
        if (q.size() != 0) {
            v.push_back(q.front());
            // The first negative number leaves the window
            if (q.front() == arr[j]) {
                q.pop();
            }
        } else {
            v.push_back(0);
        }
        j++;
    }
    return v;
}

/// Celebrity Problem

/// Time Complexity - O(n)
/// Space Complexity - O(n)
int findCelebrityStack(const vector<vector<int>>& mat) {
    int n = static_cast<int>(mat.size());
    if (n == 0) {
        return -1;
    }

    stack<int> st;
    for (int i = 0; i < n; ++i) {
        st.push(i);
    }

    while (st.size() > 1) {
        int a = st.top(); st.pop();
        int b = st.top(); st.pop();

        if (mat[a][b] == 1) {
            st.push(b); // a knows b -> discard a, keep b
        } else {
            st.push(a); // a does not know b -> discard b, keep a
        }
    }

    int cand = st.top();

    for (int k = 0; k < n; ++k) {
        if (k != cand && (mat[cand][k] == 1 || mat[k][cand] == 0)) {
            return -1;
        }
    }

    return cand;
}

/// Merge Overlapping Intervals

/// Time Complexity - O(nlogn)
/// Space Complexity - O(n)
void overlappedInterval(vector<pair<int, int>>& arr) {
    if (arr.empty()) return;

    sort(arr.begin(), arr.end());
    stack<pair<int, int>> s;
    s.push(arr[0]);
    for (int i = 1; i < arr.size(); i++) {
        if (s.top().second >= arr[i].first) {
            s.top().second = max(s.top().second, arr[i].second);
        } else {
            s.push(arr[i]);
        }
    }
    while (s.size() != 0) {
        cout << s.top().first << " " << s.top().second << endl;
        s.pop();
    }
}

/// Shortest Subarray With Sum At Least K

/// Time Complexity - O(n)
/// Space Complexity - O(n)
int shortestSubarray(vector<int>& nums, int k) {
    int n = nums.size();

    vector<long long> prefix(n + 1, 0);
    for (int i = 0; i < n; i++) {
        prefix[i + 1] = prefix[i] + nums[i];
    }

    deque<int> dq;   // stores indices into prefix[], increasing prefix values front to back
    int result = INT_MAX;

    for (int j = 0; j <= n; j++) {
        // Check if we can form a valid subarray ending at j-1 (i.e., using prefix[j])
        while (!dq.empty() && prefix[j] - prefix[dq.front()] >= k) {
            result = min(result, j - dq.front());
            dq.pop_front();
        }

        // Maintain increasing order in the deque
        while (!dq.empty() && prefix[j] <= prefix[dq.back()]) {
            dq.pop_back();
        }

        dq.push_back(j);
    }

    return (result == INT_MAX) ? -1 : result;
}

/// Sliding Window Maximum

/// Time Complexity - O(n)
/// Space Complexity - O(k) for the deque, O(n) for the output
vector<int> maxSlidingWindow(vector<int>& arr, int k) {
    vector<int> res;
    deque<int> dq;

    for (int i = 0; i < arr.size(); i++) {
        while (dq.size() != 0 && dq.front() <= i - k) {
            dq.pop_front();
        }
        while (dq.size() != 0 && arr[dq.back()] <= arr[i]) {
            dq.pop_back();
        }
        dq.push_back(i);
        if (i >= k - 1) {
            res.push_back(arr[dq.front()]);
        }
    }
    return res;
}

/// Sum Of Subarray Minimums

/// Time Complexity - O(n)
/// Space Complexity - O(n)
int sumSubarrayMins(vector<int>& arr) {
    const long long MOD = 1e9 + 7;
    int n = arr.size();
    long long sum = 0;

    vector<int> next_smaller(n, n);
    vector<int> prev_smaller(n, -1);

    stack<int> st;

    // Previous strictly smaller element
    for (int i = 0; i < n; i++) {
        while (st.size() != 0 && arr[st.top()] >= arr[i]) {
            st.pop();
        }
        if (st.size() != 0) {
            prev_smaller[i] = st.top();
        }
        st.push(i);
    }

    while (st.size() != 0) {
        st.pop();
    }

    // Next smaller or equal element (so equal values are counted only once)
    for (int i = n - 1; i >= 0; i--) {
        while (st.size() != 0 && arr[st.top()] > arr[i]) {
            st.pop();
        }
        if (st.size() != 0) {
            next_smaller[i] = st.top();
        }
        st.push(i);
    }

    for (int i = 0; i < n; i++) {
        long long count = 1LL * (i - prev_smaller[i]) * (next_smaller[i] - i);
        sum = (sum + count % MOD * arr[i]) % MOD;
    }
    return sum;
}

/// Maximum Equal Sum Of Three Stacks

/// Time Complexity - O(n1 + n2 + n3)
/// Space Complexity - O(1)
int maxSum(vector<int>& stack1, vector<int>& stack2, vector<int>& stack3, int n1, int n2, int n3) {
    int sum1 = accumulate(stack1.begin(), stack1.end(), 0);
    int sum2 = accumulate(stack2.begin(), stack2.end(), 0);
    int sum3 = accumulate(stack3.begin(), stack3.end(), 0);

    int top1 = 0;
    int top2 = 0;
    int top3 = 0;
    while (true) {
        if (top1 == n1 || top2 == n2 || top3 == n3) {
            return 0;
        }
        if (sum1 == sum2 && sum2 == sum3) {
            return sum1;
        }

        if (sum1 >= sum2 && sum1 >= sum3) {
            sum1 -= stack1[top1++];
        } else if (sum2 >= sum1 && sum2 >= sum3) {
            sum2 -= stack2[top2++];
        } else if (sum3 >= sum2 && sum3 >= sum1) {
            sum3 -= stack3[top3++];
        }
    }
}

/// Maximum Subarray Min-Product

/// Time Complexity - O(n)
/// Space Complexity - O(n)
int maxSumMinProduct(vector<int>& nums) {
    const long long MOD = 1e9 + 7;
    int n = nums.size();

    vector<long long> prefix(n + 1, 0);
    for (int i = 0; i < n; i++) {
        prefix[i + 1] = prefix[i] + nums[i];
    }

    vector<int> left(n, -1), right(n, n);
    stack<int> st;

    // Find left[i]: nearest STRICTLY smaller element to the left
    for (int i = 0; i < n; i++) {
        while (!st.empty() && nums[st.top()] >= nums[i]) {
            st.pop();
        }
        left[i] = st.empty() ? -1 : st.top();
        st.push(i);
    }

    while (!st.empty()) st.pop();

    // Find right[i]: nearest STRICTLY smaller element to the right
    for (int i = n - 1; i >= 0; i--) {
        while (!st.empty() && nums[st.top()] >= nums[i]) {
            st.pop();
        }
        right[i] = st.empty() ? n : st.top();
        st.push(i);
    }

    long long maxProduct = 0;
    for (int i = 0; i < n; i++) {
        long long subarraySum = prefix[right[i]] - prefix[left[i] + 1];
        long long product = (long long)nums[i] * subarraySum;
        maxProduct = max(maxProduct, product);
    }

    return (int)(maxProduct % MOD);
}

/// Minimum Jumps To Reach Home

/// Time Complexity - O(far) where far = max(x, max(forbidden)) + a + b
/// Space Complexity - O(far + m) where m = forbidden.size()
int minimumJumps(vector<int>& forbidden, int a, int b, int x) {
    unordered_set<int> st(forbidden.begin(), forbidden.end());
    int maxForbidden = forbidden.empty() ? 0 : *max_element(forbidden.begin(), forbidden.end());
    int far = max(x, maxForbidden) + a + b;

    // visited[0][pos] = reached by a forward jump, visited[1][pos] = reached by a backward jump
    vector<vector<int>> visited(2, vector<int>(far + 1, 0));

    queue<pair<int, bool>> q;   // (position, last jump was backward)
    q.push({0, false});
    visited[0][0] = 1;
    visited[1][0] = 1;

    int ans = 0;
    while (q.size() != 0) {
        int len = q.size();
        for (int i = 0; i < len; i++) {
            int curr = q.front().first;
            bool flag = q.front().second;
            q.pop();
            if (curr == x) {
                return ans;
            }

            int forward = curr + a;
            int backward = curr - b;
            if (forward <= far && visited[0][forward] == 0 && st.find(forward) == st.end()) {
                q.push({forward, false});
                visited[0][forward] = 1;
            }
            // Two backward jumps in a row are not allowed
            if (backward >= 0 && flag == false && visited[1][backward] == 0 && st.find(backward) == st.end()) {
                q.push({backward, true});
                visited[1][backward] = 1;
            }
        }
        ans++;
    }
    return -1;
}

/// Car Fleet

/// Time Complexity - O(nlogn)
/// Space Complexity - O(n)
int carFleet(int target, vector<int> &position, vector<int> &speed) {
    vector<pair<int, double>> cars;
    for (int i = 0; i < position.size(); i++) {
        int pos = position[i];
        double time = ((target - position[i]) * 1.0 / speed[i]);
        cars.push_back(make_pair(pos, time));
    }

    sort(cars.begin(), cars.end());

    stack<double> st;

    for (int i = 0; i < cars.size(); i++) {
        while (st.size() != 0 && cars[i].second >= st.top()) {
            st.pop();
        }
        st.push(cars[i].second);
    }
    return st.size();
}

/// Race Car

/// Time Complexity - O(TlogT) where T = target
/// Space Complexity - O(TlogT) where T = target
int racecar(int target) {
    queue<pair<int, int>> q;                       // position, speed
    set<pair<int, int>> visited;
    q.push({0, 1});
    visited.insert({0, 1});
    int steps = 0;

    while (!q.empty()) {
        int sz = q.size();
        while (sz--) {
            auto [pos, speed] = q.front();
            q.pop();
            if (pos == target) return steps;

            int np = pos + speed, ns = speed * 2;          // A
            if (abs(np) <= 2 * target && !visited.count({np, ns})) {
                visited.insert({np, ns});
                q.push({np, ns});
            }

            int rs = speed > 0 ? -1 : 1;                   // R
            if (!visited.count({pos, rs})) {
                visited.insert({pos, rs});
                q.push({pos, rs});
            }
        }
        steps++;
    }
    return -1;
}

/// Find The Most Competitive Subsequence

/// Time Complexity - O(n)
/// Space Complexity - O(k)
vector<int> mostCompetitive(vector<int>& nums, int k) {
    int n = nums.size();
    vector<int> st;                                   // the answer being built

    for (int i = 0; i < n; i++) {
        // pop while the top is bigger AND enough numbers remain to still reach size k
        while (!st.empty() && st.back() > nums[i] && (int)st.size() - 1 + (n - i) >= k) {
            st.pop_back();
        }
        if ((int)st.size() < k) {
            st.push_back(nums[i]);
        }
    }
    return st;
}

/// Find The Number Of Subarrays Where Boundary Elements Are Maximum

/// Time Complexity - O(n)
/// Space Complexity - O(n)
long long numberOfSubarrays(vector<int>& nums) {
    vector<pair<int, int>> st;                    // (value, count), values strictly decreasing
    long long ans = 0;

    for (int x : nums) {
        while (!st.empty() && st.back().first < x) st.pop_back();   // smaller values are blocked by x

        if (!st.empty() && st.back().first == x) st.back().second++;
        else st.push_back({x, 1});

        ans += st.back().second;                  // x paired with each equal earlier x, and itself
    }
    return ans;
}

/// Minimum Operations To Convert All Elements To Zero

/// Time Complexity - O(n)
/// Space Complexity - O(n)
int minOperations(vector<int>& nums) {
    vector<int> st;
    int res = 0;
    for (int num : nums) {
        while (!st.empty() && st.back() > num) {
            st.pop_back();
        }
        if (num == 0) continue;
        if (st.empty() || st.back() < num) {
            res++;
            st.push_back(num);
        }
    }
    return res;
}

/// Redundant Brackets

/// Time Complexity - O(n)
/// Space Complexity - O(n)
int Count_Redunctant_Bracket(string str) {
    int count = 0;
    stack<char> st;
    for (auto ch : str) {
        if (ch == ')') {
            bool flag = true;   // true if there is no operator inside the brackets
            while (!st.empty() && st.top() != '(') {
                char opt = st.top();
                if (opt == '*' || opt == '/' || opt == '+' || opt == '-') {
                    flag = false;
                }
                st.pop();
            }
            if (!st.empty()) {
                st.pop();
            }
            if (flag == true) {
                count++;
            }
        } else {
            st.push(ch);
        }
    }
    return count;
}

/// Check If A Parentheses String Can Be Valid

/// Time Complexity - O(n)
/// Space Complexity - O(n)
bool canBeValid(string str, string locked) {
    // Odd length can never be balanced
    if (str.size() % 2 != 0) return false;

    stack<int> star;   // indices of unlocked characters (can be '(' or ')')
    stack<int> open;   // indices of locked '('

    for (int i = 0; i < (int)str.size(); i++) {
        if (locked[i] == '0') {
            star.push(i);
        } else if (str[i] == '(') {
            open.push(i);
        } else {                                    // locked ')'
            if (!open.empty()) open.pop();          // match with a locked '(' first
            else if (!star.empty()) star.pop();     // else use an unlocked one as '('
            else return false;                      // nothing can match this ')'
        }
    }

    // Remaining locked '(' must be closed by an unlocked character AFTER it
    while (!open.empty() && !star.empty()) {
        if (open.top() > star.top()) return false;  // unlocked char is before '(', cannot close it
        open.pop();
        star.pop();
    }
    return open.empty();
}

/// Minimum Insertions To Balance A Parentheses String

/// Time Complexity - O(n)
/// Space Complexity - O(1)
int minInsertions(string str) {
    int n = str.size();
    int open_count = 0;
    int open_need = 0;
    int close_need = 0;

    for (int i = 0; i < n; i++) {
        if (str[i] == '(') {
            open_count++;
        } else {
            if (i + 1 < n && str[i + 1] == ')') {
                // "))" found
                if (open_count == 0) {
                    open_need++;
                } else {
                    open_count--;
                }
                i++;
            } else {
                // Single ')', one more ')' is needed
                if (open_count == 0) {
                    open_need++;
                    close_need++;
                } else {
                    open_count--;
                    close_need++;
                }
            }
        }
    }
    return open_count * 2 + open_need + close_need;
}

/// Remove Outermost Parentheses

/// Time Complexity - O(n)
/// Space Complexity - O(n)
string removeOuterParentheses(string str) {
    stack<char> st;
    string output = "";
    int j = 1;
    int n = str.size();
    for (int i = 0; i < n; i++) {
        if (st.size() != 0 && str[i] == ')') {
            st.pop();
        } else {
            st.push(str[i]);
        }
        if (st.size() == 0) {
            output += str.substr(j, i - j);
            j = i + 2;
        }
    }
    return output;
}

/// Longest Valid Parentheses

/// Time Complexity - O(n)
/// Space Complexity - O(n)
int longestValidParentheses(string s) {
    stack<int> st;
    st.push(-1);                          // index just before the current valid window
    int ans = 0;

    for (int i = 0; i < (int)s.size(); i++) {
        if (s[i] == '(') {
            st.push(i);
        } else {
            st.pop();
            if (st.empty()) st.push(i);   // unmatched ')': it becomes the new base
            else ans = max(ans, i - st.top());
        }
    }
    return ans;
}

/// Minimum Remove To Make Valid Parentheses

/// Time Complexity - O(n)
/// Space Complexity - O(n)
string minRemoveToMakeValid(string s) {
    stack<int> st;
    unordered_set<int> toRemove;

    for (int i = 0; i < s.size(); i++) {
        if (s[i] == '(') {
            st.push(i);
        } else if (s[i] == ')') {
            if (!st.empty()) {
                st.pop();   // matched! this '(' and this ')' are both valid
            } else {
                toRemove.insert(i);   // unmatched ')' — remove it
            }
        }
        // letters are ignored entirely
    }

    // Whatever '(' indices remain unmatched — mark for removal too
    while (!st.empty()) {
        toRemove.insert(st.top());
        st.pop();
    }

    string result;
    for (int i = 0; i < s.size(); i++) {
        if (!toRemove.count(i)) {
            result += s[i];
        }
    }

    return result;
}

/// Remove Invalid Parentheses

/// Time Complexity - O(n * n^k) where k = minimum number of removals
/// Space Complexity - O(n * n^k) for the visited set of strings, O(k) recursion stack
bool isValid(const string& t) {
    int bal = 0;
    for (char c : t) {
        if (c == '(') bal++;
        else if (c == ')') {
            if (--bal < 0) return false;
        }
    }
    return bal == 0;
}

void go(const string& s, int start, int remL, int remR, unordered_set<string>& visited, vector<string>& res) {
    if (!visited.insert(s).second) return;              // this exact string was already explored

    if (remL == 0 && remR == 0) {
        if (isValid(s)) res.push_back(s);
        return;
    }
    for (int i = start; i < (int)s.size(); i++) {
        if (s[i] == '(' && remL > 0)
            go(s.substr(0, i) + s.substr(i + 1), i, remL - 1, remR, visited, res);
        if (s[i] == ')' && remR > 0)
            go(s.substr(0, i) + s.substr(i + 1), i, remL, remR - 1, visited, res);
    }
}

vector<string> removeInvalidParentheses(string s) {
    int remL = 0, remR = 0;
    for (char c : s) {
        if (c == '(') remL++;
        else if (c == ')') {
            if (remL > 0) remL--;      // matched with an earlier '('
            else remR++;               // nothing to match: this ')' must go
        }
    }
    unordered_set<string> visited;
    vector<string> res;
    go(s, 0, remL, remR, visited, res);
    return res;
}

/// Score Of Parentheses

/// Time Complexity - O(n)
/// Space Complexity - O(n)
int scoreOfParentheses(string str) {
    stack<int> st;

    for (int i = 0; i < (int)str.size(); i++) {
        if (str[i] == '(') {
            st.push(-1);                                // -1 marks an open bracket
        } else {
            int temp = 0;
            while (!st.empty() && st.top() != -1) {     // add up everything inside this pair
                temp += st.top();
                st.pop();
            }
            st.pop();                                   // remove the '(' marker
            st.push(max(2 * temp, 1));                  // "()" -> 1, "(A)" -> 2 * A
        }
    }

    int res = 0;
    while (!st.empty()) {                               // add up the top-level parts: A + B + ...
        res += st.top();
        st.pop();
    }
    return res;
}

/// Number Of Atoms

/// Time Complexity - O(n * k * logk) where k = number of unique atoms
/// Space Complexity - O(n * k)
string countOfAtoms(string formula) {
    int i = 0, n = formula.size();
    stack<map<string, int>> st;
    st.push({});   // outermost level

    while (i < n) {
        char c = formula[i];

        if (c == '(') {
            st.push({});
            i++;
        } else if (c == ')') {
            map<string, int> top = st.top();
            st.pop();
            i++;

            // Parse the multiplier number following ')'
            int start = i;
            while (i < n && isdigit(formula[i])) i++;
            int multiplier = (i > start) ? stoi(formula.substr(start, i - start)) : 1;

            for (auto& [atom, cnt] : top) {
                st.top()[atom] += cnt * multiplier;
            }
        } else {   // uppercase letter — parse an atom name
            int start = i;
            i++;   // consume the uppercase letter
            while (i < n && islower(formula[i])) i++;   // consume lowercase letters
            string atomName = formula.substr(start, i - start);

            // Parse the count following this atom name
            int numStart = i;
            while (i < n && isdigit(formula[i])) i++;
            int count = (i > numStart) ? stoi(formula.substr(numStart, i - numStart)) : 1;

            st.top()[atomName] += count;
        }
    }

    map<string, int> finalCounts = st.top();   // map auto-sorts alphabetically

    string result;
    for (auto& [atom, cnt] : finalCounts) {
        result += atom;
        if (cnt > 1) {
            result += to_string(cnt);
        }
    }

    return result;
}

/// Longest Subsequence Repeated K Times

/// Time Complexity - O(n * m^L) where m = number of characters appearing at least k times (m <= 26), L = n / k (max length)
/// Space Complexity - O(m^L * L) for the BFS queue
bool isKSubsequence(const string &str, const string &pattern, int k) {
    int i = 0, j = 0, repeat = 0;

    while (i < str.length() && repeat < k) {
        if (str[i] == pattern[j]) {
            j++;
            if (j == pattern.length()) {
                repeat++;
                j = 0;
            }
        }
        i++;
    }

    return repeat == k;
}

string longestSubsequenceRepeatedK_BFS(string str, int k) {
    vector<int> freq(26, 0);

    // Count frequency of characters
    for (char ch : str) {
        freq[ch - 'a']++;
    }

    // Valid characters (those appearing at least k times)
    vector<char> validChars;
    for (int i = 25; i >= 0; i--)
    {   // reverse for lexicographically larger result
        if (freq[i] >= k) {
            validChars.push_back(char(i + 'a'));
        }
    }

    queue<string> q;
    q.push("");

    string best = "";

    while (!q.empty()) {
        string curr = q.front();
        q.pop();

        for (char c : validChars) {
            string next = curr + c;

            if (isKSubsequence(str, next, k)) {
                // Update best answer
                if (next.length() > best.length() || (next.length() == best.length() && next > best)) {
                    best = next;
                }

                // Limit length to avoid explosion
                if ((int)next.length() < (int)str.length() / k) {
                    q.push(next);
                }
            }
        }
    }

    return best;
}

/// Evaluate Postfix Expression (Reverse Polish Notation)

/// Time Complexity - O(n)
/// Space Complexity - O(n)
int evaluatePostfix(string str) {
    stack<int> s;
    int n = str.size();
    int res = 0;
    for (int i = 0; i < n; i++) {
        if (str[i] == '+' || str[i] == '-' || str[i] == '*' || str[i] == '/') {
            int A = s.top();
            s.pop();
            int B = s.top();
            s.pop();
            switch (str[i]) {
                case '+':
                    res = B + A;
                    break;
                case '-':
                    res = B - A;
                    break;
                case '*':
                    res = B * A;
                    break;
                case '/':
                    res = B / A;
                    break;
            }
            s.push(res);
        } else {
            s.push(str[i] - '0');
        }
    }
    return s.top();
}

/// Evaluate Prefix Expression

/// Time Complexity - O(n)
/// Space Complexity - O(n)
int evaluatePrefix(string str) {
    reverse(str.begin(), str.end());
    stack<int> s;
    int n = str.size();
    int res = 0;
    for (int i = 0; i < n; i++) {
        if (str[i] == '+' || str[i] == '-' || str[i] == '*' || str[i] == '/') {
            int A = s.top();
            s.pop();
            int B = s.top();
            s.pop();
            switch (str[i]) {
                case '+':
                    res = A + B;
                    break;
                case '-':
                    res = A - B;
                    break;
                case '*':
                    res = A * B;
                    break;
                case '/':
                    res = A / B;
                    break;
            }
            s.push(res);
        } else {
            s.push(str[i] - '0');
        }
    }
    return s.top();
}

/// Find Median In A Stream

/// Time Complexity - O(logn) per insert and O(1) per median, so O(nlogn) for n inserts
/// Space Complexity - O(n)
class MedianFinder {
    priority_queue<int> lo;                                       // max-heap: smaller half
    priority_queue<int, vector<int>, greater<int>> hi;            // min-heap: larger half

public:
    void addNum(int num) {
        // 1. put the number in the correct half
        if (lo.empty() || num <= lo.top()) lo.push(num);
        else hi.push(num);

        // 2. rebalance: lo is equal to hi in size, or bigger by exactly one
        if (lo.size() > hi.size() + 1) {
            hi.push(lo.top());
            lo.pop();
        } else if (hi.size() > lo.size()) {
            lo.push(hi.top());
            hi.pop();
        }
    }

    double findMedian() {
        if (lo.size() > hi.size()) return lo.top();                       // odd count
        return ((double)lo.top() + hi.top()) / 2.0;                       // even count
    }
};

/// Sliding Window Median

/// Time Complexity - O(n * logk)
/// Space Complexity - O(k)
void rebalance(multiset<int>& lo, multiset<int>& hi) {
    while (lo.size() > hi.size() + 1) {           // lo too big: move its largest to hi
        auto it = prev(lo.end());
        hi.insert(*it);
        lo.erase(it);
    }
    while (hi.size() > lo.size()) {               // hi too big: move its smallest to lo
        auto it = hi.begin();
        lo.insert(*it);
        hi.erase(it);
    }
}

void addNum(multiset<int>& lo, multiset<int>& hi, int x) {
    if (lo.empty() || x <= *lo.rbegin()) lo.insert(x);
    else hi.insert(x);
    rebalance(lo, hi);
}

void removeNum(multiset<int>& lo, multiset<int>& hi, int x) {
    if (x <= *lo.rbegin()) lo.erase(lo.find(x));  // x is in the smaller half
    else hi.erase(hi.find(x));                    // x is in the larger half
    rebalance(lo, hi);
}

double getMedian(const multiset<int>& lo, const multiset<int>& hi, int k) {
    if (k % 2) return *lo.rbegin();                                   // odd window
    return ((double)*lo.rbegin() + *hi.begin()) / 2.0;                // even window
}

vector<double> medianSlidingWindow(vector<int>& nums, int k) {
    multiset<int> lo, hi;
    vector<double> res;

    for (int i = 0; i < (int)nums.size(); i++) {
        addNum(lo, hi, nums[i]);
        if (i >= k) removeNum(lo, hi, nums[i - k]);        // element leaving the window
        if (i >= k - 1) res.push_back(getMedian(lo, hi, k));
    }
    return res;
}

/// Remove K Digits To Make A Smaller Number Possible

/// Time Complexity - O(n)
/// Space Complexity - O(n)
string removeKdigits(string str, int k) {
    string st;   // used as a stack
    for (char ch : str) {
        while (k > 0 && !st.empty() && st.back() > ch) {
            st.pop_back();
            k--;
        }
        st.push_back(ch);
    }
    while (k > 0 && !st.empty()) {
        st.pop_back();
        k--;
    }

    // Remove leading zeros
    int start = 0;
    while (start < st.size() && st[start] == '0') {
        start++;
    }
    string ans = st.substr(start);
    return ans.empty() ? "0" : ans;
}

/// Validate Stack Sequences

/// Time Complexity - O(n)
/// Space Complexity - O(n)
bool validateStackSequences(vector<int>& pushed, vector<int>& popped) {
    stack<int> st;
    int j = 0; // index for popped

    for (int x : pushed) {
        st.push(x);   // push element

        // pop while top matches popped[j]
        while (!st.empty() && j < popped.size() && st.top() == popped[j]) {
            st.pop();
            j++;
        }
    }

    // if stack empty, sequence is valid
    return st.empty();
}

/// Smallest Number Following A Pattern (D & I)

/// Time Complexity - O(n)
/// Space Complexity - O(n)
string smallestNumber(string pattern) {
    string res;
    stack<int> st;
    int n = pattern.size();

    for (int i = 0; i <= n; i++) {
        st.push(i + 1);                                   // digits 1..n+1, in order

        if (i == n || pattern[i] == 'I') {                // 'I' or the end: flush the stack
            while (!st.empty()) {
                res += char('0' + st.top());
                st.pop();
            }
        }
    }
    return res;
}

/// Design Front Middle Back Queue

/// Time Complexity - O(1) for each operation
/// Space Complexity - O(n)
class FrontMiddleBackQueue {
private:
    deque<int> left, right;

    // Balance the two halves
    void balance() {
        if (left.size() > right.size() + 1) {
            right.push_front(left.back());
            left.pop_back();
        } else if (left.size() < right.size()) {
            left.push_back(right.front());
            right.pop_front();
        }
    }

public:
    void pushFront(int val) {
        left.push_front(val);
        balance();
    }

    void pushMiddle(int val) {
        if (left.size() > right.size()) {
            right.push_front(left.back());
            left.pop_back();
        }
        left.push_back(val);
    }

    void pushBack(int val) {
        right.push_back(val);
        balance();
    }

    int popFront() {
        if (left.empty() && right.empty()) return -1;

        int val;
        if (!left.empty()) {
            val = left.front();
            left.pop_front();
        } else {
            val = right.front();
            right.pop_front();
        }

        balance();
        return val;
    }

    int popMiddle() {
        if (left.empty() && right.empty()) return -1;

        int val = left.back();
        left.pop_back();

        balance();
        return val;
    }

    int popBack() {
        if (left.empty() && right.empty()) return -1;

        int val;
        if (!right.empty()) {
            val = right.back();
            right.pop_back();
        } else {
            val = left.back();
            left.pop_back();
        }

        balance();
        return val;
    }
};

/// Two Stacks In One Array

/// Time Complexity - O(1) for each operation
/// Space Complexity - O(n)
class TwoStacks {
private:
    vector<int> arr;
    int size;
    int top1, top2;

public:
    TwoStacks(int n) {
        size = n;
        arr.resize(n);
        top1 = -1;
        top2 = n;
    }

    // Push into Stack 1
    bool push1(int x) {
        if (top1 + 1 == top2) {
            cout << "Stack Overflow\n";
            return false;
        }
        arr[++top1] = x;
        return true;
    }

    // Push into Stack 2
    bool push2(int x) {
        if (top1 + 1 == top2) {
            cout << "Stack Overflow\n";
            return false;
        }
        arr[--top2] = x;
        return true;
    }

    // Pop from Stack 1
    int pop1() {
        if (top1 == -1) {
            cout << "Stack 1 Underflow\n";
            return -1;
        }
        return arr[top1--];
    }

    // Pop from Stack 2
    int pop2() {
        if (top2 == size) {
            cout << "Stack 2 Underflow\n";
            return -1;
        }
        return arr[top2++];
    }
};

/// N Stacks In One Array

/// Time Complexity - O(1) for each operation
/// Space Complexity - O(size + N)
/// N Stacks in One Array
class NStacks {
    int N;                      // number of stacks
    int S;                      // size of the shared array
    int freeTop;                // first slot of the free list, -1 if the array is full
    vector<int> arr;            // shared array holding all values
    vector<int> next;           // stack slot: index of the element below. free slot: next free index
    vector<int> top;            // top[s] = index of the top of stack s, -1 if empty

public:
    NStacks(int numStacks, int size) {
        N = numStacks;
        S = size;
        arr.resize(S);
        next.resize(S);
        top.assign(N, -1);

        // Initially, link ALL slots together as one big free list
        for (int i = 0; i < S - 1; i++) {
            next[i] = i + 1;
        }
        next[S - 1] = -1;
        freeTop = 0;
    }

    bool isFull() {
        return freeTop == -1;
    }

    bool isEmpty(int stackNum) {
        return top[stackNum] == -1;
    }

    // Push x onto stack stackNum. Returns false on overflow.
    bool push(int x, int stackNum) {
        if (isFull()) return false;

        int i = freeTop;                // take the first free slot
        freeTop = next[i];

        arr[i] = x;
        next[i] = top[stackNum];        // link to the old top of this stack
        top[stackNum] = i;              // new top
        return true;
    }

    // Pop from stack stackNum. Returns -1 on underflow.
    int pop(int stackNum) {
        if (isEmpty(stackNum)) return -1;

        int i = top[stackNum];
        top[stackNum] = next[i];        // stack now points to the slot below

        next[i] = freeTop;              // give the slot back to the free list
        freeTop = i;

        return arr[i];
    }

    // Top element of stack stackNum. Returns -1 if empty.
    int peek(int stackNum) {
        if (isEmpty(stackNum)) return -1;
        return arr[top[stackNum]];
    }
};

/// K Queues In One Array

/// Time Complexity - O(1) for each operation
/// Space Complexity - O(size + K)
/// K Queues in One Array
class NQueues {
    int N;                      // number of queues
    int S;                      // size of the shared array
    int freeTop;                // first slot of the free list, -1 if the array is full
    vector<int> arr;            // shared array holding all values
    vector<int> next;           // queue slot: index of the element behind it. free slot: next free index
    vector<int> front;          // front[q] = index of the front of queue q, -1 if empty
    vector<int> rear;           // rear[q]  = index of the rear of queue q, -1 if empty

public:
    NQueues(int numQueues, int size) {
        N = numQueues;
        S = size;
        arr.resize(S);
        next.resize(S);
        front.assign(N, -1);
        rear.assign(N, -1);

        // Initially, link ALL slots together as one big free list
        for (int i = 0; i < S - 1; i++) {
            next[i] = i + 1;
        }
        next[S - 1] = -1;
        freeTop = 0;
    }

    bool isFull() {
        return freeTop == -1;
    }

    bool isEmpty(int q) {
        return front[q] == -1;
    }

    // Add x at the back of queue q. Returns false on overflow.
    bool enqueue(int x, int q) {
        if (isFull()) return false;

        int i = freeTop;                // take the first free slot
        freeTop = next[i];

        arr[i] = x;
        next[i] = -1;                   // it is the last element of its queue

        if (isEmpty(q)) front[q] = i;   // first element of this queue
        else next[rear[q]] = i;         // link the old rear to the new slot
        rear[q] = i;
        return true;
    }

    // Remove from the front of queue q. Returns -1 on underflow.
    int dequeue(int q) {
        if (isEmpty(q)) return -1;

        int i = front[q];
        front[q] = next[i];             // front moves one step back in the line
        if (front[q] == -1) rear[q] = -1;   // the queue became empty

        next[i] = freeTop;              // give the slot back to the free list
        freeTop = i;

        return arr[i];
    }

    // Front element of queue q. Returns -1 if empty.
    int peek(int q) {
        if (isEmpty(q)) return -1;
        return arr[front[q]];
    }
};

/// Infix To Postfix

/// Time Complexity - O(n)
/// Space Complexity - O(n)
int Get_Priority(char ch) {
    if (ch == '^')                       /// Right to Left (same priority can stay together)
    {
        return 3;
    } else if (ch == '*' || ch == '/')     /// Left to Right (same priority cannot stay together)
    {
        return 2;
    } else if (ch == '+' || ch == '-')     /// Left to Right (same priority cannot stay together)
    {
        return 1;
    }
    return -1;
}

string infixToPostfix(string str) {
    int n = str.size();
    stack<char> st;
    string ans = "";
    for (int i = 0; i < n; i++) {
        if (isalnum(str[i])) {
            ans += str[i];
        } else if (str[i] == '(') {
            st.push(str[i]);
        } else if (str[i] == ')') {
            while (st.size() != 0 && st.top() != '(') {
                ans += st.top();
                st.pop();
            }
            if (st.size() != 0) {
                st.pop();
            }
        } else {
            // '^' is right to left, so an equal priority '^' stays on the stack
            while (st.size() != 0 && (Get_Priority(str[i]) < Get_Priority(st.top()) || (Get_Priority(str[i]) == Get_Priority(st.top()) && str[i] != '^'))) {
                ans += st.top();
                st.pop();
            }
            st.push(str[i]);
        }
    }
    while (st.size() != 0) {
        ans += st.top();
        st.pop();
    }
    return ans;
}

/// Infix To Prefix

/// Time Complexity - O(n)
/// Space Complexity - O(n)
string InfixToPrefix(string str) {
    int n = str.size();
    reverse(str.begin(), str.end());
    stack<char> st;
    string ans = "";
    for (int i = 0; i < n; i++) {
        if (isalnum(str[i])) {
            ans += str[i];
        } else if (str[i] == ')') {
            st.push(str[i]);
        } else if (str[i] == '(') {
            while (st.size() != 0 && st.top() != ')') {
                ans += st.top();
                st.pop();
            }
            if (st.size() != 0) {
                st.pop();
            }
        } else {
            // The string is reversed, so left to right operators stay on the stack on equal priority and '^' pops
            while (st.size() != 0 && (Get_Priority(str[i]) < Get_Priority(st.top()) || (Get_Priority(str[i]) == Get_Priority(st.top()) && str[i] == '^'))) {
                ans += st.top();
                st.pop();
            }
            st.push(str[i]);
        }
    }
    while (st.size() != 0) {
        ans += st.top();
        st.pop();
    }
    reverse(ans.begin(), ans.end());
    return ans;
}

/// Basic Calculator II

/// Time Complexity - O(n)
/// Space Complexity - O(n)
int calculateII(string str) {
    int n = str.size();
    stack<int> st;
    int i = 0;
    int val = 0;
    char sign = '+';

    while (i < n) {
        if (str[i] >= '0' && str[i] <= '9') {
            val = 0;
            while (i < n && (str[i] >= '0' && str[i] <= '9')) {
                val = (val * 10) + (str[i] - '0');
                i++;
            }
            i--;
            if (sign == '+') {
                st.push(val);
            } else if (sign == '-') {
                st.push(-1 * val);
            } else if (sign == '/') {
                int num = st.top();
                st.pop();
                int res = num / val;
                st.push(res);
            } else {
                int num = st.top();
                st.pop();
                int res = num * val;
                st.push(res);
            }
        } else if (str[i] != ' ') {
            sign = str[i];
        }
        i++;
    }
    int sum = 0;
    while (st.size() != 0) {
        sum = sum + st.top();
        st.pop();
    }
    return sum;
}

/// Basic Calculator

/// Time Complexity - O(n)
/// Space Complexity - O(n)
int calculate(string str) {
    stack<pair<int, int>> st;
    int n = str.size();

    int sign = 1;
    int res = 0;

    int i = 0;
    while (i < n) {
        if (str[i] >= '0' && str[i] <= '9') {
            int val = 0;
            while (i < n && (str[i] >= '0' && str[i] <= '9')) {
                val = (val * 10) + (str[i] - '0');
                i++;
            }
            res += (val * sign);
            i--;
        } else if (str[i] == '+') {
            sign = 1;
        } else if (str[i] == '-') {
            sign = -1;
        } else if (str[i] == '(') {
            st.push({res, sign});
            sign = 1;
            res = 0;
        } else if (str[i] == ')') {
            int value = st.top().first;
            sign = st.top().second;
            st.pop();
            res = (res * sign) + value;
        }
        i++;
    }
    return res;
}

/// Using A Robot To Print The Lexicographically Smallest String

/// Time Complexity - O(26 * n)
/// Space Complexity - O(n)
string robotWithString(string s) {
    vector<int> freq(26, 0);

    // Count frequency of each character
    for (char c : s)
        freq[c - 'a']++;

    stack<char> st;
    string result = "";

    for (char c : s) {
        // Push current character into stack
        st.push(c);

        // Decrease frequency (since it's processed)
        freq[c - 'a']--;

        // Find smallest remaining character
        while (!st.empty()) {
            char topChar = st.top();

            bool smallerExists = false;

            for (int i = 0; i < (topChar - 'a'); i++) {
                if (freq[i] > 0) {
                    smallerExists = true;
                    break;
                }
            }

            if (smallerExists) {
                break;
            }

            // Safe to pop
            result += topChar;
            st.pop();
        }
    }

    return result;
}

/// Avoid Flood In The City

/// Time Complexity - O(nlogn)
/// Space Complexity - O(n)
vector<int> avoidFlood(const vector<int>& rains) {
    int n = static_cast<int>(rains.size());
    vector<int> ans(n, -1);          // rainy days stay -1
    unordered_map<int, int> fullDay; // {lake -> day it was last filled}
    set<int> dryDays;                // sorted indices of unused dry days

    for (int i = 0; i < n; ++i) {
        if (rains[i] == 0) {
            dryDays.insert(i);
            ans[i] = 1; // placeholder in case this dry day stays unused
        } else {
            int lake = rains[i];
            auto prevIt = fullDay.find(lake);

            if (prevIt != fullDay.end()) {
                // Find the earliest unused dry day strictly after prevIt->second
                auto dryIt = dryDays.upper_bound(prevIt->second);
                if (dryIt == dryDays.end()) {
                    return {}; // no valid dry day available -> flood
                }

                ans[*dryIt] = lake;
                dryDays.erase(dryIt); // iterator erase is amortized O(1)
            }

            fullDay[lake] = i;
        }
    }

    return ans;
}

/// Huffman Coding Using PreOrder Traversal

/// Time Complexity - O(nlogn)
/// Space Complexity - O(n)
struct Node {
    char ch;
    int freq;
    Node *left, *right;
    Node(char c, int f, Node* l = NULL, Node* r = NULL)
    : ch(c), freq(f), left(l), right(r) {}
};

struct Compare {
    bool operator()(Node* a, Node* b) {
        return a->freq > b->freq;   // min-heap based on frequency
    }
};

Node* buildHuffmanTree(vector<pair<char, int>>& charFreqs) {
    if (charFreqs.empty()) return NULL;

    priority_queue<Node*, vector<Node*>, Compare> minHeap;

    for (auto& [ch, freq] : charFreqs) {
        minHeap.push(new Node(ch, freq));
    }

    while (minHeap.size() > 1) {
        Node* left = minHeap.top(); minHeap.pop();
        Node* right = minHeap.top(); minHeap.pop();

        Node* merged = new Node('\0', left->freq + right->freq, left, right);
        minHeap.push(merged);
    }

    return minHeap.top();   // the root
}

void assignCodes(Node* node, string code, unordered_map<char, string>& huffmanCodes) {
    if (!node) return;

    if (!node->left && !node->right) {
        huffmanCodes[node->ch] = code.empty() ? "0" : code;   // handle edge case of single-character input
        return;
    }

    assignCodes(node->left, code + "0", huffmanCodes);
    assignCodes(node->right, code + "1", huffmanCodes);
}
