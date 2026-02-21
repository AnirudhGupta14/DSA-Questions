#include<bits/stdc++.h>
using namespace std;

vector<vector<int>> dir = {{1, 0}, {0, -1}, {-1, 0}, {0, 1}};

/// Max Sum Sub-Matrix of size (K by K)

/// Space Complexity - O(n^2) 
/// Time Complexity - O(n^2)
void Prefix_Sum(vector<vector<int>>& arr, int** presum, int n)
{
    for(int i=1; i<=n; i++)
    {
        for(int j=1; j<=n; j++)
        {
            presum[i][j] = arr[i - 1][j - 1] + presum[i][j - 1] + presum[i - 1][j] - presum[i - 1][j - 1];
        }
    }
}

int Maximum_Sum(vector<vector<int>>& arr, int n, int k)
{
    int** presum = new int*[n + 1];
    for(int i=0; i<=n; i++)
    {
        presum[i] = new int[n + 1];
    }
    Prefix_Sum(arr, presum, n);
    int ans = INT_MIN;
    for(int i=1; i<=n; i++)
    {
        for(int j=1; j<=n; j++)
        {
            if(i >= k && j >= k)
            {
                int temp = presum[i][j] - presum[i][j - k] - presum[i - k][j] + presum[i - k][j - k];
                ans = max(ans, temp);
            }
        }
    }
    return ans;
}

/// Find a specific pair in Matrix

/// Space Complexity - O(n^2) 
/// Time Complexity - O(n^2)
int findMaxValue(vector<vector<int>> arr, int n)
{
    int res = INT_MIN;
    vector<vector<int>> max_arr(n, vector<int>(n, 0));

    int maxVal = arr[n - 1][n - 1];
    for(int j=n-1; j>=0; j--)
    {
        maxVal = max(maxVal, arr[n - 1][j]);
        max_arr[n - 1][j] = maxVal;
    }

    maxVal = arr[n - 1][n - 1];
    for(int i=n-1; i>=0; i--)
    {
        maxVal = max(maxVal, arr[i][n - 1]);
        max_arr[i][n - 1] = maxVal;
    }

    for(int i=n-2; i>=0; i--)
    {
        for(int j=n-2; j>=0; j--)
        {
            res = max(res, max_arr[i + 1][j + 1] - arr[i][j]);
            max_arr[i][j] = max({arr[i][j], max_arr[i + 1][j], max_arr[i][j + 1]});
        }
    }
    return res;
}

/// Find Kth Largest XOR Coordinate Value

/// Space Complexity - O(k + n^2) 
/// Time Complexity - O(n^2)
int kthLargestValue(vector<vector<int>>& mat, int k)
{
    priority_queue<int, vector<int>, greater<int>> pq;
    int n = mat.size();
    int m = mat[0].size();

    vector<vector<int>>dp(n, vector<int>(m, 0));
    dp[0][0] = mat[0][0];
    pq.push(dp[0][0]);

    for(int j=1; j<m; j++)
    {
        dp[0][j] = dp[0][j - 1] ^ mat[0][j];
        pq.push(dp[0][j]);
        if(pq.size() > k)
        {
            pq.pop();
        }
    }
    for(int i=1; i<n; i++)
    {
        dp[i][0] = dp[i - 1][0] ^ mat[i][0];
        pq.push(dp[i][0]);
        if(pq.size() > k)
        {
            pq.pop();
        }
    }

    for(int i=1; i<n; i++)
    {
        for(int j=1; j<m; j++)
        {
            dp[i][j] = (dp[i - 1][j] ^ dp[i][j - 1] ^ dp[i - 1][j - 1] ^ mat[i][j]);
            pq.push(dp[i][j]);
            if(pq.size() > k)
            {
                pq.pop();
            }
        }
    }

    return pq.top();
}

/// Minimum Operations to Make a Uni-Value Grid

/// Space Complexity - O(n^2) 
/// Time Complexity - O(n^2)
int minOperations(vector<vector<int>>& grid, int x)
{
    vector<int> temp;
    int n = grid.size();
    int m = grid[0].size();

    for(int i=0; i<n; i++)
    {
        for(int j=0; j<m; j++)
        {
            temp.push_back(grid[i][j]);
        }
    }

    sort(temp.begin(), temp.end());

    int size = temp.size();
    int mid = temp[size / 2];
    int res = 0;
    for(int i=0; i<temp.size(); i++)
    {
        if(abs(mid - temp[i]) % x != 0)
        {
            return -1;
        }
        res += abs(mid - temp[i]) / x;
    }
    return res;
}

/// Maximum Manhattan Distance After K Changes

/// Space Complexity - O(1) 
/// Time Complexity - O(n)  
int maxDistance(string directions, int k) 
{

    int maxDistance = 0;

    int east = 0, west = 0, north = 0, south = 0;

    for (int i = 0; i < directions.size(); i++) {
        char ch = directions[i];

        switch (ch) {
            case 'E': east++; break;
            case 'W': west++; break;
            case 'N': north++; break;
            case 'S': south++; break;
            default: break;
        }

        // Current Manhattan distance
        int currentDistance =
            abs(east - west) + abs(north - south);

        // Total steps taken so far
        int totalSteps = i + 1;

        // Steps that cancel each other
        int wastedSteps = totalSteps - currentDistance;

        // Each replacement can increase distance by at most 2
        int maxExtraDistance = min(2 * k, wastedSteps);

        int possibleDistance = currentDistance + maxExtraDistance;

        maxDistance = max(maxDistance, possibleDistance);
    }

    return maxDistance;
}

/// First Completely Painted Row Or Column

/// Space Complexity - O(n * m) 
/// Time Complexity - O(n * m)
int firstCompleteIndex(vector<int>& arr, vector<vector<int>>& mat) 
{
    int rows = mat.size();
    int cols = mat[0].size();
    unordered_map<int, pair<int, int>> positionMap;
    vector<int> rowCount(rows, cols);
    vector<int> colCount(cols, rows);

    for(int r=0; r<rows; r++)
    {
        for(int c=0; c<cols; c++)
        {
            positionMap[mat[r][c]] = {r, c};
        }
    }

    for(int idx=0; idx<arr.size(); idx++)
    {
        int val = arr[idx];
        int row = positionMap[val].first;
        int col = positionMap[val].second;

        if(--rowCount[row] == 0 || --colCount[col] == 0) 
        {
            return idx;
        }
    }
    return -1;
}

/// Score After Flipping Matrix

/// Space Complexity - O(1) 
/// Time Complexity - O(n^2)
int matrixScore(vector<vector<int>>& grid) 
{
    int m = grid.size();
    int n = grid[0].size();

    // Step 1: Ensure first column is all 1s
    for (int i = 0; i < m; i++) 
    {
        if (grid[i][0] == 0) 
        {
            for (int j = 0; j < n; j++) 
            {
                grid[i][j] ^= 1; // flip
            }
        }
    }

    // Step 2: Flip columns to maximize number of 1s
    for (int j = 1; j < n; j++) 
    {
        int ones = 0;
        for (int i = 0; i < m; i++) 
        {
            ones += grid[i][j];
        }

        if (ones < m - ones) 
        {
            for (int i = 0; i < m; i++) 
            {
                grid[i][j] ^= 1;
            }
        }
    }

    // Step 3: Calculate score
    int score = 0;
    for (int i = 0; i < m; i++) 
    {
        int value = 0;
        for (int j = 0; j < n; j++) 
        {
            value = (value << 1) | grid[i][j];
        }
        score += value;
    }

    return score;
}

/// Binary Matrix with at most K 1's

/// Space Complexity - O(n * m) 
/// Time Complexity - O(n * m + Q * logn)
vector<int> largestSquare(vector<vector<int>> mat, int R, int C, int K, int Q, int q_i[], int q_j[])
{
    vector<int> res;

    int dp[R][C];
    memset(dp, 0, sizeof(dp));
    dp[0][0] = mat[0][0];

    for(int i=1; i<R; i++)
    {
        dp[i][0] = dp[i - 1][0] + mat[i][0];
    }
    for(int j=1; j<C; j++)
    {
        dp[0][j] = dp[0][j - 1] + mat[0][j];
    }
    for(int i=1; i<R; i++)
    {
         for(int j=1; j<C; j++)
         {
             dp[i][j] = mat[i][j] + dp[i - 1][j] + dp[i][j - 1] - dp[i - 1][j - 1];
         }
    }

    for(int q=0; q<Q; q++)
    {
        int i = q_i[q];
        int j = q_j[q];

        int min_dist = min({i, j, R - i - 1, C - j - 1});
        int ans = 0;

        int low = 0;
        int high = min_dist;
        while(low <= high)
        {
            int k = (low + high) / 2;

            int x1 = i - k, x2 = i + k;
            int y1 = j - k, y2 = j + k;

            int count = dp[x2][y2];
            if(x1 > 0)
            {
                count -= dp[x1 - 1][y2];
            }
            if(y1 > 0)
            {
                count -= dp[x2][y1 - 1];
            }
            if(x1 > 0 && y1 > 0)
            {
                count += dp[x1 - 1][y1 - 1];
            }

            if(count <= K)
            {
                ans = 2 * k + 1;
                low = k + 1;
            }
            else
            {
                high = k - 1;
            }
        }
        res.push_back(ans);
    }
    return res;
}

/// Grid Game

/// Space Complexity - O(1) 
/// Time Complexity - O(n^2)
int gridGame(vector<vector<int>>& grid)
{
    int m = grid[0].size();
    for(int i=0; i<2; i++)
    {
        for(int j=1; j<m; j++)
        {
            grid[i][j] = grid[i][j] + grid[i][j - 1];
        }
    }

    int temp_sum = INT_MAX;
    for(int j=0; j<m; j++)
    {
        int top = 0;
        int bottom = 0;
        if(j > 0)
        {
            bottom = grid[1][j - 1];
        }
        top = grid[0][m - 1] - grid[0][j];
        int second_robo = max(top, bottom);
        temp_sum = min(temp_sum, second_robo);
    }
    return temp_sum;
}

/// Rotating the Box

/// Space Complexity - O(n^2) 
/// Time Complexity - O(n^2)
void applyGravity(vector<vector<char>>& box) 
{
    int n = box.size();
    int m = box[0].size();

    for (int i = 0; i < n; i++) 
    {
        int write = m - 1;  // where the next stone should go
        for (int j = m - 1; j >= 0; j--) 
        {
            if (box[i][j] == '*') 
            {
                write = j - 1;   // reset after obstacle
            } 
            else if (box[i][j] == '#')
            {
                swap(box[i][j], box[i][write]);
                write--;
            }
        }
    }
}

vector<vector<char>> rotateTheBox(vector<vector<char>>& box) 
{
    applyGravity(box);

    int n = box.size();
    int m = box[0].size();
    vector<vector<char>> res(m, vector<char>(n));

    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) {
            res[j][n - 1 - i] = box[i][j];
        }
    }
    return res;
}

/// Find rectangle with corners as 1

/// Space Complexity - O(n) 
/// Time Complexity - O(n^3)
bool findRectangle(vector<vector<int>>& mat) 
{
    int n = mat.size();
    int m = mat[0].size();

    unordered_set<long long> seen;

    for (int i = 0; i < n; i++) 
    {
        for (int c1 = 0; c1 < m; c1++) 
        {
            if (mat[i][c1] == 1) 
            {
                for (int c2 = c1 + 1; c2 < m; c2++) 
                {
                    if (mat[i][c2] == 1) 
                    {
                        long long key = (long long)c1 * m + c2;
                        if (seen.count(key)) 
                        {
                            return true;
                        }
                        seen.insert(key);
                    }
                }
            }
        }
    }
    return false;
}

/// Best Meeting Point

/// Space Complexity - O(1) 
/// Time Complexity - O(n^2)
int minTotalDistance(vector<vector<int>> grid)
{
    int n = grid.size();
    int m = grid[0].size();

    vector<int> vertical;
    vector<int> horizontal;

    for(int i=0; i<n; i++)
    {
        for(int j=0; j<m; j++)
        {
            if(grid[i][j] == 1)
            {
                vertical.push_back(j);
                horizontal.push_back(i);
            }
        }
    }

    int mid_idx = vertical.size() / 2;
    int y = vertical[mid_idx];
    int x = horizontal[mid_idx];

    int distance = 0;
    for(int i=0; i<n; i++)
    {
        for(int j=0; j<m; j++)
        {
            if(grid[i][j] == 1)
            {
                distance += abs(x - i) + abs(y - j);
            }
        }
    }
    return distance;
}

/// Histogram Area (Maximum Rectangle)

/// Space Complexity - O(n) 
/// Time Complexity - O(n)
int getMaxArea(int arr[], int n)
{
    int* right = new int[n];
    int* left = new int[n];
    stack<pair<int,int>> s;
    for(int i=n-1; i>=0; i--)
    {
        while(s.size() != 0 && s.top().second >= arr[i])
        {
            s.pop();
        }
        if(s.size() == 0)
        {
            right[i] = n - 1;
        }
        else
        {
            right[i] = s.top().first - 1;
        }
        s.push(make_pair(i, arr[i]));
    }
    while(s.size() != 0)
    {
        s.pop();
    }
    for(int i=0; i<n; i++)
    {
        while(s.size() != 0 && s.top().second >= arr[i])
        {
            s.pop();
        }
        if(s.size() == 0)
        {
            left[i] = 0;
        }
        else
        {
            left[i] = s.top().first + 1;
        }
        s.push(make_pair(i, arr[i]));
    }
    int sum = 0;
    for(int i=0; i<n; i++)
    {
        int temp = right[i] - left[i] + 1;
        temp = temp * arr[i];
        sum = max(sum, temp);
    }
    return sum;
}

/// Count Sub-matrices With All Ones

/// Space Complexity - O(n^2) 
/// Time Complexity - O(n^2)
int numSubmat(vector<vector<int>>& mat) 
{
    int rows = mat.size();
    int cols = mat[0].size();

    // Final answer: total number of submatrices with all 1s
    int totalCount = 0;

    // height[j] = how many continuous 1s are above (including current row)
    vector<int> height(cols, 0);

    // Process each row as the bottom of the submatrix
    for (int row = 0; row < rows; row++) 
    {

        // Step 1: Build histogram heights for this row
        for (int col = 0; col < cols; col++) 
        {
            if (mat[row][col] == 1)
                height[col]++;
            else
                height[col] = 0;
        }

        // sum[col] = number of valid submatrices ending at column `col`
        vector<int> rectanglesEndingHere(cols, 0);

        // Stack will store column indices
        // Heights in stack are always increasing
        stack<int> increasingStack;

        // Step 2: Count submatrices using the stack
        for (int col = 0; col < cols; col++) {

            // Remove columns with height >= current height
            while (!increasingStack.empty() &&
                    height[increasingStack.top()] >= height[col]) {
                increasingStack.pop();
            }

            // Case 1: There is a smaller height on the left
            if (!increasingStack.empty()) {
                int leftSmallerIndex = increasingStack.top();

                // Reuse previous result and extend rectangles
                rectanglesEndingHere[col] =
                    rectanglesEndingHere[leftSmallerIndex]
                    + height[col] * (col - leftSmallerIndex);
            }
            // Case 2: No smaller height on the left
            else {
                rectanglesEndingHere[col] =
                    height[col] * (col + 1);
            }

            // Push current column into stack
            increasingStack.push(col);

            // Add all rectangles ending at this column
            totalCount += rectanglesEndingHere[col];
        }
    }

    return totalCount;
}

/// Area Of Largest Rectangle In Binary Matrix

/// Space Complexity - O(n) 
/// Time Complexity - O(n^3)
int maxArea(int arr[100][100], int m, int n)
{
    int* newarr = new int[n];
    for(int j=0; j<n; j++)
    {
        newarr[j] = arr[0][j];
    }
    int sum = getMaxArea(newarr, n);
    for(int i=1; i<m; i++)
    {
        for(int j=0; j<n; j++)
        {
            if(arr[i][j] == 1)
            {
                newarr[j] = newarr[j] + arr[i][j];
            }
            else
            {
                newarr[j] = arr[i][j];
            }
        }
        int ans = getMaxArea(newarr, n);
        sum = max(sum, ans);
    }
    return sum;
}

/// Largest rectangular sub-matrix whose sum is 0

/// Space Complexity - O(n^2) 
/// Time Complexity - O(n^4)
int largestZeroSumSubmatrix(vector<vector<int>>& mat) 
{
    int R = mat.size();
    int C = mat[0].size();
    int maxArea = 0;

    // Fix top row
    for (int top = 0; top < R; top++) 
    {
        vector<int> temp(C, 0);

        // Fix bottom row
        for (int bottom = top; bottom < R; bottom++) 
        {

            // Compress columns
            for (int col = 0; col < C; col++) 
            {
                temp[col] += mat[bottom][col];
            }

            // Find largest zero-sum subarray in temp[]
            unordered_map<int, int> mp;
            mp[0] = -1;

            int prefixSum = 0;
            for (int col = 0; col < C; col++) 
            {
                prefixSum += temp[col];

                if (mp.count(prefixSum)) 
                {
                    int width = col - mp[prefixSum];
                    int height = bottom - top + 1;
                    maxArea = max(maxArea, width * height);
                } 
                else 
                {
                    mp[prefixSum] = col;
                }
            }
        }
    }
    return maxArea;
}

/// Max Sum of Rectangle No Larger Than K

/// Space Complexity - O(n) 
/// Time Complexity - O(n^4 * logn)
int maxSumSubmatrix(vector<vector<int>>& mat, int k)
{
    int n = mat.size();
    int m = mat[0].size();

    int max_sum = INT_MIN;

    for(int i=0; i<n; i++)
    {
        vector<int> arr(m, 0);
        for(int r=i; r<n; r++)
        {
            for(int c=0; c<m; c++)
            {
                arr[c] += mat[r][c];
            }
            set<int> st;
            st.insert(0);
            int curr_sum = 0;

            for(int val : arr)
            {
                curr_sum += val;
                auto it = st.lower_bound(curr_sum - k);
                if(it != st.end())
                {
                    max_sum = max(max_sum, curr_sum - *it);
                }
                st.insert(curr_sum);
            }
        }
    }
    return max_sum;
}

/// Find Valid Matrix Given Row and Column Sums

/// Space Complexity - O(n^2) 
/// Time Complexity - O(n^2)
vector<vector<int>> restoreMatrix(vector<int>& rsum, vector<int>& csum)
{
    int n = rsum.size();
    int m = csum.size();
    vector<vector<int>> mat(n, vector<int>(m, 0));

    for(int i=0; i<n; i++)
    {
        for(int j=0; j<m; j++)
        {
            int temp = min(rsum[i], csum[j]);
            mat[i][j] = temp;
            rsum[i] -= temp;
            csum[j] -= temp;
        }
    }
    return mat;
}

/// Spiral Matrix III

/// Space Complexity - O(n * m) 
/// Time Complexity - O(n * m)
vector<vector<int>> spiralMatrixIII(int n, int m, int row, int col)
{
    vector<vector<int>> ans;
    vector<vector<bool>> visited(n, vector<bool>(m, false));

    ans.push_back({row, col});

    int len = 0;
    int d = 0;

    vector<int> dir = {0, 1, 0, -1, 0};

    int i = 1;
    int size = n * m;
    while(i < size)
    {
        if(d == 0 || d == 2)
        {
            len++;
        }

        for(int k=0; k<len; k++)
        {
            row += dir[d];
            col += dir[d + 1];

            if(row >= 0 && row < n && col >= 0 && col < m)
            {
                ans.push_back({row, col});
                i++;
            }
        }

        d = (d + 1) % 4;
    }
    return ans;
}

/// Largest Sub matrix With Rearrangements

/// Space Complexity - O(n) 
/// Time Complexity - O(n^2 + n^2logn)
int largestSubmatrix(vector<vector<int>>& mat)
{
    int n = mat.size();
    int m = mat[0].size();
    vector<int> height(m, 0);
    int max_area = 0;

    for(int i=0; i<n; i++)
    {
        for(int j=0; j<m; j++)
        {
            if(mat[i][j] == 1)
            {
                height[j]++;
            }
            else
            {
                height[j] = 0;
            }
        }
        vector<int> sorted_height = height;
        sort(sorted_height.begin(), sorted_height.end());

        for(int j=0; j<m; j++)
        {
            int curr_area = sorted_height[j] * (m - j);
            max_area = max(max_area, curr_area);
        }
    }
    return max_area;
}

/// Find a safe walk to a grid

/// Space Complexity - O(n * m * health) 
/// Time Complexity - O(n * m * health)
bool Find_Safe_Path(int x, int y, vector<vector<int>>& grid, int health, vector<vector<bool>>& visited, vector<vector<vector<int>>>& dp)
{
    if(x < 0 || y < 0 || x >= grid.size() || y >= grid[0].size() || visited[x][y] == true || health <= 0)
    {
        return false;
    }
    if(x == grid.size() - 1 && y == grid[0].size() - 1)
    {
        return health - grid[x][y] > 0 ? true : false;
    }
    if(dp[x][y][health] != -1)
    {
        return dp[x][y][health];
    }
    visited[x][y] = true;
    bool up = Find_Safe_Path(x - 1, y, grid, health - grid[x][y], visited, dp);
    bool down = Find_Safe_Path(x + 1, y, grid, health - grid[x][y], visited, dp);
    bool left = Find_Safe_Path(x, y - 1, grid, health - grid[x][y], visited, dp);
    bool right = Find_Safe_Path(x, y + 1, grid, health - grid[x][y], visited, dp);
    visited[x][y] = false;
    return dp[x][y][health] = (up || down || left || right);
}

bool findSafeWalk(vector<vector<int>>& grid, int health)
{
    int n = grid.size();
    int m = grid[0].size();
    vector<vector<bool>> visited(n, vector<bool>(m, false));
    vector<vector<vector<int>>> dp(n, vector<vector<int>>(m, vector<int>(health + 1, -1)));
    return Find_Safe_Path(0, 0, grid, health, visited, dp);      
}

/// Word Boggle Problem

/// Space Complexity - O(26 × wordsCount × lengthOfWord + lengthOfWord) 
/// Time Complexity - O(wordsCount * lengthOfWord + n * m * 8^lengthOfWord)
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
    int ch;
    if(temp[0] >= 'a' && temp[0] <= 'z')
    {
        ch = temp[0] - 'a';
    }
    else
    {
        ch = temp[0] - 'A';
    }
    if(root->child[ch] == NULL)
    {
        root->child[ch] = new TrieNode();
    }
    Insert_In_Trie(root->child[ch], temp.substr(1));
}

void Try_To_Find_Word(vector<vector<char>>& board, int i, int j, int n, int m, TrieNode* root, vector<string>& ans, string str)
{
    if(root->isTerminal == true)
    {
        ans.push_back(str);
        root->isTerminal = false;
    }
    if(i < 0 || j < 0 || i >= n || j >= m)
    {
        return;
    }
    int ch;
    if(board[i][j] >= 'a' && board[i][j] <= 'z')
    {
        ch = board[i][j] - 'a';
    }
    else
    {
        ch = board[i][j] - 'A';
    }
    if(board[i][j] == '$' || root->child[ch] == NULL)
    {
        return;
    }
    root = root->child[ch];
    char curr = board[i][j];
    board[i][j] = '$';
    Try_To_Find_Word(board, i - 1, j - 1, n, m, root, ans, str + curr);
    Try_To_Find_Word(board, i - 1, j, n, m, root, ans, str + curr);
    Try_To_Find_Word(board, i - 1, j + 1, n, m, root, ans, str + curr);
    Try_To_Find_Word(board, i, j - 1, n, m, root, ans, str + curr);
    Try_To_Find_Word(board, i, j + 1, n, m, root, ans, str + curr);
    Try_To_Find_Word(board, i + 1, j - 1, n, m, root, ans, str + curr);
    Try_To_Find_Word(board, i + 1, j, n, m, root, ans, str + curr);
    Try_To_Find_Word(board, i + 1, j + 1, n, m, root, ans, str + curr);
    board[i][j] = curr;
}

vector<string> Word_Boggle_Problem(vector<vector<char>>& board, vector<string>& dict)
{
    vector<string> ans;
    TrieNode* head = new TrieNode();
    int size = dict.size();
    for(int i=0; i<size; i++)
    {
        Insert_In_Trie(head, dict[i]);
    }
    int n = board.size();
    int m = board[0].size();
    string str = "";
    for(int i=0; i<n; i++)
    {
        for(int j=0; j<m; j++)
        {
            Try_To_Find_Word(board, i, j, n, m, head, ans, str);
        }
    }
    return ans;
}

/// Replace O's with X's

/// Space Complexity - O(1) 
/// Time Complexity - O(n * m)
void Get_Blocked_Path(vector<vector<char>>& mat, int i, int j, int n, int m)
{
   if(i < 0 || j < 0 || i >= n || j >= m || mat[i][j] != 'O')
   {
       return;
   }
   mat[i][j] = 'B';
   Get_Blocked_Path(mat, i + 1, j, n, m);
   Get_Blocked_Path(mat, i - 1, j, n, m);
   Get_Blocked_Path(mat, i, j + 1, n, m);
   Get_Blocked_Path(mat, i, j - 1, n, m);
}

vector<vector<char>> fill(int n, int m, vector<vector<char>> mat)
{
    for(int i=0; i<n; i++)
    {
        for(int j=0; j<m; j++)
        {
            if(i == 0 || i == n - 1 || j == 0 || j == m - 1)
            {
                Get_Blocked_Path(mat, i, j, n, m);
            }
        }
    }

    for(int i=0; i<n; i++)
    {
        for(int j=0; j<m; j++)
        {
            if(mat[i][j] == 'B')
            {
                mat[i][j] = 'O';
            }
            else if(mat[i][j] == 'O')
            {
                mat[i][j] = 'X';
            }
        }
    }
    return mat;
}

/// Find All Groups of Farmland

/// Space Complexity - O(n^2) 
/// Time Complexity - O(n^2)
int max_corr[2];
int min_corr[2];
void Get_Farm_Land(int i, int j, vector<vector<int>>& land)
{
    int n = land.size();
    int m = land[0].size();
    if(i < 0 || j < 0 || i == n || j == m || land[i][j] == 0)
    {
        return;
    }
    max_corr[0] = max(max_corr[0], i);
    max_corr[1] = max(max_corr[1], j);
    min_corr[0] = min(min_corr[0], i);
    min_corr[1] = min(min_corr[1], j);
    land[i][j] = 0;
    Get_Farm_Land(i + 1, j, land);
    Get_Farm_Land(i - 1, j, land);
    Get_Farm_Land(i, j + 1, land);
    Get_Farm_Land(i, j - 1, land);
}

vector<vector<int>> findFarmland(vector<vector<int>>& land)
{
    int n = land.size();
    int m = land[0].size();
    vector<vector<int>> res;

    for(int i=0; i<n; i++)
    {
        for(int j=0; j<m; j++)
        {
            if(land[i][j] == 1)
            {
                max_corr[0] = i;
                max_corr[1] = j;
                min_corr[0] = i;
                min_corr[1] = j;
                Get_Farm_Land(i, j, land);
                res.push_back({min_corr[0], min_corr[1], max_corr[0], max_corr[1]});
            }
        }
    }
    return res;
}

/// Largest sub square surrounded by X

/// Space Complexity - O(n^2) 
/// Time Complexity - O(n^2)
int largestSubsquare(int n, vector<vector<char>> mat)
{
    vector<vector<pair<int,int>>> arr(n, vector<pair<int,int>>(n, make_pair(0, 0)));
    for(int i=0; i<n; i++)
    {
        for(int j=0; j<n; j++)
        {
            if(mat[i][j] == 'X')
            {
                if(i == 0 && j == 0)
                {
                    arr[i][j] = make_pair(1, 1);
                }
                if(i == 0)
                {
                    arr[i][j] = make_pair(1, arr[i][j - 1].second + 1);
                }
                else if(j == 0)
                {
                    arr[i][j] = make_pair(arr[i - 1][j].first + 1, 1);
                }
                else
                {
                    arr[i][j] = make_pair(arr[i - 1][j].first + 1, arr[i][j - 1].second + 1);
                }
            }

        }
    }
    int ans = INT_MIN;
    for(int i=n-1; i>=0; i--)
    {
        for(int j=n-1; j>=0; j--)
        {
            if(mat[i][j] == 'X')
            {
                int size = min(arr[i][j].first, arr[i][j].second);
                if(ans > size)
                {
                    continue;
                }
                for(int k=size; k>=1; k--)
                {
                    int left = arr[i][j - k + 1].first;
                    int top = arr[i - k + 1][j].second;
                    if(left >= k && top >= k)
                    {
                        ans = max(ans, k);
                        break;
                    }
                }
            }
        }
    }
    return ans == INT_MIN ? 0 : ans;
}

/// Out of Boundary Paths

/// Space Complexity - O(n * m * moves) 
/// Time Complexity - O(n * m * moves)
int Get_All_Paths(int n, int m, int moves, int i, int j, vector<vector<vector<int>>>& dp)
{
    if(i < 0 || i >= n || j < 0 || j >= m)
    {
        return 1;
    }

    if(moves <= 0)
    {
        return 0;
    }

    if(dp[i][j][moves] != -1)
    {
        return dp[i][j][moves];
    }

    long long res = 0;

    res += Get_All_Paths(n, m, moves - 1, i + 1, j, dp);
    res += Get_All_Paths(n, m, moves - 1, i - 1, j, dp);
    res += Get_All_Paths(n, m, moves - 1, i, j + 1, dp);
    res += Get_All_Paths(n, m, moves - 1, i, j - 1, dp);

    return dp[i][j][moves] = res;
}

/// Number of Enclaves

/// Space Complexity - O(n * m) 
/// Time Complexity - O(n * m)
bool Check_Boundary_Directions(vector<vector<int>>& grid, int i, int j, int n, int m, vector<vector<bool>>& visit, int& ans)
{
    if(i == 0 || j == 0 || i == n - 1 || j == m - 1)
    {
        return false;
    }
    ans = ans + 1;
    visit[i][j] = true;
    bool res = true;
    for(int k=0; k<4; k++)
    {
        int r_idx = i + dir[k][0];
        int c_idx = j + dir[k][1];

        if(r_idx >= 0 && r_idx < n && c_idx >= 0 && c_idx < m && visit[r_idx][c_idx] == false && grid[r_idx][c_idx] == 1)
        {
            res = res & Check_Boundary_Directions(grid, r_idx, c_idx, n, m, visit, ans);
        }
    }
    return res;
}

int numEnclaves(vector<vector<int>>& grid)
{
    int count = 0;
    int n = grid.size();
    int m = grid[0].size();
    vector<vector<bool>> visit(n, vector<bool>(m, false));
    for(int i=0; i<n; i++)
    {
        for(int j=0; j<m; j++)
        {
            if(grid[i][j] == 1 && visit[i][j] == false)
            {
                int ans = 0;
                if(Check_Boundary_Directions(grid, i, j, n, m, visit, ans) == true)
                {
                    count += ans;
                }
            }
        }
    }
    return count;
}

/// Game Of Life

/// Space Complexity - O(8 * 2) 
/// Time Complexity - O(n * m * 8)
void gameOfLife(vector<vector<int>>& board)
{
    vector<vector<int>> adj = {{-1, -1}, {-1, 0}, {-1, 1}, {0, -1}, {0, 1}, {1, -1}, {1, 0}, {1, 1}};
    int n = board.size();
    int m = board[0].size();
    for(int i=0; i<n; i++)
    {
        for(int j=0; j<m; j++)
        {
            int count = 0;
            for(auto x : adj)
            {
                int a = x[0] + i;
                int b = x[1] + j;
                if(a >= 0 && a < n && b >= 0 && b < m && (board[a][b] == 1 || board[a][b] == 2))
                {
                    count++;
                }
            }
            if(board[i][j] == 1)
            {
                if(count < 2 || count > 3)
                {
                    board[i][j] = 2;
                }

            }
            else if(board[i][j] == 0)
            {
                if(count == 3)
                {
                    board[i][j] = 3;
                }
            }
        }
    }

    for(int i=0; i<n; i++)
    {
        for(int j=0; j<m; j++)
        {
            if(board[i][j] == 2)
            {
                board[i][j] = 0;
            }
            if(board[i][j] == 3)
            {
                board[i][j] = 1;
            }
        }
    }
    return;
}

/// Contain Virus

/// Space Complexity - O(n * m)
/// Time Complexity - O(D * n * m) where D = number of iterations (days) until virus is contained.
void containVirusDFS(vector<vector<int>>& grid, vector<vector<bool>>& visited, int x, int y, unordered_set<int>& region, unordered_set<int>& frontier, int& walls) 
{
    int n = grid.size();
    int m = grid[0].size();

    visited[x][y] = true;
    region.insert(x * m + y);

    for (auto& d : dir) 
    {
        int nx = x + d[0];
        int ny = y + d[1];

        if (nx >= 0 && ny >= 0 && nx < n && ny < m) 
        {
            if (grid[nx][ny] == 0) 
            {
                frontier.insert(nx * m + ny);
                walls++;
            }
            else if (grid[nx][ny] == 1 && !visited[nx][ny]) 
            {
                containVirusDFS(grid, visited, nx, ny, region, frontier, walls);
            }
        }
    }
}

int containVirus(vector<vector<int>>& grid) 
{
    int n = grid.size();
    int m = grid[0].size();
    int totalWalls = 0;

    while (true) 
    {
        vector<unordered_set<int>> regions;
        vector<unordered_set<int>> frontiers;
        vector<int> walls;
        vector<vector<bool>> visited(n, vector<bool>(m, false));

        // Find all regions
        for (int i = 0; i < n; i++) 
        {
            for (int j = 0; j < m; j++) 
            {
                if (grid[i][j] == 1 && !visited[i][j]) 
                {
                    unordered_set<int> region;
                    unordered_set<int> frontier;
                    int wallCount = 0;

                    containVirusDFS(grid, visited, i, j, region, frontier, wallCount);

                    regions.push_back(region);
                    frontiers.push_back(frontier);
                    walls.push_back(wallCount);
                }
            }
        }

        if (regions.empty()) break;

        // Find region with maximum frontier
        int maxIndex = 0;
        for (int i = 1; i < frontiers.size(); i++) 
        {
            if (frontiers[i].size() > frontiers[maxIndex].size()) 
            {
                maxIndex = i;
            }
        }

        totalWalls += walls[maxIndex];

        // Quarantine the most dangerous region
        for (int cell : regions[maxIndex]) 
        {
            int x = cell / m;
            int y = cell % m;
            grid[x][y] = -1;
        }

        // Spread the virus from other regions
        for (int i = 0; i < regions.size(); i++) 
        {
            if (i == maxIndex) continue;
            for (int cell : frontiers[i]) 
            {
                int x = cell / m;
                int y = cell % m;
                grid[x][y] = 1;
            }
        }
    }

    return totalWalls;
}


/// Number of Palindromic paths in a Matrix

/// Space Complexity - O(n^4) 
/// Time Complexity - O(n^4)
int Count_Palindromic_Path(vector<vector<char>>& mat, int si, int sj, int ei, int ej, vector<vector<vector<vector<int>>>>& dp)
{
    if(si >= mat.size() || sj >= mat[0].size() || ei < 0 || ej < 0 || mat[si][sj] != mat[ei][ej])
    {
        return 0;
    }

    if((si == ei && sj == ej) || (si == ei && (ej - sj) == 1) || (sj == ej && (ei - si) == 1))
    {
        return 1;
    }

    if(dp[si][sj][ei][ej] != -1)
    {
        return dp[si][sj][ei][ej];
    }

    int count = 0;
    count += Count_Palindromic_Path(mat, si, sj + 1, ei, ej - 1, dp);
    count += Count_Palindromic_Path(mat, si, sj + 1, ei - 1, ej, dp);
    count += Count_Palindromic_Path(mat, si + 1, sj, ei, ej - 1, dp);
    count += Count_Palindromic_Path(mat, si + 1, sj, ei - 1, ej, dp);

    return dp[si][sj][ei][ej] = count;
}

int countPalindromicPaths(vector<vector<char>> mat)
{
    int n = mat.size();
    int m = mat[0].size();
    vector<vector<vector<vector<int>>>> dp(n, vector<vector<vector<int>>>(m, vector<vector<int>>(n, vector<int>(m, -1))));

    return Count_Palindromic_Path(mat, 0, 0, n - 1, m - 1, dp);
}

/// Map of Highest Peak

/// Space Complexity - O(n^2) 
/// Time Complexity - O(n^2)
vector<vector<int>> highestPeak(vector<vector<int>>& isWater)
{
    int n = isWater.size();
    int m = isWater[0].size();
    queue<pair<int, int>> q;
    vector<vector<int>> visit(n, vector<int>(m, 0));

    for(int i=0; i<n; i++)
    {
        for(int j=0; j<m; j++)
        {
            if(isWater[i][j] == 1)
            {
                isWater[i][j] = 0;
                q.push({i, j});
                visit[i][j] = 1;
            }
        }
    }

    while (q.size() != 0)
    {
        auto p = q.front();
        q.pop();
        int i = p.first;
        int j = p.second;
        if((i + 1) < n && visit[i + 1][j] == 0)
        {
            isWater[i + 1][j] = isWater[i][j] + 1;
            visit[i + 1][j] = 1;
            q.push({i + 1, j});
        }
        if((i - 1) >= 0 && visit[i - 1][j] == 0)
        {
            isWater[i - 1][j] = isWater[i][j] + 1;
            visit[i - 1][j] = 1;
            q.push({i - 1, j});
        }
        if((j - 1) >= 0 && visit[i][j - 1] == 0)
        {
            isWater[i][j - 1] = isWater[i][j] + 1;
            visit[i][j - 1] = 1;
            q.push({i, j - 1});
        }
        if((j + 1) < m && visit[i][j + 1] == 0)
        {
            isWater[i][j + 1] = isWater[i][j] + 1;
            visit[i][j + 1] = 1;
            q.push({i, j + 1});
        }
    }
    return isWater;
}

/// Maximum Number of Points with Cost

/// Space Complexity - O(n) 
/// Time Complexity - O(n^2)
long long maxPoints(vector<vector<int>>& grid)
{
    int n = grid.size();
    int m = grid[0].size();
    long long prev[m];

    for(int j=0; j<m; j++)
    {
        prev[j] = grid[0][j];
    }

    for(int i=1; i<n; i++)
    {
        long long L_max[m];
        L_max[0] = prev[0];
        for(int k=1; k<m; k++)
        {
			L_max[k] = max(L_max[k - 1] - 1, prev[k]);
		}

        long long R_max[m];
        R_max[m - 1] = prev[m - 1];
        for(int k=m-2; k>=0; k--)
        {
			R_max[k] = max(R_max[k + 1] - 1, prev[k]);
		}

        long long curr[m];
        for(int j=0; j<m; j++)
        {
            curr[j] = grid[i][j] + max(L_max[j], R_max[j]);
            prev[j] = curr[j];
        }
    }
    return *max_element(prev, prev + m);
}

/// Last Day Where You Can Still Cross

/// Space Complexity - O(n * n) 
/// Time Complexity - O(cells.length * row * col)
int latestDayToCross(int row, int col, vector<vector<int>>& cells) 
{
    int left = 1;
    int right = cells.size();
    int ans = 0;

    while (left <= right) 
    {
        int mid = left + (right - left) / 2;
        if (canWalk(cells, row, col, mid)) 
        {
            ans = mid;
            left = mid + 1;
        } 
        else 
        {
            right = mid - 1;
        }
    }

    return ans;
}

bool canWalk(vector<vector<int>>& cells, int row, int col, int dayAt) 
{
    vector<vector<int>> grid(row, vector<int>(col, 0));

    // Flood cells up to dayAt
    for (int i = 0; i < dayAt; i++) 
    {
        grid[cells[i][0] - 1][cells[i][1] - 1] = 1;
    }

    queue<pair<int,int>> bfs;

    // Start from top row
    for (int c = 0; c < col; c++) 
    {
        if (grid[0][c] == 0) {
            bfs.push({0, c});
            grid[0][c] = 1; // mark visited
        }
    }

    while (!bfs.empty()) 
    {
        auto [r, c] = bfs.front();
        bfs.pop();

        if (r == row - 1) 
        {
            return true;
        }

        for (auto& d : dir) 
        {
            int nr = r + d[0];
            int nc = c + d[1];

            if (nr < 0 || nr >= row || nc < 0 || nc >= col || grid[nr][nc] == 1) 
            {
                continue;
            }

            grid[nr][nc] = 1;
            bfs.push({nr, nc});
        }
    }

    return false;
}

/// Max Increase to Keep City Skyline

/// Space Complexity - O(n) 
/// Time Complexity - O(n^2)
int maxIncreaseKeepingSkyline(vector<vector<int>>& grid)
{
    int res = 0;
    int n = grid.size();
    int m = grid[0].size();

    vector<int> row(n, 0);
    vector<int> col(m, 0);

    for(int i=0; i<n; i++)
    {
        for(int j=0; j<m; j++)
        {
            row[i] = max(row[i], grid[i][j]);
            col[j] = max(col[j], grid[i][j]);
        }
    }

    for(int i=0; i<n; i++)
    {
        for(int j=0; j<m; j++)
        {
            res += min(row[i], col[j]) - grid[i][j];
        }
    }

    return res;
}

/// Making A Large Island

/// Space Complexity - O(n^2) 
/// Time Complexity - O(n^2)
int m, n;
unordered_map<int, int> componentSize;

int largestIsland(vector<vector<int>>& grid)
{
    m = grid.size(); n = grid[0].size();
    int ans = 0, nextColor = 2;

    for (int r = 0; r < m; ++r) 
    {
        for (int c = 0; c < n; ++c) 
        {
            if (grid[r][c] != 1) continue; // Only paint when it's an island cell
            paint(grid, r, c, nextColor++);
            ans = max(ans, componentSize[nextColor - 1]);
        }
    }

    for (int r = 0; r < m; ++r) 
    {
        for (int c = 0; c < n; ++c) 
        {
            if (grid[r][c] != 0) continue; // Skip non-empty cell
            unordered_set<int> neighborColors;

            for (int i = 0; i < 4; ++i) 
            {
                int nr = r + dir[i], nc = c + DIR[i+1];
                if (nr < 0 || nr == m || nc < 0 || nc == n || grid[nr][nc] == 0) continue;
                neighborColors.insert(grid[nr][nc]);
            }
            int sizeFormed = 1;
            for (int color : neighborColors) sizeFormed += componentSize[color];
            ans = max(ans, sizeFormed);
        }
    }
    return ans;
}

void paint(vector<vector<int>>& grid, int r, int c, int color) 
{
    if (r < 0 || r == m || c < 0 || c == n || grid[r][c] != 1) return;
    grid[r][c] = color;
    componentSize[color] += 1;
    for (int i = 0; i < 4; ++i) paint(grid, r + DIR[i], c + DIR[i+1], color);
}

/// Count Square Submatrices with All Ones

/// Space Complexity - O(n^2) 
/// Time Complexity - O(n^2)
int countSquares(vector<vector<int>>& mat) 
{
    int n = mat.size();
    int m = mat[0].size();
    int res = 0;
    vector<vector<int>> dp(n, vector<int>(m, 0));
        
    for(int i=0; i<n; i++)
    {
        if(mat[i][0] == 1)
        {
            dp[i][0] = 1;
            res++;
        }
    } 
    for(int j=1; j<m; j++)
    {
        if(mat[0][j] == 1)
        {
            dp[0][j] = 1;
            res++;
        }
    }
        
    for(int i=1; i<n; i++)
    {
        for(int j=1; j<m; j++)
        {
            if(mat[i][j] == 1)
            {
                dp[i][j] = 1 + min({dp[i][j - 1], dp[i - 1][j - 1], dp[i - 1][j]});
            }
            res += dp[i][j];                    
        }
    }
    return res;
}

/// Probability of Knight

/// Space Complexity - O(n^2) 
/// Time Complexity - O(n^2 * k)
bool Is_Path_Possible(int n, int i, int j)
{
    if(i < 0 || j < 0 || i >= n || j >= n)
    {
        return false;
    }
    return true;
}

double findProb(int n, int i, int j, int steps)
{
    vector<vector<double>> curr(n, vector<double> (n, 0));
    vector<vector<double>> next(n, vector<double> (n, 0));
    curr[i][j] = 1;
    for(int k=0; k<steps; k++)
    {
        for(int i=0; i<n; i++)
        {
            for(int j=0; j<n; j++)
            {
                if(curr[i][j] != 0)
                {
                    if(Is_Path_Possible(n, i - 2, j - 1) == true)
                    {
                        next[i - 2][j - 1] += curr[i][j] / 8;
                    }
                    if(Is_Path_Possible(n, i - 2, j + 1) == true)
                    {
                        next[i - 2][j + 1] += curr[i][j] / 8;
                    }
                    if(Is_Path_Possible(n, i - 1, j - 2) == true)
                    {
                        next[i - 1][j - 2] += curr[i][j] / 8;
                    }
                    if(Is_Path_Possible(n, i - 1, j + 2) == true)
                    {
                        next[i - 1][j + 2] += curr[i][j] / 8;
                    }
                    if(Is_Path_Possible(n, i + 1, j - 2) == true)
                    {
                        next[i + 1][j - 2] += curr[i][j] / 8;
                    }
                    if(Is_Path_Possible(n, i + 1, j + 2) == true)
                    {
                        next[i + 1][j + 2] += curr[i][j] / 8;
                    }
                    if(Is_Path_Possible(n, i + 2, j - 1) == true)
                    {
                        next[i + 2][j - 1] += curr[i][j] / 8;
                    }
                    if(Is_Path_Possible(n, i + 2, j + 1) == true)
                    {
                        next[i + 2][j + 1] += curr[i][j] / 8;
                    }
                }
            }
        }
        for(int i=0; i<n; i++)
        {
            for(int j=0; j<n; j++)
            {
                curr[i][j] = next[i][j];
                next[i][j] = 0;
            }
        }
    }

    double res = 0;
    for(int i=0; i<n; i++)
    {
        for(int j=0; j<n; j++)
        {
            res += curr[i][j];
        }
    }
    return res;
}

/// Knight Dialer

/// Space Complexity - O(n * 4 * 3) 
/// Time Complexity - O(n * 4 * 3)
int dp[5001][5][4];

int Get_Possible_Numbers(int n, int i, int j)
{
    if(i < 0 || i >= 4 || j < 0 || j >= 3 || (i == 3 && j != 1))
    {
        return 0;
    }
    if(n == 0)
    {
        return 1;
    }
    if(dp[n][i][j] != -1)
    {
        return dp[n][i][j];
    }

    int res = 0;

    res += Get_Possible_Numbers(n - 1, i + 2, j + 1);
    res += Get_Possible_Numbers(n - 1, i - 2, j + 1);
    res += Get_Possible_Numbers(n - 1, i + 2, j - 1);
    res += Get_Possible_Numbers(n - 1, i - 2, j - 1);

    res += Get_Possible_Numbers(n - 1, i + 1, j + 2);
    res += Get_Possible_Numbers(n - 1, i - 1, j + 2);
    res += Get_Possible_Numbers(n - 1, i + 1, j - 2);
    res += Get_Possible_Numbers(n - 1, i - 1, j - 2);

    return dp[n][i][j] = res;
}

int knightDialer(int n)
{
    int res = 0;
    memset(dp, -1, sizeof(dp));

    n = n - 1;
    for(int i=0; i<4; i++)
    {
        for(int j=0; j<3; j++)
        {
            res += Get_Possible_Numbers(n, i, j);
        }
    }
    return res;
}

/// Maximum Non Negative Product in a Matrix

/// Space Complexity - O(n^2) 
/// Time Complexity - O(n^2)
pair<long long, long long> helper(int row, int col, vector<vector<int>>& grid) 
{
    int m = grid.size();
    int n = grid[0].size();

    // Boundary conditions
    if (row < 0 || row >= m || col < 0 || col >= n) 
    {
        return {LLONG_MAX, LLONG_MIN};
    }

    // Base case
    if (row == m - 1 && col == n - 1) 
    {
        return {grid[m - 1][n - 1], grid[m - 1][n - 1]};
    }

    auto down = helper(row + 1, col, grid);
    auto right = helper(row, col + 1, grid);

    long long downMin = down.first;
    long long downMax = down.second;
    long long rightMin = right.first;
    long long rightMax = right.second;

    long long minRes, maxRes;

    if (grid[row][col] < 0) 
    {
        minRes = grid[row][col] * max(rightMax, downMax);
        maxRes = grid[row][col] * min(downMin, rightMin);
    } 
    else 
    {
        minRes = grid[row][col] * min(downMin, rightMin);
        maxRes = grid[row][col] * max(rightMax, downMax);
    }

    return {minRes, maxRes};
}

/// Snake And Ladder Problem

/// Space Complexity - O(31) 
/// Time Complexity - O(31)
int Snake_And_Ladder(int n, vector<int> arr)
{
    unordered_map<int, int> mp;
    for(int i=0; i<2*n; i+=2)
    {
        mp[arr[i]] = arr[i + 1];
    }

    vector<bool> visited(31, false);
    visited[1] = true;

    queue<int> q;
    q.push(1);

    int steps = 0;

    while(q.size() != 0)
    {
        int n = q.size();
        for(int i=0; i<n; i++)
        {
            int pos = q.front();
            q.pop();
            if(pos == 30)
            {
                return steps;
            }
            for(int j=1; j<=6; j++)
            {
                if(pos + j > 30)
                {
                    break;
                }
                if(visited[pos + j] == false)
                {
                    visited[pos + j] = true;
                    if(mp.find(pos + j) == mp.end())
                    {
                        q.push(pos + j);
                    }
                    else
                    {
                        q.push(mp[pos + j]);
                    }
                }
            }
        }
        steps++;
    }
    return -1;
}

/// Where Will the Ball Fall

/// Space Complexity - O(1) 
/// Time Complexity - O(n * m)
bool Is_Valid(int i, int j, int n, int m)
{
    if(i < 0 || j < 0 || i >= n || j >= m)
    {
        return false;
    }
    return true;
}

void Find_Ball_Helper(int i, int j, vector<vector<int>>& grid, int& col, int n, int m)
{
    if(i >= grid.size())
    {
        col = j;
        return;
    }

    if(grid[i][j] == 1 && Is_Valid(i, j + 1, n, m) == true && grid[i][j + 1] == 1)
    {
        Find_Ball_Helper(i + 1, j + 1, grid, col, n, m);
    }
    else if(grid[i][j] == -1 && Is_Valid(i, j - 1, n, m) == true && grid[i][j - 1] == -1)
    {
        Find_Ball_Helper(i + 1, j - 1, grid, col, n, m);
    }
}

vector<int> findBall(vector<vector<int>>& grid)
{
    int n = grid.size();
    int m = grid[0].size();
    vector<int> ans(m, -1);

    for(int j=0; j<m; j++)
    {
        int col = -1;
        Find_Ball_Helper(0, j, grid, col, n, m);
        ans[j] = col;
    }
    return ans;
}

/// Length of Longest V-Shaped Digonal Segment 

/// Space Complexity - O(n * m * 4 * min(m,n))
/// Time Complexity - O(n * m * 4 * 2) 
vector<vector<int>> DIRS = {
    {1, 1},   // ↘
    {1, -1},  // ↙
    {-1, -1}, // ↖
    {-1, 1}   // ↗
};

int m, n;
vector<vector<int>> grid;

// memo[row][col][canTurn][dir]
int memo[501][501][2][4];

int dfs(int r, int c, int dir, int canTurn, int need) 
{
    // move to next cell
    r += DIRS[dir][0];
    c += DIRS[dir][1];

    // boundary or value mismatch
    if (r < 0 || r >= m || c < 0 || c >= n || grid[r][c] != need)
        return 0;

    // memoized result
    int &res = memo[r][c][canTurn][dir];
    if (res != -1) return res;

    // continue straight
    res = dfs(r, c, dir, canTurn, 2 - need);

    // take one clockwise turn (only once)
    if (canTurn) 
    {
        int newDir = (dir + 1) % 4;
        res = max(res, dfs(r, c, newDir, 0, 2 - need));
    }

    return res = res + 1;
}

int lenOfVDiagonal(vector<vector<int>>& g) 
{
    grid = g;
    m = grid.size();
    n = grid[0].size();

    memset(memo, -1, sizeof(memo));

    int ans = 0;

    // start only from value = 1
    for (int i = 0; i < m; i++) 
    {
        for (int j = 0; j < n; j++) 
        {
            if (grid[i][j] == 1) 
            {
                for (int d = 0; d < 4; d++) 
                {
                    ans = max(ans, 1 + dfs(i, j, d, 1, 2));
                }
            }
        }
    }
    return ans;
}

/// Find Maximum Number Of Fruits Collected

/// Space Complexity - O(n^2) 
/// Time Complexity - O(n^2)
int maxCollectedFruits(vector<vector<int>>& fruits) 
{
    int n = fruits.size();
    const int NEG = -1e9;

    // 1️⃣ Diagonal sum (child from (0,0))
    int diagSum = 0;
    for (int i = 0; i < n; i++) 
    {
        diagSum += fruits[i][i];
    }

    // 2️⃣ DP for top-right child
    vector<vector<int>> dp1(n, vector<int>(n, NEG));
    dp1[0][n - 1] = fruits[0][n - 1];

    for (int row = 0; row < n - 1; row++)           // current row
    {
        for (int col = 0; col < n; col++)           // current column
        {
            // If this cell was never reachable, skip it
            if (dp1[row][col] == NEG) continue;

            int nextRow = row + 1;                  // must move down

            // Move down-left
            if (col - 1 >= 0 && col - 1 > nextRow) 
            {
                dp1[nextRow][col - 1] = max(dp1[nextRow][col - 1], dp1[row][col] + fruits[nextRow][col - 1]);
            }

            // Move straight down
            if (col > nextRow) 
            {
                dp1[nextRow][col] = max(dp1[nextRow][col], dp1[row][col] + fruits[nextRow][col]);
            }

            // Move down-right
            if (col + 1 < n && col + 1 > nextRow) 
            {
                dp1[nextRow][col + 1] = max(dp1[nextRow][col + 1], dp1[row][col] + fruits[nextRow][col + 1]);
            }
        }
    }

    // DP table for bottom-left child
    vector<vector<int>> dp2(n, vector<int>(n, NEG));
    dp2[n - 1][0] = fruits[n - 1][0];   // starting point

    for (int col = 0; col < n - 1; col++)        // move right
    {
        for (int row = 0; row < n; row++)
        {
            if (dp2[row][col] == NEG) continue;

            int nextCol = col + 1;

            // Move right-up
            if (row - 1 >= 0 && row - 1 > nextCol) 
            {
                dp2[row - 1][nextCol] = max(dp2[row - 1][nextCol], dp2[row][col] + fruits[row - 1][nextCol]);
            }

            // Move straight right
            if (row > nextCol) 
            {
                dp2[row][nextCol] = max(dp2[row][nextCol], dp2[row][col] + fruits[row][nextCol]);
            }

            // Move right-down
            if (row + 1 < n && row + 1 > nextCol) 
            {
                dp2[row + 1][nextCol] = max(dp2[row + 1][nextCol], dp2[row][col] + fruits[row + 1][nextCol]);
            }
        }
    }

    // 4️⃣ Combine results
    return diagSum + dp1[n - 1][n - 1] + dp2[n - 1][n - 1] - fruits[n - 1][n - 1];
}

/// Maximum Area of a Piece of Cake After Horizontal and Vertical Cuts

/// Space Complexity - O(n) 
/// Time Complexity - O(nlogn)
int maxArea(int h, int w, vector<int>& H_cuts, vector<int>& V_cuts)
{
    H_cuts.push_back(0);
    H_cuts.push_back(h);
    V_cuts.push_back(0);
    V_cuts.push_back(w);

    sort(H_cuts.begin(), H_cuts.end());
    sort(V_cuts.begin(), V_cuts.end());

    int length = 0;
    int width = 0;
    for(int i=1; i<H_cuts.size(); i++)
    {
        length = max(length, H_cuts[i] - H_cuts[i - 1]);
    }
    for(int i=1; i<V_cuts.size(); i++)
    {
        width = max(width, V_cuts[i] - V_cuts[i - 1]);
    }
    return (length * width);
}

/// Count maximum number of points on same line

/// Space Complexity - O(1) 
/// Time Complexity - O(n^2)
int maxPoints(int X[], int Y[],int N)
{
    int max_count = 0;

    for(int i=0; i<N; i++)
    {
        unordered_map<string, int> mp;

        int vertical_points = 0;
        int horizontal_points = 0;
        int overlapping_points = 0;

        int curr_max = 0;

        for(int j=i+1; j<N; j++)
        {
            int xdiff = X[j] - X[i];
            int ydiff = Y[j] - Y[i];
            int g = __gcd(ydiff, xdiff);

            if(ydiff == 0 && xdiff == 0)
            {
                overlapping_points++;
            }

            else if(ydiff == 0 && xdiff != 0)
            {
                horizontal_points++;
            }

            else if(ydiff != 0 && xdiff == 0)
            {
                vertical_points++;
            }
            else
            {
                xdiff = xdiff / g;
                ydiff = ydiff / g;

                string slope = to_string(xdiff) + '#' + to_string(ydiff);
                mp[slope]++;
                curr_max = max(curr_max, mp[slope]);
            }
        }
        curr_max =max({curr_max, horizontal_points, vertical_points});
        max_count = max(max_count, curr_max + overlapping_points + 1);
    }
    return max_count;
}

/// Minimum Cost to cut a board into squares

/// Space Complexity - O(n) 
/// Time Complexity - O(nlogn)
int minimumCostOfBreaking(vector<int> ver, vector<int> hori, int M, int N)
{
    sort(ver.begin(), ver.end());
    sort(hori.begin(), hori.end());

    int j = ver.size() - 1;
    int i = hori.size() - 1;

    int H_edge = 1;
    int V_edge = 1;

    int total_cost = 0;

    while(i >= 0 && j >= 0)
    {
        if(ver[j] >= hori[i])
        {
            total_cost += H_edge * ver[j];
            V_edge++;
            j--;
        }
        else
        {
            total_cost += V_edge * hori[i];
            H_edge++;
            i--;
        }
    }

    while(i >= 0)
    {
        total_cost += V_edge * hori[i];
        H_edge++;
        i--;
    }

    while(j >= 0)
    {
        total_cost += H_edge * ver[j];
        V_edge++;
        j--;
    }
    return total_cost;
}


/// Check If Grid Can Be Cut Into Sections

/// Space Complexity - O(n) 
/// Time Complexity - O(nlogn)
bool check(vector<vector<int>>& intervals) 
{
    sort(intervals.begin(), intervals.end());
        
    int sections = 0;
    int max_end = intervals[0][1];
        
    for (auto& interval : intervals) 
    {
        int start = interval[0];
        int end = interval[1];
        if (max_end <= start) 
        {
            sections++;
        }
        max_end = max(max_end, end);
    }

    return sections >= 2;
}
    
bool checkValidCuts(int n, vector<vector<int>>& rectangles)
{
    vector<vector<int>> x_intervals;
    vector<vector<int>> y_intervals;
    
    for(auto& rect : rectangles) 
    {
        x_intervals.push_back({rect[0], rect[2]});
        y_intervals.push_back({rect[1], rect[3]});
    }
    
    return check(x_intervals) || check(y_intervals);
}

/// Unique Path II

/// Space Complexity - O(n^2) 
/// Time Complexity - O(n^2)
int NumberOfPath(vector<vector<int>>& block, int n, int m)
{
    vector<vector<int>> dp(n, vector<int>(m, 0));

    for(int i=0; i<n; i++)
    {
        for(int j=0; j<m; j++)
        {
            if(i == 0 && j == 0)
            {
                dp[i][j] = 1;
            }
            else if(block[i][j] != 1)
            {
                int up_path = i > 0 ? dp[i - 1][j] : 0;
                int down_path = j > 0 ? dp[i][j - 1] : 0;
                dp[i][j] = up_path + down_path;
            }
        }
    }
    return dp[n - 1][m - 1];
}

/// Unique Path III

/// Space Complexity - O(1) 
/// Time Complexity - O(4^(n*m))
int dx[4] = {-1, 1, 0, 0};
int dy[4] = {0, 0, -1, 1};

int All_Unique_Paths(vector<vector<int>>& grid, int i, int j, int steps, int total_steps)
{
    if(i < 0 || j < 0 || i >= grid.size() || j >= grid[0].size() || grid[i][j] == -1)
    {
        return 0;
    }
    if(grid[i][j] == 2)
    {
        return steps == total_steps ? 1 : 0;
    }

    grid[i][j] = -1;
    int paths = 0;

    for(int k=0; k<4; k++)
    {
        int x = i + dx[k];
        int y = j + dy[k];
        paths += All_Unique_Paths(grid, x, y, steps + 1, total_steps);
    }

    grid[i][j] = 0;

    return paths;
}

int uniquePathsIII(vector<vector<int>>& grid)
{
    int si = 0;
    int sj = 0;
    int total_steps = 0;

    for(int i=0; i<grid.size(); i++)
    {
        for(int j=0; j<grid[0].size(); j++)
        {
            if(grid[i][j] == 1)
            {
                si = i;
                sj = j;
            }
            if(grid[i][j] != -1)
            {
                total_steps++;
            }
        }
    }
    return All_Unique_Paths(grid, si, sj, 1, total_steps);
}

/// Number of Unique Path To Reach From Top Leftmost Corner To Bottom Rightmost Corner With Exactly K Coins

/// Space Complexity - O(n^3) 
/// Time Complexity - O(2^n)
int dp1[101][101][101];

int Get_Path(vector<vector<int>>& arr, int sum, int i, int j)
{
    if(sum < 0 || i < 0 || j < 0)
    {
        return 0;
    }
    if(i == 0 && j == 0)
    {
        if(sum == arr[i][j])
        {
            return 1;
        }
        return 0;
    }
    if(dp1[i][j][sum] != -1)
    {
        return dp1[i][j][sum];
    }
    int paths = 0;
    paths = paths + Get_Path(arr, sum - arr[i][j], i - 1, j);
    paths = paths + Get_Path(arr, sum - arr[i][j], i, j - 1);
    return dp1[i][j][sum] = paths;
}

/// Path with maximum gold

/// Space Complexity - O(n^2) 
/// Time Complexity - O(4^n)
int Get_Maximum_Gold(vector<vector<int>>& grid, int i, int j, int n, int m, vector<vector<bool>>& visited)
{
    if(i < 0 || j < 0 || i >= n || j >= m || grid[i][j] == 0 || visited[i][j] == true)
    {
        return 0;
    }

    visited[i][j] = true;
    int temp = 0;

    for(int k=0; k<4; k++)
    {
        int n_x = i + dx[k];
        int n_y = j + dy[k];
        temp = max(temp, Get_Maximum_Gold(grid, n_x, n_y, n, m, visited));
    }

    visited[i][j] = false;
    return (grid[i][j] + temp);
}

int getMaximumGold(vector<vector<int>>& grid)
{
    int res = 0;
    int n = grid.size();
    int m = grid[0].size();
    vector<vector<bool>> visited(n, vector<bool>(m, false));

    for(int i=0; i<n; i++)
    {
        for(int j=0; j<m; j++)
        {
            if(grid[i][j] != 0)
            {
                res = max(res, Get_Maximum_Gold(grid, i, j, n, m, visited));
            }
        }
    }
    return res;
}

/// Minimum Cut Square

/// Space Complexity - O(n * m) 
/// Time Complexity - O(2^n) 
int minCutSquare(int a, int b)
{
    vector<vector<int>> dp(a + 1, vector<int>(b + 1, 0));

    for (int i = 1; i <= a; i++)
    {
        for (int j = 1; j <= b; j++)
        {
            // If already a square
            if (i == j)
            {
                dp[i][j] = 1;
            }
            else
            {
                dp[i][j] = INT_MAX;

                // Vertical cuts
                for (int k = 1; k < j; k++)
                {
                    dp[i][j] = min(dp[i][j], dp[i][k] + dp[i][j - k]);
                }

                // Horizontal cuts
                for (int k = 1; k < i; k++)
                {
                    dp[i][j] = min(dp[i][j], dp[k][j] + dp[i - k][j]);
                }
            }
        }
    }

    return dp[a][b];
}

/// Pacific Atlantic Water Flow

/// Space Complexity - O(n * m)
/// Time Complexity - O(4 * n * n * m)
void Find_Coordinates(vector<vector<int>>& height, vector<vector<int>>& visited, int i, int j, int last_height)
{
    if(i < 0 || j < 0 || i >= height.size() || j >= height[0].size() || visited[i][j] == 1 || last_height > height[i][j])
    {
        return;
    }
    visited[i][j] = 1;

    for(int k=0; i<4; i++)
    {
        Find_Coordinates(height, visited, i + dx[k], j + dy[k], height[i][j]);
    }
}

vector<vector<int>> pacificAtlantic(vector<vector<int>>& heights)
{
    vector<vector<int>> res;
    int n = heights.size();
    int m = heights[0].size();

    vector<vector<int>> pacific(n, vector<int> (m, 0));
    vector<vector<int>> atlantic(n, vector<int> (m, 0));

    for(int i=0; i<n; i++)
    {
        // visit pacific from first col
        Find_Coordinates(heights, pacific, i, 0, -1);

        // visit atlantic from last col
        Find_Coordinates(heights, atlantic, i, m -1, -1);
    }

    for(int j=0; j<m; j++)
    {
        // visit pacific from first row
        Find_Coordinates(heights, pacific, 0, j, -1);

        // visit atlantic from last row
        Find_Coordinates(heights, atlantic, n - 1, j, -1);
    }

    for(int i=0; i<n; i++)
    {
        for(int j=0; j<m; j++)
        {
            if(pacific[i][j] == 1 && atlantic[i][j] == 1)
            {
                res.push_back({i, j});
            }
        }
    }

    return res;
}

/// Trapping Rain Water II

/// Space Complexity - O(m * n)
/// Time Complexity - O(n * m * log(n * m)) 
int trapRainWater(vector<vector<int>>& arr)
{
    int n = arr.size();
    int m = arr[0].size();

    priority_queue<pair<int,pair<int,int>>, vector<pair<int,pair<int,int>>>, greater<pair<int,pair<int,int>>>> pq;
    vector<vector<bool>> visit(n, vector<bool>(m, false));

    for(int i=0; i<n; i++)
    {
        for(int j=0; j<m; j++)
        {
            if(i == 0 || j == 0 || i == n - 1 || j == m - 1)
            {
                pq.push({arr[i][j], {i,j}});
                visit[i][j] = true;
            }
        }
    }

    int water = 0;
    while(pq.size() != 0)
    {
        auto it = pq.top();
        pq.pop();
        int height = it.first;
        int x = it.second.first;
        int y = it.second.second;

        for(int k=0; k<4; k++)
        {
            int new_x = x + dx[k];
            int new_y = y + dy[k];

            if(new_x < 0 || new_y < 0 || new_x == n || new_y == m || visit[new_x][new_y] == true)
            {
                continue;
            }
            if(arr[new_x][new_y] < height)
            {
                water += height - arr[new_x][new_y];
                pq.push({height, {new_x,new_y}});
            }
            else
            {
                pq.push({arr[new_x][new_y], {new_x, new_y}});
            }
            visit[new_x][new_y] = true;
        }
    }
    return water;
}

/// Alphabet Board Path

/// Space Complexity - O(26 + 6 * 5) 
/// Time Complexity - O(targetLen * 26)
struct val
{
    public:
    int x;
    int y;
    string s;
};

void Alphabet_Board_Helper(char& ch, int& x, int& y, vector<string>& key, string& res, string move)
{
    vector<vector<bool>> visited(6, vector<bool>(5, false));
    queue<val> q;
    q.push({x, y, ""});
    visited[x][y] = true;

    while(q.size() != 0)
    {
        int X = q.front().x;
        int Y = q.front().y;
        string S = q.front().s;
        q.pop();

        if(key[X][Y] == ch)
        {
            S += '!';
            res += S;
            x = X;
            y = Y;
            return;
        }

        for(int i=0; i<4; i++)
        {
            int XD = dx[i] + X;
            int YD = dy[i] + Y;
            if(X >= 0 && Y >= 0 && X < 6 && Y < 5 && visited[XD][YD] == false && key[XD][YD] != '#')
            {
                visited[XD][YD] = true;
                S += move[i];
                q.push({XD, YD, S});
                S.pop_back();
            }
        }
    }
}

string alphabetBoardPath(string& target) 
{
    string res = "";
    int x = 0, y = 0;
    vector<string> key = { "abcde", "fghij", "klmno", "pqrst", "uvwxy", "z####" };
        
    for(char &ch: target)
    {
        Alphabet_Board_Helper(ch, x, y, key, res, "ULDR");
    }
    return res;
}

/// Minimum Cost Path With Teleportations

/// Space Complexity - O(t * n * m) 
/// Time Complexity - O(t * n * m) 
int minCost(vector<vector<int>>& grid, int k) 
{
    int m = grid.size();
    int n = grid[0].size();

    vector<vector<int>> dp(m, vector<int>(n, INT_MAX));
    dp[m-1][n-1] = 0;

    int maxVal = 0;
    for(auto &row : grid) 
    {
        for(int &val : row) 
        {
            maxVal = max(maxVal, val);
        }
    }

    vector<int> teleportCost(maxVal+1, INT_MAX);

    for(int t = 0; t <= k; t++) 
    {

        for(int i = m-1; i >= 0; i--) 
        {
            for(int j = n-1; j >= 0; j--) 
            {

                if(i+1 < m)
                    dp[i][j] = min(dp[i][j], grid[i+1][j] + dp[i+1][j]);
                
                if(j+1 < n)
                    dp[i][j] = min(dp[i][j], grid[i][j+1] + dp[i][j+1]);

                if(t > 0) {
                    dp[i][j] = min(dp[i][j], teleportCost[grid[i][j]]);
                }
            }
        }

        for(int i = 0; i < m; i++) 
        {
            for(int j = 0; j < n; j++) 
            {
                teleportCost[grid[i][j]] = min(teleportCost[grid[i][j]], dp[i][j]);
            }
        }

        for(int i = 1; i < teleportCost.size(); i++) 
        {
            teleportCost[i] = min(teleportCost[i], teleportCost[i-1]);
        }
    }

    return dp[0][0];
}
