#include<bits/stdc++.h>
using namespace std;

/// Sort A Stack (Using Temporary Stack)

/// Space Complexity - O(n) 
/// Time Complexity - O(n^2)
void sortStack(stack<int>& s) 
{
    stack<int> tempStack;
    
    while (!s.empty()) 
    {
        int current = s.top();
        s.pop();
        
        // Move elements from tempStack back to s if they're greater than current
        while (!tempStack.empty() && tempStack.top() > current) 
        {
            s.push(tempStack.top());
            tempStack.pop();
        }
        
        // Insert current in correct position
        tempStack.push(current);
    }
    
    // Transfer sorted elements back to original stack
    while (!tempStack.empty())
    {
        s.push(tempStack.top());
        tempStack.pop();
    }
}

/// Next Greater Element II

/// Space Complexity - O(n)
/// Time complexity - O(n)
vector<int> nextGreaterElements(vector<int>& arr)
{
    int n = arr.size();
    stack<int> s;

    for(int i=n-2; i>=0; i--)
    {
        while(s.size() != 0 && s.top() <= arr[i])
        {
            s.pop();
        }
        s.push(arr[i]);
    }
    return Get_Next_Greater_Element(arr, n, s);
}

/// Minimum Arrow needed to burst all balloons

/// Space Complexity - O(n)
/// Time Complexity - O(nlogn) 
int findMinArrowShots(vector<vector<int>>& arr) 
{
    sort(arr.begin(), arr.end());
    stack<pair<int,int>> st;
    for(int i=0; i<arr.size(); i++)
    {
        if(st.size() != 0 && st.top().second >= arr[i][0])
        {
            st.top().second = min(st.top().second, arr[i][1]);
        }
        else
        {
            st.push({arr[i][0], arr[i][1]});
        }
    }
    return st.size();
}

/// First negative integer in every window of size k

/// Space Complexity - O(n)
/// Time Complexity - O(n)
vector<int> printFirstNegativeInteger(vector<int> arr, int n, int k)
{
    vector<int> v;
    queue<int> q;
    for(int i=0; i<k-1; i++)
    {
        if(arr[i] < 0)
        {
            q.push(arr[i]);
            break;
        }
    }
    int j = 0;
    for(int i=k-1; i<n; i++)
    {
        if(arr[i] < 0)
        {
            q.push(arr[i]);
        }
        if(q.size() != 0)
        {
            v.push_back(q.front());
            if(q.front() == arr[j])
            {
                q.pop();
            }
            j++;
        }
        else
        {
            v.push_back(0);
        }
    }
    return v;
}

/// Celebrity Problem

/// Space Complexity - O(n)
/// Time Complexity - O(n)
int celebrity(vector<vector<int>> &arr, int n)
{
    stack<int> s;
    for(int i=0; i<n; i++)
    {
        s.push(i);
    }
    int a;
    int b;
    while(s.size() != 1)
    {
        a = s.top();
        s.pop();
        b = s.top();
        s.pop();
        if(arr[a][b] == 1)
        {
            s.push(b);
        }
        else if(arr[b][a] == 1)
        {
            s.push(a);
        }
    }
    if(s.size() == 0)
    {
        return -1;
    }
    int index = s.top();
    for(int i=0; i<n; i++)
    {
        if(arr[index][i] == 1)
        {
            return -1;
        }
    }
    for(int j=0; j<n; j++)
    {
        if(j != index && arr[j][index] == 0)
        {
            return -1;
        }
    }
    return index;
}

/// Will Person Able to Attend N Meetings or Not
/// Over Lapping Intervals

/// Space Complexity - O(1)
/// Time Complexity - O(nlogn)
void overlappedInterval(vector<pair<int,int>>& arr)
{
    sort(arr.begin(), arr.end());
    stack<pair<int,int>> s;
    s.push(arr[0]);
    for(int i=1; i<arr.size(); i++)
    {
        if(s.top().second >= arr[i].first)
        {
            s.top().second = max(s.top().second, arr[i].second);
        }
        else
        {
            s.push(arr[i]);
        }
    }
    while(s.size() != 0)
    {
         cout<<s.top().first<<" "<<s.top().second<<endl;
         s.pop();
    }
}

/// Shortest Subarray With Sum Atleast K

/// Space Complexity - O(n) 
/// Time Complexity - O(n)
int shortestSubarray(vector<int>& arr, int K)
{
    vector<long long> prefixSum(arr.size(), 0);
    prefixSum[0] = arr[0];

    for(int i=1; i<arr.size(); i++)
    {
        prefixSum[i] = prefixSum[i - 1] + arr[i];
    }
    
    deque<int> dq;
    int minLen = INT_MAX;

    for(int j=0; j<arr.size(); j++)
    {
        if(prefixSum[j] >= K)
        {
            minLen = min(minLen, j + 1);
        }

        while(dq.size() != 0 && prefixSum[j] - prefixSum[dq.front()] >= K)
        {
            minLen = min(minLen, j - dq.front());
            dq.pop_front();
        }

        while(dq.size() != 0 && prefixSum[j] <= prefixSum[dq.back()])
        {
            dq.pop_back();
        }

        dq.push_back(j);
    }
    return minLen == INT_MAX ? -1 : minLen;
}

/// Sliding Window Maximum

/// Space Complexity - O(n) 
/// Time Complexity - O(n)
vector<int> maxSlidingWindow(vector<int>& arr, int k) 
{
    vector<int> res;
    deque<int> dq;

    for(int i=0; i<arr.size(); i++) 
    {
        while(dq.size() != 0 && dq.front() <= i - k)
        {
            dq.pop_front();
        }
        while(dq.size() != 0 && arr[dq.back()] <= arr[i])
        {
            dq.pop_back();
        }
        dq.push_back(i);
        if(i >= k - 1)
        {
            res.push_back(arr[dq.front()]);
        }
    }
    return res; 
}

/// Sum of Subarray Minimums

/// Space Complexity - O(n)
/// Time Complexity - O(n) 
int sumSubarrayMins(vector<int>& arr)
{
    int n = arr.size();
    int sum = 0;

    vector<int> next_smaller(n, n);
    vector<int> prev_smaller(n, -1);

    stack<int> st;

    for(int i=0; i<n; i++)
    {
        while(st.size() != 0 && arr[st.top()] >= arr[i])
        {
            st.pop();
        }
        if(st.size() != 0)
        {
            prev_smaller[i] = st.top();
        }
        st.push(i);
    }

    while(st.size() != 0)
    {
        st.pop();
    }

    for(int i=n-1; i>=0; i--)
    {
        while(st.size() != 0 && arr[st.top()] > arr[i])
        {
            st.pop();
        }
        if(st.size() != 0)
        {
            next_smaller[i] = st.top();
        }
        st.push(i);
    }

    for(int i=0; i<n; i++)
    {
        sum += (i - prev_smaller[i]) * (next_smaller[i] - i) * arr[i];
    }
    return sum;
}

/// Find maximum equal sum of every three stacks

/// Space Complexity - O(1) 
/// Time Complexity - O(max(n1,n2,n3))
int maxSum(vector<int>& stack1, vector<int>& stack2, vector<int>& stack3, int n1, int n2, int n3)
{
    int sum1 = accumulate(stack1.begin(), stack1.end(), 0);
    int sum2 = accumulate(stack2.begin(), stack2.end(), 0);
    int sum3 = accumulate(stack3.begin(), stack3.end(), 0);

    int top1 = 0;
    int top2 = 0;
    int top3 = 0;
    while(true)
    {
        if(top1 == n1 || top2 == n2 || top3 == n3)
        {
            return 0;
        }
        if (sum1 == sum2 && sum2 == sum3)
        {
            return sum1;
        }

        if(sum1 >= sum2 && sum1 >= sum3)
        {
            sum1 -= stack1[top1++];
        }
        else if(sum2 >= sum1 && sum2 >= sum3)
        {
            sum2 -= stack2[top2++];
        }
        else if(sum3 >= sum2 && sum3 >= sum1)
        {
            sum3 -= stack3[top3++];
        }
    }
}

/// Maximum Subarray Min-Product

/// Space Complexity - O(n) 
/// Time Complexity - O(n)
int maxSumMinProduct(vector<int>& arr)
{
    int n = arr.size();
    vector<int> L_small(n, -1);
    vector<int> R_small(n, n);

    stack<int> st;

    for(int i=0;i<n;i++)
    {
        while(st.size() != 0 && arr[st.top()] >= arr[i])
        {
            st.pop();
        }
        if(st.size() == 0)
        {
            L_small[i] = -1;
        }
        else
        {
            L_small[i] = st.top();
        }
        st.push(i);
    }

    while(st.size() != 0)
    {
        st.pop();
    }

    for(int i=n-1; i>=0; i--)
    {
        while(st.size() != 0 && arr[st.top()] >= arr[i])
        {
            st.pop();
        }
        if(st.size() == 0)
        {
            R_small[i] = n;
        }
        else
        {
            R_small[i] = st.top();
        }
        st.push(i);
    }

    vector<long long int> prefix_sum(n, 0);
    prefix_sum[0] = arr[0];
    for(int i=1; i<n; i++)
    {
        prefix_sum[i] = prefix_sum[i - 1] + (1LL * arr[i]);
    }

    long long ans = INT_MIN;
    for(int i=0;i<n;i++)
    {
        long long left = (L_small[i] == -1) ? 0 : prefix_sum[L_small[i]];
        long long right = prefix_sum[R_small[i] - 1];

        long long curr = ((right - left) * arr[i]);
        ans = max(ans, curr);
    }

    return (ans % mod);
}

/// Minimum Jumps to Reach Home

/// Space Complexity - O(n + 2 * far)
/// Time Complexity - O(far) 
int minimumJumps(vector<int>& forbidden, int a, int b, int x)
{
	unordered_set<int> st(forbidden.begin(), forbidden.end());
	int far = *max_element(forbidden.begin(), forbidden.end()) + a + b;
    
    vector<vector<int>> visited(2, vector<int>(far + 1, 0));

	queue<pair<int,bool>> q;
	q.push({0,false});

	visited[0][0] = 1;
	visited[1][0] = 1;

	int ans = 0;
	while(q.size() != 0)
    {
		int len = q.size();
        for(int i=0; i<len; i++)
        {
			int curr = q.front().first;
			bool flag = q.front().second;
			if(curr == x)
            {
				return ans;
			}
			q.pop();
			int forward = curr + a;
			int backward = curr - b;
			if(forward <= far && visited[0][forward] == 0 && st.find(forward) == st.end())
            {
				q.push({forward, false});
				visited[0][forward] = 1;
			}
			if(backward >=0 && visited[1][backward] == 0 && st.find(backward) == st.end() && flag == false)
            {
				q.push({backward, true});
				visited[1][backward] = 1;
			}
		}
		ans++;
	}
	return -1;
}

/// Car Fleet

/// Space Complexity - O(n)
/// Time Complexity - O(nlogn) 
int carFleet(int target, vector<int> &position, vector<int> &speed)
{
    vector<pair<int, double>> cars;
    for(int i=0; i<position.size(); i++)
    {
        int pos = position[i];
        double time = ((target - position[i]) * 1.0 / speed[i]);
        cars.push_back(make_pair(pos, time));
    }

    sort(cars.begin(), cars.end());

    stack<double> st;

    for(int i=0; i<cars.size(); i++)
    {
        while(st.size() != 0 && cars[i].second >= st.top())
        {
            st.pop();
        }
        st.push(cars[i].second);
    }
    return st.size();
}

/// Race Car

/// Space Complexity - O(TlogT) where T = target
/// Time Complexity - O(TlogT) 
int racecar(int target) 
{
    queue<vector<long long>> q;
    q.push({0, 0, 1});

    while(q.size() != 0)
    {
        vector<long long> item = q.front();
        q.pop();
        //auto [moves, pos, speed] = q.front();
        long long moves = item[0];
        long long pos = item[1];
        long long speed = item[2];
        
        if(pos == target)
        {
            return moves;
        }
        
        q.push({moves + 1, pos + speed, speed * 2});
        if((pos + speed > target && speed > 0) || (pos + speed < target && speed < 0))
        {
            speed = (speed > 0) ? -1 : 1;
            q.push({moves + 1, pos, speed});
        }
    }
    return -1;
}

/// Maximum Subarray Min-Product

/// Space Complexity - O(n)
/// Time Complexity - O(n) 
int maxSumMinProduct(vector<int>& arr)
{
    int n = arr.size();
    vector<int> L_small(n, -1);
    vector<int> R_small(n, n);

    stack<int> st;

    for(int i=0;i<n;i++)
    {
        while(st.size() != 0 && arr[st.top()] >= arr[i])
        {
            st.pop();
        }
        if(st.size() == 0)
        {
            L_small[i] = -1;
        }
        else
        {
            L_small[i] = st.top();
        }
        st.push(i);
    }

    while(st.size() != 0)
    {
        st.pop();
    }

    for(int i=n-1; i>=0; i--)
    {
        while(st.size() != 0 && arr[st.top()] >= arr[i])
        {
            st.pop();
        }
        if(st.size() == 0)
        {
            R_small[i] = n;
        }
        else
        {
            R_small[i] = st.top();
        }
        st.push(i);
    }

    vector<int> prefix_sum(n, 0);
    prefix_sum[0] = arr[0];
    for(int i=1; i<n; i++)
    {
        prefix_sum[i] = prefix_sum[i - 1] + (1LL * arr[i]);
    }

    int ans = INT_MIN;
    for(int i=0;i<n;i++)
    {
        int left = (L_small[i] == -1) ? 0 : prefix_sum[L_small[i]];
        int right = prefix_sum[R_small[i] - 1];

        int curr = ((right - left) * arr[i]);
        ans = max(ans, curr);
    }
    return ans;
}

/// Find the Most Competitive Subsequence

/// Space Complexity - O(n)
/// Time Complexity - O(n) 
vector<int> mostCompetitive(vector<int>& arr, int k)
{
    vector<int> ans;
    int n = arr.size();
    stack<int> s;

    for(int i=0; i<n; i++)
    {
        while(s.size() != 0 && arr[i] < s.top() && s.size() - 1 + (n - i) >= k)
        {
            s.pop();
        }
        if(s.size() < k)
        {
            s.push(arr[i]);
        }
    }

    while(s.size() != 0)
    {
        ans.push_back(s.top());
        s.pop();
    }
    reverse(ans.begin(), ans.end());
    return ans;
}

/// Find The Number Of Subarrays Where Boundary Elements Are Maximum

/// Space Complexity - O(n)
/// Time Complexity - O(n)
vector<int> getPreviousGreaterElement(vector<int>& nums) {
    int n = nums.size();
    vector<int> result(n, -1);
    stack<int> st; // stores elements (not indexes)

    for (int i = 0; i < n; i++) {
        // Pop all elements smaller or equal to current
        while (!st.empty() && st.top() <= nums[i]) {
            st.pop();
        }

        // If stack not empty → top is previous greater
        if (!st.empty()) {
            result[i] = st.top();
        }

        // Push current element for future comparisons
        st.push(nums[i]);
    }

    return result;
}
    
long long numberOfSubarrays(vector<int>& nums) 
{
    long long result = 0;
    vector<int> pGreater = getPreviousGreaterElement(nums);
    unordered_map<int, vector<int>> indices;
    for (int i=0; i<nums.size(); i++)
    {
        auto& v = indices[nums[i]];
        v.push_back(i);
        result += v.end() - upper_bound(v.begin(), v.end(), pGreater[i]);
    }
    return result;
}

/// Minimum Operations to Convert All Elements to Zero

/// Space Complexity - O(n) 
/// Time Complexity - O(n)
int minOperations(vector<int>& nums) 
{
    vector<int> stack;
    int res = 0;
    for (int num : nums) 
    {
        while (!stack.empty() && stack.back() > num)
            stack.pop_back();
        
        if (num == 0)
            continue;
        if (stack.empty() || stack.back() < num) 
        {
            res++;
            stack.push_back(num);
        }
    }
    return res;
}

/// Redunctant brackets

/// Space Complexity - O(n) 
/// Time Complexity - O(n)
int Count_Redunctant_Bracket(string str)
{
    int count = 0;
    stack<char> st;
    for(auto ch : str)
    {
        if(ch == ')')
        {
            bool flag = true;
            while(st.top() != '(')
            {
                char opt = st.top();
                if(opt == '*' || opt == '/' || opt == '+' || opt == '-')
                {
                    flag = false;
                }
                st.pop();
            }
            st.pop();
            if(flag == true)
            {
                count++;
            }
        }
        else
        {
            st.push(ch);
        }
    }
    return count;
}

/// Check if a Parentheses String Can Be Valid

/// Space Complexity - O(n) 
/// Time Complexity - O(n)
bool canBeValid(string str, string locked)
{
    stack<int> star;
    stack<int> open;

    for(int i=0; i<str.size(); i++)
    {
        if(locked[i] == '0')
        {
            star.push(i);
        }
        else
        {
            if(str[i] == '(')
            {
                open.push(i);
            }
            else
            {
                if(open.size() != 0)
                {
                    open.pop();
                }
                else if(star.size() != 0)
                {
                    star.pop();
                }
                else
                {
                    return false;
                }
            }
        }
    }

    while(open.size() != 0 && star.size() != 0)
    {
        if(open.top() > star.top())
        {
            return false;
        }
        open.pop();
        star.pop();
    }
    return star.size() % 2 != 0 ? false : true;
}

/// Valid Parenthesis String

/// Space Complexity - O(n) 
/// Time Complexity - O(n)
bool checkValidString(string str)
{
    stack<int> open;
    stack<int> star;
    for(int i=0; i<str.size(); i++)
    {
        if(str[i] == '(')
        {
            open.push(i);
        }
        else if(str[i] == ')')
        {
            if(open.size() != 0)
            {
                open.pop();
            }
            else if(star.size() != 0)
            {
                star.pop();
            }
            else
            {
                return false;
            }
        }
        else
        {
            star.push(i);
        }
    }

    while(open.size() != 0 && star.size() != 0)
    {
        int star_idx = star.top();
        star.pop();
        int open_idx = open.top();
        if(open_idx < star_idx)
        {
            open.pop();
        }
    }
    return open.size() == 0 ? true : false;
}

/// Minimum Insertions to Balance a Parentheses String

/// Space Complexity - O(n) 
/// Time Complexity - O(n)
int minInsertions(string str)
{
    int open_count = 0;
    int open_need = 0;
    int close_need = 0;

    for(int i=0; i<str.size(); i++)
    {
        if(str[i] == '(')
        {
            open_count++;
        }
        else
        {
            if(i < str.size() - 1 && str[i + 1] == ')')
            {
                if(open_count == 0)
                {
                    open_need++;
                }
                else
                {
                    open_count--;
                }
                i++;
            }
            else
            {
                if(open_count == 0)
                {
                    open_need++;
                    close_need++;
                }
                else
                {
                    open_count--;
                    close_need++;
                }
            }
        }
    }
    return (open_count * 2 + open_need + close_need);
}

/// Remove Outermost Parentheses

/// Space Complexity - O(n) 
/// Time Complexity - O(n)
string removeOuterParentheses(string str)
{
    stack<char> st;
    string output = "";
    int j = 1;
    int n = str.size();
    for(int i=0; i<n; i++)
    {
        if(st.size() != 0 && str[i] == ')')
        {
            st.pop();
        }
        else
        {
            st.push(str[i]);
        }
        if(st.size() == 0)
        {
            output += str.substr(j, i - j);
            j = i + 2;
        }
    }
    return output;
}

/// Longest valid Parentheses

/// Space Complexity - O(n) 
/// Time Complexity - O(n)
int longestValidParentheses(string str) 
{
    stack<int> st;
    st.push(-1);  // Base for valid substring

    int maxLen = 0;

    for (int i = 0; i < str.size(); i++) 
    {
        if (str[i] == '(') 
        {
            st.push(i);
        } 
        else 
        {
            st.pop();  // Pop matching '('

            if (st.empty())
            {
                // No base index → push current ')'
                st.push(i);
            } 
            else 
            {
                // Valid substring length
                maxLen = max(maxLen, i - st.top());
            }
        }
    }
    return maxLen;
}

/// Minimum Remove to Make Valid Parentheses

/// Space Complexity - O(n) 
/// Time Complexity - O(n)
string minRemoveToMakeValid(string str)
{
    stack<int> index;
    for (int i=0; i<str.size(); i++)
    {
        if(str[i] == '(')
        {
            index.push(i);
        }
        else if(str[i] == ')')
        {
            if(index.size() != 0 && str[index.top()] == '(')
            {
                index.pop();
            }
            else
            {
                index.push(i);
            }
        }
    }

    while(index.size() != 0)
    {
        int i = index.top();
        index.pop();
        str.erase(str.begin() + i);
    }
    return str;
}

/// Remove Invalid Parentheses

/// Space Complexity - O(n^k) 
/// Time Complexity - O(n * n^k)
unordered_set<string> s;
int Get_Minimum_Removal(string str)
{
    stack<char> st;
    for(int i=0; i<str.size(); i++)
    {
        if(str[i] == '(')
        {
            st.push(str[i]);
        }
        else if(str[i] == ')')
        {
            if(st.size() != 0 && st.top() == '(')
            {
                st.pop();
            }
            else
            {
                st.push(str[i]);
            }
        }
    }
    return st.size();
}

void Remove_Invalid_Parentheses(string str, int minInv, vector<string>& res)
{
    if(s.find(str) != s.end())
    {
        return;
    }
    s.insert(str);
    if(minInv == 0)
    {
        if(Get_Minimum_Removal(str) == 0)
        {
            res.push_back(str);
        }
        return;
    }

    for(int i=0; i<str.size(); i++)
    {
        string left = str.substr(0, i);
        string right = str.substr(i + 1);
        Remove_Invalid_Parentheses(left + right, minInv - 1, res);
    }
}

vector<string> removeInvalidParentheses(string str)
{
    vector<string> res;
    Remove_Invalid_Parentheses(str, Get_Minimum_Removal(str), res);
    return res;
}

/// Score of Parentheses

/// Space Complexity - O(n) 
/// Time Complexity - O(n)
int scoreOfParentheses(string str)
{
    stack<int> st;
    for(int i=0; i<str.size(); i++)
    {
        if(str[i] == '(')
        {
            st.push(-1);
        }
        else
        {
            int temp = 0;
            while(st.size() != 0 && st.top() != -1)
            {
                temp += st.top();
                st.pop();
            }
            st.pop();
            int score = max(2 * temp, 1);
            st.push(score);
        }
    }
    int res = 0;
    while(st.size() != 0)
    {
        res += st.top();
        st.pop();
    }
    return res;
}

/// Number Of Atoms

/// Space Complexity - O(n * k + klogk) 
/// Time Complexity - O(n * k) k = number of unique Atoms
string countOfAtoms(string formula) 
{
    int n = formula.length();
        
    stack<unordered_map<string, int>> st;
    unordered_map<string, int> emptyMap;
    st.push(emptyMap);

    int i = 0;

    while (i < n) 
    {
        if (formula[i] == '(')
        {
            st.push(emptyMap);
            i++;
        } 
        else if (formula[i] == ')') 
        {
            unordered_map<string, int> currMap = st.top();
            st.pop();
            i++;

            string multiplier;
            while (i < formula.length() && isdigit(formula[i])) 
            {
                multiplier += formula[i];
                i++;
            }
                
            if (!multiplier.empty())
            {
                int mult = stoi(multiplier);
                for (auto& [atom, count] : currMap) 
                {
                    currMap[atom] = count * mult;
                }
            }

            for (auto& [atom, count] : currMap)
            {
                st.top()[atom] += count;
            }
        } 
        else 
        {
            string currAtom = "";
            currAtom += formula[i];
            i++;
            while (i < formula.length() && islower(formula[i])) 
            {
                currAtom += formula[i];
                i++;
            }

            string currCount;
            while (i < formula.length() && isdigit(formula[i])) 
            {
                currCount += formula[i];
                i++;
            }

            int count = currCount.empty() ? 1 : stoi(currCount);
            st.top()[currAtom] += count;
        }
    }
        
    map<string, int> sortedMap(begin(st.top()), end(st.top()));

    string result;
    for (auto& [atom, count] : sortedMap) 
    {
        result += atom;
        if (count > 1) 
        {
            result += to_string(count);
        }
    }
    return result;
}

/// Longest Subsequence Repeated k Times

/// Space Complexity - O(n) 
/// Time Complexity - O(n + 26^7 * n) 
bool isKSubsequence(const string &str, const string &pattern, int k) 
{
    int i = 0, j = 0, repeat = 0;

    while (i < str.length() && repeat < k) 
    {
        if (str[i] == pattern[j]) 
        {
            j++;
            if (j == pattern.length()) 
            {
                repeat++;
                j = 0;
            }
        }
        i++;
    }

    
    return repeat == k;
}

string longestSubsequenceRepeatedK_BFS(string str, int k) 
{
    vector<int> freq(26, 0);

    // Count frequency of characters
    for (char ch : str) 
    {
        freq[ch - 'a']++;
    }

    // Valid characters (those appearing at least k times)
    vector<char> validChars;
    for (int i = 25; i >= 0; i--) 
    {   // reverse for lexicographically larger result
        if (freq[i] >= k) 
        {
            validChars.push_back(char(i + 'a'));
        }
    }

    queue<string> q;
    q.push("");

    string best = "";

    while (!q.empty()) 
    {
        string curr = q.front();
        q.pop();

        for (char c : validChars) 
        {
            string next = curr + c;

            if (isKSubsequence(str, next, k)) 
            {
                // Update best answer
                if (next.length() > best.length() || (next.length() == best.length() && next > best)) 
                {
                    best = next;
                }

                // Limit length to avoid explosion
                if (next.length() < 8) 
                {
                    q.push(next);
                }
            }
        }    
    }

    return best;
}

/// Evaluate PostFix Expression
/// Evaluate the value of an arithmetic expression in Reverse Polish Notation

/// Space Complexity - O(n) 
/// Time Complexity - O(n)
int evaluatePostfix(string str)
{
    stack<int> s;
    int n = str.size();
    int res = 0;
    for(int i=0; i<n; i++)
    {
        if(str[i] == '+' || str[i] == '-' || str[i] == '*' || str[i] == '/')
        {
            int A = s.top();
            s.pop();
            int B = s.top();
            s.pop();
            switch(str[i])
            {
                case '+' : res = B + A;
                    	   break;
                case '-' : res = B - A;
                    	   break;
                case '*' : res = B * A;
                    	   break;
                case '/' : res = B / A;
                    	   break;
            }
            s.push(res);
        }
        else
        {
            s.push(str[i] - '0');
        }
    }
    return s.top();
}

/// Evaluate PreFix Expression

/// Space Complexity - O(n) 
/// Time Complexity - O(n)
int evaluatePrefix(string str)
{
    reverse(str.begin(), str.end());
    stack<int> s;
    int n = str.size();
    int res = 0;
    for(int i=0; i<n; i++)
    {
        if(str[i] == '+' || str[i] == '-' || str[i] == '*' || str[i] == '/')
        {
            int A = s.top();
            s.pop();
            int B = s.top();
            s.pop();
            switch(str[i])
            {
                case '+' : res = A + B;
                    	   break;
                case '-' : res = A - B;
                    	   break;
                case '*' : res = A * B;
                    	   break;
                case '/' : res = A / B;
                    	   break;
            }
            s.push(res);
        }
        else
        {
            s.push(str[i] - '0');
        }
    }
    return s.top();
}

/// Find median in a stream

/// Space Complexity - O(n) 
/// Time Complexity - O(nlogn)

priority_queue<int> pq_max;
priority_queue<int, vector<int>, greater<int>> pq_min;
void insertHeap(int &x)
{
    if(pq_max.size() == pq_min.size())
    {
        if(pq_max.size() == 0)
        {
            pq_max.push(x);
        }
        else if(pq_max.top() > x)
        {
            pq_max.push(x);
        }
        else
        {
            pq_min.push(x);
        }
    }
    else if(pq_max.size() > pq_min.size())
    {
        if(x >= pq_max.top())
        {
            pq_min.push(x);
        }
        else
        {
            pq_min.push(pq_max.top());
            pq_max.pop();
            pq_max.push(x);
        }
    }
    else if(pq_max.size() < pq_min.size())
    {
        if(x <= pq_min.top())
        {
            pq_max.push(x);
        }
        else
        {
            pq_max.push(pq_min.top());
            pq_min.pop();
            pq_min.push(x);
        }
    }
}

double getMedian()
{
    double temp_ans;
    if(pq_max.size() == pq_min.size())
    {
        temp_ans = (pq_max.top() + pq_min.top()) / 2.0;
    }
    else if(pq_max.size() > pq_min.size())
    {
        temp_ans = pq_max.top();
    }
    else if(pq_max.size() < pq_min.size())
    {
        temp_ans = pq_min.top();
    }
    return temp_ans;
}

/// Sliding Window Median

/// Space Complexity - O(n) 
/// Time Complexity - O(nlogn)

multiset<long long> st1;
multiset<long long> st2;
void Add_Number(long long ele)
{
    if(st1.size() == st2.size())
    {
        if(st1.size() == 0)
        {
            st1.insert(ele);
        }
        else
        {
            auto it = st1.end();
            it--;
            int val1 = *(it);
            if(val1 >= ele) 
            {
                st1.insert(ele);
            }
            else
            {
                st2.insert(ele);
            }
        }
    }
    else if(st1.size() > st2.size())
    {
        auto it = st1.end();
        it--;
        int val1 = *(it);
        if(ele >= val1)
        {
            st2.insert(ele);
        }
        else
        {
            st2.insert(val1);
            st1.erase(st1.find(val1));
            st1.insert(ele);
        }
    }
    else
    {
        int val2 = *(st2.begin());
        if(ele <= val2)
        {
            st1.insert(ele);
        }
        else
        {
            st1.insert(val2);
            st2.erase(st2.find(val2));
            st2.insert(ele);
        }
    }
}

void Remove_Number(long long ele)
{
    if(st1.find(ele) != st1.end())
    {
        st1.erase(st1.find(ele));
    }
    else
    {
        st2.erase(st2.find(ele));
    }
}

double Get_Median()
{
    if(st1.size() == st2.size())
    {
        auto it = st1.end();
        it--;
        double val1 = *(it);
        double val2 = *(st2.begin());
        return (1.0 * (val1 + val2)) / 2.0;
    }
    else if(st1.size() > st2.size())
    {
        auto it = st1.end();
        it--;
        double val1 = *(it);
        return val1;
    }
    else
    {
        double val2 = *(st2.begin());
        return val2;
    }
}

vector<double> medianSlidingWindow(vector<int>& arr, int k)
{
    vector<double> res;

    for(int i=0; i<k; i++)
    {
        Add_Number(arr[i]);
    }

    res.push_back(Get_Median());
    int j = 0;
    for(int i=k; i<arr.size(); i++)
    {
        Remove_Number(arr[j]);
        Add_Number(arr[i]);
        j++;
        res.push_back(Get_Median());
    }
    return res;
}

/// Remove K Digits To Make A Smaller Number Possible

/// Space Complexity - O(n) 
/// Time Complexity - O(n)
string removeKdigits(string str, int k)
{
    int n = str.size();
    stack<char> st;
    for(int i=0; i<n; i++)
    {
        while(st.size() != 0 && st.top() > str[i] && k > 0)
        {
            st.pop();
            k--;
        }
        st.push(str[i]);
    }
    while(st.size() != 0 && k > 0)
    {
        st.pop();
        k--;
    }

    if(st.size() == 0)
    {
        return "0";
    }
    string ans = "";
    while(st.size() != 0)
    {

        ans = st.top() + ans;
        st.pop();
    }
    return ans;
}

/// Validate Stack Sequences

/// Space Complexity - O(n) 
/// Time Complexity - O(n)
bool validateStackSequences(vector<int>& pushed, vector<int>& popped) 
{
    stack<int> st;
    int j = 0; // index for popped

    for (int x : pushed) 
    {
        st.push(x);   // push element

        // pop while top matches popped[j]
        while (!st.empty() && j < popped.size() && st.top() == popped[j]) 
        {
            st.pop();
            j++;
        }
    }

    // if stack empty, sequence is valid
    return st.empty();
}

/// Find Smallest Number following a pattern (D & I)

/// Space Complexity - O(n) 
/// Time Complexity - O(n)
string printMinNumberForPattern(string str)
{
    string ans = "";
    stack<int> s;
    int num = 1;
    int n = str.size();
    for(int i=0; i<n; i++)
    {
        if(str[i] == 'I')
        {
            s.push(num);
            while(s.size() != 0)
            {
                char ch = (s.top() + '0');
                ans = ans + ch;
                s.pop();
            }
        
        }
        else
        {
            s.push(num);
        }
       num++;
    }
    s.push(num);
    while(s.size() != 0)
    {
        char ch = (s.top() + '0');
        ans = ans + ch;
        s.pop();
    }
    return ans;
}

/// Design Front Middle Back Queue

/// Space Complexity - O(n) 
/// Time Complexity - O(n)
class FrontMiddleBackQueue 
{
    deque<int> left, right;

    // Balance the two halves
    void balance() 
    {
        if (left.size() > right.size() + 1) 
        {
            right.push_front(left.back());
            left.pop_back();
        } 
        else if (left.size() < right.size()) 
        {
            left.push_back(right.front());
            right.pop_front();
        }
    }

    void pushFront(int val) 
    {
        left.push_front(val);
        balance();
    }

    void pushMiddle(int val) 
    {
        if (left.size() > right.size()) 
        {
            right.push_front(left.back());
            left.pop_back();
        }
        left.push_back(val);
    }

    void pushBack(int val) 
    {
        right.push_back(val);
        balance();
    }

    int popFront() 
    {
        if (left.empty() && right.empty()) return -1;

        int val;
        if (!left.empty()) 
        {
            val = left.front();
            left.pop_front();
        } 
        else 
        {
            val = right.front();
            right.pop_front();
        }

        balance();
        return val;
    }

    int popMiddle() 
    {
        if (left.empty() && right.empty()) return -1;

        int val = left.back();
        left.pop_back();

        balance();
        return val;
    }

    int popBack() 
    {
        if (left.empty() && right.empty()) return -1;

        int val;
        if (!right.empty()) 
        {
            val = right.back();
            right.pop_back();
        } 
        else 
        {
            val = left.back();
            left.pop_back();
        }

        balance();
        return val;
    }
};

/// Two Stack in One Array

/// Space Complexity - O(n) 
/// Time Complexity - O(n)
class TwoStacks 
{
    private:
    vector<int> arr;
    int size;
    int top1, top2;

    public:
    TwoStacks(int n) 
    {
        size = n;
        arr.resize(n);
        top1 = -1;
        top2 = n;
    }

    // Push into Stack 1
    bool push1(int x) 
    {
        if (top1 + 1 == top2) 
        {
            cout << "Stack Overflow\n";
            return false;
        }
        arr[++top1] = x;
        return true;
    }

    // Push into Stack 2
    bool push2(int x) 
    {
        if (top1 + 1 == top2) 
        {
            cout << "Stack Overflow\n";
            return false;
        }
        arr[--top2] = x;
        return true;
    }

    // Pop from Stack 1
    int pop1() 
    {
        if (top1 == -1) 
        {
            cout << "Stack 1 Underflow\n";
            return -1;
        }
        return arr[top1--];
    }

    // Pop from Stack 2
    int pop2() 
    {
        if (top2 == size) 
        {
            cout << "Stack 2 Underflow\n";
            return -1;
        }
        return arr[top2++];
    }
};

/// N Stacks in an Array

/// Space Complexity - O(n) 
/// Time Complexity - O(Q)
class NStack 
{
    int stackCount;
    int arraySize;

    vector<int> arr;     // stores actual elements
    vector<int> top;     // stores top index of each stack
    vector<int> next;    // next index (for stack linking + free list)
    int freeTop;         // beginning index of free list

    public:
    NStack(int stackCount, int arraySize) 
    {
        this->stackCount = stackCount;
        this->arraySize = arraySize;

        arr.resize(arraySize);
        top.resize(stackCount);
        next.resize(arraySize);

        // Initialize all stacks as empty
        for (int i = 0; i < stackCount; i++)
        {
            top[i] = -1;
        }

        // Initialize free list
        for (int i = 0; i < arraySize - 1; i++)
        {
            next[i] = i + 1;
        }

        next[arraySize - 1] = -1;
        freeTop = 0;
    }

    bool push(int value, int stackNumber) 
    {
        if (freeTop == -1) {
            cout << "Stack Overflow\n";
            return false;
        }

        int index = freeTop;          // get free index
        freeTop = next[index];        // update freeTop

        arr[index] = value;           // insert element
        next[index] = top[stackNumber]; 
        top[stackNumber] = index;     // update top

        return true;
    }

    int pop(int stackNumber) 
    {
        if (top[stackNumber] == -1) 
        {
            cout << "Stack Underflow\n";
            return -1;
        }

        int index = top[stackNumber];
        top[stackNumber] = next[index];

        next[index] = freeTop;        // add index back to free list
        freeTop = index;

        return arr[index];
    }
};

/// K Queue in One Array

/// Space Complexity - O(n) 
/// Time Complexity - O(n)
class KQueue 
{
    int queueCount;   // number of queues
    int arraySize;    // total array capacity

    vector<int> arr;      
    vector<int> front;    
    vector<int> rear;     
    vector<int> next;     
    int freeTop;          

    public:
    KQueue(int queueCount, int arraySize) 
    {
        this->queueCount = queueCount;
        this->arraySize = arraySize;

        arr.resize(arraySize);
        front.assign(queueCount, -1);
        rear.assign(queueCount, -1);
        next.resize(arraySize);

        // Initialize free list
        for (int i = 0; i < arraySize - 1; i++)
        {
            next[i] = i + 1;
        }

        next[arraySize - 1] = -1;
        freeTop = 0;
    }

    bool isFull() 
    {
        return freeTop == -1;
    }

    bool isEmpty(int qn) 
    {
        return front[qn] == -1;
    }

    void enqueue(int value, int qn) 
    {
        if (isFull()) {
            cout << "Queue Overflow\n";
            return;
        }

        int index = freeTop;          // get free index
        freeTop = next[index];        // move free pointer

        if (isEmpty(qn)) {
            front[qn] = index;
        } else {
            next[rear[qn]] = index;
        }

        next[index] = -1;
        rear[qn] = index;
        arr[index] = value;
    }

    int dequeue(int qn) {
        if (isEmpty(qn)) {
            cout << "Queue Underflow\n";
            return -1;
        }

        int index = front[qn];
        front[qn] = next[index];

        if (front[qn] == -1)
            rear[qn] = -1;

        next[index] = freeTop;
        freeTop = index;

        return arr[index];
    }
};

/// Huffman Coding Using PreOrder Traversal

/// Space Complexity - O(n) 
/// Time Complexity - O(nlogn)
struct Node {
    char ch;
    int freq;
    Node *left, *right;

    Node(char c, int f) {
        ch = c;
        freq = f;
        left = right = NULL;
    }
};

// Comparator for Min Heap
struct compare {
    bool operator()(Node* a, Node* b) 
    {
        return a->freq > b->freq;
    }
};

// Generate Huffman Codes
void generateCodes(Node* root, string code, unordered_map<char, string>& huffmanCode) 
{
    if (!root)
        return;

    // If leaf node
    if (!root->left && !root->right) 
    {
        huffmanCode[root->ch] = code;
    }

    generateCodes(root->left, code + "0", huffmanCode);
    generateCodes(root->right, code + "1", huffmanCode);
}

// Build Huffman Tree
Node* buildTree(string text) 
{

    // Count frequency
    unordered_map<char, int> freq;
    for (char ch : text)
        freq[ch]++;

    // Min Heap
    priority_queue<Node*, vector<Node*>, compare> pq;

    // Create leaf nodes
    for (auto pair : freq)
        pq.push(new Node(pair.first, pair.second));

    // Build tree
    while (pq.size() != 1) 
    {
        Node* left = pq.top(); pq.pop();
        Node* right = pq.top(); pq.pop();

        Node* newNode = new Node('\0', left->freq + right->freq);
        newNode->left = left;
        newNode->right = right;

        pq.push(newNode);
    }

    return pq.top();
}

// Encode data
string encode(string text, unordered_map<char, string>& huffmanCode) 
{
    string encoded = "";
    for (char ch : text)
        encoded += huffmanCode[ch];

    return encoded;
}

// Decode data
string decode(string encoded, Node* root) 
{
    string decoded = "";
    Node* curr = root;

    for (char bit : encoded) 
    {
        if (bit == '0')
            curr = curr->left;
        else
            curr = curr->right;

        // If leaf node
        if (!curr->left && !curr->right) 
        {
            decoded += curr->ch;
            curr = root;
        }
    }

    return decoded;
}

int main() 
{
    string text = "aabac";

    Node* root = buildTree(text);

    unordered_map<char, string> huffmanCode;
    generateCodes(root, "", huffmanCode);

    cout << "Huffman Codes:\n";
    for (auto pair : huffmanCode)
        cout << pair.first << " : " << pair.second << endl;

    // Store data (Encoding)
    string encoded = encode(text, huffmanCode);
    cout << "\nEncoded Data: " << encoded << endl;

    // Retrieve data (Decoding)
    string decoded = decode(encoded, root);
    cout << "Decoded Data: " << decoded << endl;

    return 0;
}


/// Convert Infix To Postfix

/// Space Complexity - O(n) 
/// Time Complexity - O(n)
int Get_Priority(char ch)
{
    if(ch == '^')                       /// Right to Left (same priority can stay together)
    {
        return 3;
    }
    else if(ch == '*' || ch == '/')     /// Left to Right (same priority cannot stay together)
    {
        return 2;
    }
    else if(ch == '+' || ch == '-')     /// Left to Right (same priority cannot stay together)
    {
        return 1;
    }
    return -1;
}

string infixToPostfix(string str)
{
    int n = str.size();
    stack<char> st;
    string ans = "";
    for(int i=0; i<n; i++)
    {
        if((str[i] >= 'A' && str[i] <= 'Z') || (str[i] >= 'a' && str[i] <= 'z'))
        {
            ans = ans + str[i];
        }
        else if(str[i] == '(')
        {
            st.push(str[i]);
        }
        else if(str[i] == ')')
        {
            while(st.top() != '(')
            {
                ans = ans + st.top();
                st.pop();
            }
            st.pop();
        }
        else
        {
            while(st.size() != 0 && Get_Priority(str[i]) <= Get_Priority(st.top()))
            {
                ans = ans + st.top();
                st.pop();
            }
            st.push(str[i]);
        }
    }
    while(st.size() != 0)
    {
        ans = ans + st.top();
        st.pop();
    }
    return ans;
}

/// Infix To Prefix

/// Space Complexity - O(n) 
/// Time Complexity - O(n)
string InfixToPrefix(string str)
{
    int n = str.size();
    reverse(str.begin(), str.end());
    stack<char> st;
    string ans = "";
    for(int i=0; i<n; i++)
    {
        if((str[i] >= 'A' && str[i] <= 'Z') || (str[i] >= 'a' && str[i] <= 'z'))
        {
            ans = ans + str[i];
        }
        else if(str[i] == ')')
        {
            st.push(str[i]);
        }
        else if(str[i] == '(')
        {
            while(st.top() != ')')
            {
                ans = ans + st.top();
                st.pop();
            }
            st.pop();
        }
        else
        {
            while(st.size() != 0 && Get_Priority(str[i]) <= Get_Priority(st.top()))
            {
                ans = ans + st.top();
                st.pop();
            }
            st.push(str[i]);
        }
    }
    while(st.size() != 0)
    {
        ans = ans + st.top();
        st.pop();
    }
    reverse(ans.begin(), ans.end());
    return ans;
}

/// Basic Calculator 2

/// Space Complexity - O(n) 
/// Time Complexity - O(n)
int calculate(string str)
{
    int n = str.size();
    stack<int> st;
    int i = 0;
    int val = 0;
    char sign = '+';

    while(i < n)
    {
        if(str[i] >= '0' && str[i] <= '9')
        {
            val = 0;
            while(i < n && (str[i] >= '0' && str[i] <= '9'))
            {
                val = (val * 10) + (str[i] - '0');
                i++;
            }
            i--;
            if(sign == '+')
            {
                st.push(val);
            }
            else if(sign == '-')
            {
                st.push(-1 * val);
            }
            else if(sign == '/')
            {
                int num = st.top();
                st.pop();
                int res = num / val;
                st.push(res);
            }
            else
            {
                int num = st.top();
                st.pop();
                int res = num * val;
                st.push(res);
            }
        }
        else if(str[i] != ' ')
        {
            sign = str[i];
        }
        i++;
    }
    int sum = 0;
    while(st.size() != 0)
    {
        sum = sum + st.top();
        st.pop();
    }
    return sum;
}

/// Basic Calculator

/// Space Complexity - O(n) 
/// Time Complexity - O(n)
int calculate(string str)
{
    stack<pair<int,int>> st;
    int n = str.size();

    int sign = 1;
    int res = 0;

    int i = 0;
    while(i < n)
    {
        if(str[i] >= '0' && str[i] <= '9')
        {
            int val = 0;
            while(i < n && (str[i] >= '0' && str[i] <= '9'))
            {
                val = (val * 10) + (str[i] - '0');
                i++;
            }
            res += (val * sign);
            i--;
        }
        else if(str[i] == '+')
        {
            sign = 1;
        }
        else if(str[i] == '-')
        {
            sign = -1;
        }
        else if(str[i] == '(')
        {
            st.push({res, sign});
            sign = 1;
            res = 0;
        }
        else if(str[i] == ')')
        {
            int value = st.top().first;
            sign = st.top().second;
            st.pop();
            res = (res * sign) + value;
        }
        i++;
    }
    return res;
}

/// Using a Robot to Print the Lexicographically Smallest String

/// Space Complexity - O(n) 
/// Time Complexity - O(n * 26)   
string robotWithString(string s) 
{
    vector<int> freq(26, 0);
    
    // Count frequency of each character
    for (char c : s)
        freq[c - 'a']++;
    
    stack<char> st;
    string result = "";
    
    for (char c : s) 
    {
        // Push current character into stack
        st.push(c);
        
        // Decrease frequency (since it's processed)
        freq[c - 'a']--;
        
        // Find smallest remaining character
        while (!st.empty()) 
        {
            char topChar = st.top();
            
            bool smallerExists = false;
            
            for (int i = 0; i < (topChar - 'a'); i++) 
            {
                if (freq[i] > 0) 
                {
                    smallerExists = true;
                    break;
                }
            }
            
            if (smallerExists)
                break;
            
            // Safe to pop
            result += topChar;
            st.pop();
        }
    }
    
    return result;
}


/// Avoid Flood in The City

/// Space Complexity - O(n) 
/// Time Complexity - O(n)
vector<int> avoidFlood(vector<int>& rains) 
{
    int n = rains.size();
    vector<int> ans(n, -1);

    unordered_map<int, int> lastRain;   // lake -> last day it rained
    set<int> dryDays;                   // indices where rains[i] == 0

    for (int i = 0; i < n; i++) 
    {

        // Rainy day
        if (rains[i] > 0) 
        {
            int lake = rains[i];

            // If lake already full → need a dry day
            if (lastRain.count(lake)) 
            {
                // Find a dry day after last rain of this lake
                auto it = dryDays.upper_bound(lastRain[lake]);

                if (it == dryDays.end()) 
                {
                    // No dry day available → flood
                    return {};
                }

                // Use this dry day to dry the lake
                ans[*it] = lake;
                dryDays.erase(it);
            }

            // Mark this lake as filled today
            lastRain[lake] = i;
            ans[i] = -1;
        }

        // Dry day
        else 
        {
            dryDays.insert(i);
            ans[i] = 1; // default value, may change later
        }
    }

    return ans;
}