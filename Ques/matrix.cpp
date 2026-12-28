#include <bits/stdc++.h>
using namespace std;

vector<vector<int>> dir = {{1, 0}, {0, -1}, {-1, 0}, {0, 1}};
const int MOD = 1000000007;

/// Maximum Sum Sub-Matrix Of Size K By K

/// Time Complexity - O(n^2)
/// Space Complexity - O(n^2)
void Prefix_Sum(vector<vector<int>>& arr, vector<vector<int>>& presum, int n) {
    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= n; j++) {
            presum[i][j] = arr[i - 1][j - 1] + presum[i][j - 1] + presum[i - 1][j] - presum[i - 1][j - 1];
        }
    }
}

int Maximum_Sum(vector<vector<int>>& arr, int n, int k) {
    vector<vector<int>> presum(n + 1, vector<int>(n + 1, 0));
    Prefix_Sum(arr, presum, n);
    int ans = INT_MIN;
    for (int i = k; i <= n; i++) {
        for (int j = k; j <= n; j++) {
            int temp = presum[i][j] - presum[i][j - k] - presum[i - k][j] + presum[i - k][j - k];
            ans = max(ans, temp);
        }
    }
    return ans;
}

/// Find A Specific Pair In Matrix

/// Time Complexity - O(n^2)
/// Space Complexity - O(n^2)
int findMaxValue(vector<vector<int>>& mat) {
    int n = mat.size();
    if (n < 2) return 0; // A pair requires at least a 2x2 matrix

    // Create a matrix to store the maximum values from (i, j) to the bottom-right
    vector<vector<int>> maxMatrix(n, vector<int>(n, 0));

    // Step 1: Initialize the very bottom-right cell
    maxMatrix[n - 1][n - 1] = mat[n - 1][n - 1];

    // Step 2: Pre-fill the last row (can only look right)
    int maxV = mat[n - 1][n - 1];
    for (int j = n - 2; j >= 0; j--) {
        if (mat[n - 1][j] > maxV) maxV = mat[n - 1][j];
        maxMatrix[n - 1][j] = maxV;
    }

    // Step 3: Pre-fill the last column (can only look down)
    maxV = mat[n - 1][n - 1];
    for (int i = n - 2; i >= 0; i--) {
        if (mat[i][n - 1] > maxV) maxV = mat[i][n - 1];
        maxMatrix[i][n - 1] = maxV;
    }

    int maxDifference = INT_MIN;

    // Step 4: Traverse the rest of the matrix from bottom-right to top-left
    for (int i = n - 2; i >= 0; i--) {
        for (int j = n - 2; j >= 0; j--) {
            // The maximum valid number below and to the right of us is exactly at maxMatrix[i+1][j+1]
            // We calculate our difference and update the global maximum
            int currentDifference = maxMatrix[i + 1][j + 1] - mat[i][j];
            maxDifference = max(maxDifference, currentDifference);

            // Now, update maxMatrix[i][j] for the cells that will come before us.
            // The max value for this zone is either the current cell itself,
            // or the max value to the right, or the max value below.
            maxMatrix[i][j] = max(mat[i][j], max(maxMatrix[i][j + 1], maxMatrix[i + 1][j]));
        }
    }

    return maxDifference;
}

/// Find Kth Largest XOR Coordinate Value

/// Time Complexity - O(n * m * logk)
/// Space Complexity - O(n * m + k)
int kthLargestValue(vector<vector<int>>& mat, int k) {
    priority_queue<int, vector<int>, greater<int>> pq;
    int n = mat.size();
    int m = mat[0].size();

    vector<vector<int>> dp(n, vector<int>(m, 0));
    dp[0][0] = mat[0][0];
    pq.push(dp[0][0]);

    for (int j = 1; j < m; j++) {
        dp[0][j] = dp[0][j - 1] ^ mat[0][j];
        pq.push(dp[0][j]);
        if (pq.size() > k) {
            pq.pop();
        }
    }
    for (int i = 1; i < n; i++) {
        dp[i][0] = dp[i - 1][0] ^ mat[i][0];
        pq.push(dp[i][0]);
        if (pq.size() > k) {
            pq.pop();
        }
    }

    for (int i = 1; i < n; i++) {
        for (int j = 1; j < m; j++) {
            dp[i][j] = (dp[i - 1][j] ^ dp[i][j - 1] ^ dp[i - 1][j - 1] ^ mat[i][j]);
            pq.push(dp[i][j]);
            if (pq.size() > k) {
                pq.pop();
            }
        }
    }

    return pq.top();
}

/// Minimum Operations To Make A Uni-Value Grid

/// Time Complexity - O(n * m * log(n * m))
/// Space Complexity - O(n * m)
int minOperations(vector<vector<int>>& grid, int x) {
    vector<int> temp;
    int n = grid.size();
    int m = grid[0].size();

    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) {
            temp.push_back(grid[i][j]);
        }
    }

    sort(temp.begin(), temp.end());

    int size = temp.size();
    int mid = temp[size / 2];
    int res = 0;
    for (int i = 0; i < temp.size(); i++) {
        if (abs(mid - temp[i]) % x != 0) {
            return -1;
        }
        res += abs(mid - temp[i]) / x;
    }
    return res;
}

/// Maximum Manhattan Distance After K Changes

/// Time Complexity - O(n) where n = directions.size()
/// Space Complexity - O(1)
int maxDistance(string directions, int k) {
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

/// Time Complexity - O(n * m)
/// Space Complexity - O(n * m)
int firstCompleteIndex(vector<int>& arr, vector<vector<int>>& mat) {
    int rows = mat.size();
    int cols = mat[0].size();
    unordered_map<int, pair<int, int>> positionMap;
    vector<int> rowCount(rows, cols);
    vector<int> colCount(cols, rows);

    for (int r = 0; r < rows; r++) {
        for (int c = 0; c < cols; c++) {
            positionMap[mat[r][c]] = {r, c};
        }
    }

    for (int idx = 0; idx < arr.size(); idx++) {
        int val = arr[idx];
        int row = positionMap[val].first;
        int col = positionMap[val].second;

        if (--rowCount[row] == 0 || --colCount[col] == 0) {
            return idx;
        }
    }
    return -1;
}

/// Score After Flipping Matrix

/// Time Complexity - O(n * m)
/// Space Complexity - O(1)
int matrixScore(vector<vector<int>>& grid) {
    int m = grid.size();
    int n = grid[0].size();

    // Rule 1: The Row Rule
    // If a row starts with a 0, flip the entire row!
    for (int i = 0; i < m; i++) {
        if (grid[i][0] == 0) {
            for (int j = 0; j < n; j++) {
                // Toggle the bit (1 becomes 0, 0 becomes 1)
                grid[i][j] = 1 - grid[i][j];
            }
        }
    }

    // Rule 2: The Column Rule
    // For every column (starting at index 1), count the 0s and 1s.
    for (int j = 1; j < n; j++) {
        int zeros = 0, ones = 0;

        for (int i = 0; i < m; i++) {
            if (grid[i][j] == 0) zeros++;
            else ones++;
        }

        // If there are more 0s than 1s, flip the entire column!
        if (zeros > ones) {
            for (int i = 0; i < m; i++) {
                grid[i][j] = 1 - grid[i][j];
            }
        }
    }

    // Step 3: Calculate the final decimal score
    int total_score = 0;
    for (int i = 0; i < m; i++) {
        int row_value = 0;
        for (int j = 0; j < n; j++) {
            // Shift the current value left by 1 and add the new bit.
            // This converts a binary row like [1, 0, 1, 1] into decimal 11.
            row_value = (row_value << 1) + grid[i][j];
        }
        total_score += row_value;
    }

    return total_score;
}

/// Binary Matrix With At Most K Ones

/// Time Complexity - O(R * C + Q * log(min(R, C)))
/// Space Complexity - O(R * C)
vector<int> largestSquare(vector<vector<int>> mat, int R, int C, int K, int Q, int q_i[], int q_j[]) {
    vector<int> res;

    vector<vector<int>> dp(R, vector<int>(C, 0));
    dp[0][0] = mat[0][0];

    for (int i = 1; i < R; i++) {
        dp[i][0] = dp[i - 1][0] + mat[i][0];
    }
    for (int j = 1; j < C; j++) {
        dp[0][j] = dp[0][j - 1] + mat[0][j];
    }
    for (int i = 1; i < R; i++) {
        for (int j = 1; j < C; j++) {
            dp[i][j] = mat[i][j] + dp[i - 1][j] + dp[i][j - 1] - dp[i - 1][j - 1];
        }
    }

    for (int q = 0; q < Q; q++) {
        int i = q_i[q];
        int j = q_j[q];

        int min_dist = min({i, j, R - i - 1, C - j - 1});
        int ans = 0;

        int low = 0;
        int high = min_dist;
        while (low <= high) {
            int k = (low + high) / 2;

            int x1 = i - k, x2 = i + k;
            int y1 = j - k, y2 = j + k;

            int count = dp[x2][y2];
            if (x1 > 0) {
                count -= dp[x1 - 1][y2];
            }
            if (y1 > 0) {
                count -= dp[x2][y1 - 1];
            }
            if (x1 > 0 && y1 > 0) {
                count += dp[x1 - 1][y1 - 1];
            }

            if (count <= K) {
                ans = 2 * k + 1;
                low = k + 1;
            } else {
                high = k - 1;
            }
        }
        res.push_back(ans);
    }
    return res;
}

/// Grid Game

/// Time Complexity - O(m) where m = number of columns
/// Space Complexity - O(1)
long long gridGame(vector<vector<int>>& grid) {
    int m = grid[0].size();

    // Sum of the top row to the right of column j
    long long topRemaining = 0;
    for (int j = 0; j < m; j++) {
        topRemaining += grid[0][j];
    }

    // Sum of the bottom row to the left of column j
    long long bottomBefore = 0;
    long long ans = LLONG_MAX;
    for (int j = 0; j < m; j++) {
        topRemaining -= grid[0][j];
        // The first robot goes down at column j, the second robot takes the better of the two leftovers
        ans = min(ans, max(topRemaining, bottomBefore));
        bottomBefore += grid[1][j];
    }
    return ans;
}

/// Rotating The Box

/// Time Complexity - O(n * m)
/// Space Complexity - O(n * m)
void applyGravity(vector<vector<char>>& box) {
    int n = box.size();
    int m = box[0].size();

    for (int i = 0; i < n; i++) {
        int write = m - 1;  // where the next stone should go
        for (int j = m - 1; j >= 0; j--) {
            if (box[i][j] == '*') {
                write = j - 1;   // reset after obstacle
            } else if (box[i][j] == '#') {
                swap(box[i][j], box[i][write]);
                write--;
            }
        }
    }
}

vector<vector<char>> rotateTheBox(vector<vector<char>>& box) {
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

/// Find Rectangle With Corners As 1

/// Time Complexity - O(n * m^2)
/// Space Complexity - O(m^2)
bool findRectangle(vector<vector<int>>& mat) {
    int n = mat.size();
    int m = mat[0].size();

    unordered_set<long long> seen;

    for (int i = 0; i < n; i++) {
        for (int c1 = 0; c1 < m; c1++) {
            if (mat[i][c1] == 1) {
                for (int c2 = c1 + 1; c2 < m; c2++) {
                    if (mat[i][c2] == 1) {
                        long long key = (long long)c1 * m + c2;
                        if (seen.count(key)) {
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

/// Time Complexity - O(n * m)
/// Space Complexity - O(p) where p = number of ones
int minTotalDistance(const vector<vector<int>>& grid) {
    int n = grid.size();
    int m = grid[0].size();

    vector<int> rows;
    vector<int> cols;

    // Row by row, so rows are already sorted
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) {
            if (grid[i][j] == 1) {
                rows.push_back(i);
            }
        }
    }
    // Column by column, so cols are already sorted
    for (int j = 0; j < m; j++) {
        for (int i = 0; i < n; i++) {
            if (grid[i][j] == 1) {
                cols.push_back(j);
            }
        }
    }
    if (rows.empty()) return 0;

    // The median minimizes the total Manhattan distance, rows and columns are independent
    int x = rows[rows.size() / 2];
    int y = cols[cols.size() / 2];

    int distance = 0;
    for (int r : rows) {
        distance += abs(r - x);
    }
    for (int c : cols) {
        distance += abs(c - y);
    }
    return distance;
}

/// Histogram Area (Maximum Rectangle)

/// Time Complexity - O(n)
/// Space Complexity - O(n)
int getMaxArea(int arr[], int n) {
    vector<int> right(n);
    vector<int> left(n);
    stack<pair<int, int>> s;
    // Last index to the right with a height >= arr[i]
    for (int i = n - 1; i >= 0; i--) {
        while (s.size() != 0 && s.top().second >= arr[i]) {
            s.pop();
        }
        if (s.size() == 0) {
            right[i] = n - 1;
        } else {
            right[i] = s.top().first - 1;
        }
        s.push(make_pair(i, arr[i]));
    }
    while (s.size() != 0) {
        s.pop();
    }
    // First index to the left with a height >= arr[i]
    for (int i = 0; i < n; i++) {
        while (s.size() != 0 && s.top().second >= arr[i]) {
            s.pop();
        }
        if (s.size() == 0) {
            left[i] = 0;
        } else {
            left[i] = s.top().first + 1;
        }
        s.push(make_pair(i, arr[i]));
    }
    int sum = 0;
    for (int i = 0; i < n; i++) {
        int temp = right[i] - left[i] + 1;
        temp = temp * arr[i];
        sum = max(sum, temp);
    }
    return sum;
}

/// Count Sub-matrices With All Ones

/// Time Complexity - O(n * m)
/// Space Complexity - O(m)
int numSubmat(vector<vector<int>>& mat) {
    int rows = mat.size();
    int cols = mat[0].size();

    // Final answer: total number of submatrices with all 1s
    int totalCount = 0;

    // height[j] = how many continuous 1s are above (including current row)
    vector<int> height(cols, 0);

    // Process each row as the bottom of the submatrix
    for (int row = 0; row < rows; row++) {
        // Step 1: Build histogram heights for this row
        for (int col = 0; col < cols; col++) {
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
            while (!increasingStack.empty() && height[increasingStack.top()] >= height[col]) {
                increasingStack.pop();
            }

            // Case 1: There is a smaller height on the left
            if (!increasingStack.empty()) {
                int leftSmallerIndex = increasingStack.top();

                // Reuse previous result and extend rectangles
                rectanglesEndingHere[col] = rectanglesEndingHere[leftSmallerIndex] + height[col] * (col - leftSmallerIndex);
            }
            // Case 2: No smaller height on the left
            else {
                rectanglesEndingHere[col] = height[col] * (col + 1);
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

/// Time Complexity - O(n * m)
/// Space Complexity - O(m)
int maxArea(int arr[100][100], int m, int n) {
    vector<int> newarr(n);
    for (int j = 0; j < n; j++) {
        newarr[j] = arr[0][j];
    }
    int sum = getMaxArea(newarr.data(), n);
    for (int i = 1; i < m; i++) {
        for (int j = 0; j < n; j++) {
            if (arr[i][j] == 1) {
                newarr[j] = newarr[j] + arr[i][j];
            } else {
                newarr[j] = arr[i][j];
            }
        }
        int ans = getMaxArea(newarr.data(), n);
        sum = max(sum, ans);
    }
    return sum;
}

/// Largest Rectangular Sub-Matrix Whose Sum Is 0

/// Time Complexity - O(R^2 * C)
/// Space Complexity - O(C)
int largestZeroSumSubmatrix(vector<vector<int>>& mat) {
    int R = mat.size();
    int C = mat[0].size();
    int maxArea = 0;

    // Fix top row
    for (int top = 0; top < R; top++) {
        vector<int> temp(C, 0);

        // Fix bottom row
        for (int bottom = top; bottom < R; bottom++) {
            // Compress columns
            for (int col = 0; col < C; col++) {
                temp[col] += mat[bottom][col];
            }

            // Find largest zero-sum subarray in temp[]
            unordered_map<int, int> mp;
            mp[0] = -1;

            int prefixSum = 0;
            for (int col = 0; col < C; col++) {
                prefixSum += temp[col];

                if (mp.count(prefixSum)) {
                    int width = col - mp[prefixSum];
                    int height = bottom - top + 1;
                    maxArea = max(maxArea, width * height);
                } else {
                    mp[prefixSum] = col;
                }
            }
        }
    }
    return maxArea;
}

/// Max Sum Of Rectangle No Larger Than K

/// Time Complexity - O(R^2 * C * logC)
/// Space Complexity - O(C)
int maxSumSubmatrix(vector<vector<int>>& mat, int k) {
    int n = mat.size();
    int m = mat[0].size();

    int max_sum = INT_MIN;

    for (int i = 0; i < n; i++) {
        vector<int> arr(m, 0);
        for (int r = i; r < n; r++) {
            for (int c = 0; c < m; c++) {
                arr[c] += mat[r][c];
            }
            set<int> st;
            st.insert(0);
            int curr_sum = 0;

            for (int val : arr) {
                curr_sum += val;
                auto it = st.lower_bound(curr_sum - k);
                if (it != st.end()) {
                    max_sum = max(max_sum, curr_sum - *it);
                }
                st.insert(curr_sum);
            }
        }
    }
    return max_sum;
}

/// Find Valid Matrix Given Row And Column Sums

/// Time Complexity - O(n * m)
/// Space Complexity - O(n * m)
vector<vector<int>> restoreMatrix(vector<int>& rsum, vector<int>& csum) {
    int n = rsum.size();
    int m = csum.size();
    vector<vector<int>> mat(n, vector<int>(m, 0));

    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) {
            int temp = min(rsum[i], csum[j]);
            mat[i][j] = temp;
            rsum[i] -= temp;
            csum[j] -= temp;
        }
    }
    return mat;
}

/// Spiral Matrix III

/// Time Complexity - O(max(n, m)^2)
/// Space Complexity - O(n * m) for the output
vector<vector<int>> spiralMatrixIII(int n, int m, int row, int col) {
    vector<vector<int>> ans;
    ans.push_back({row, col});

    int len = 0;
    int d = 0;

    vector<int> delta = {0, 1, 0, -1, 0};

    int i = 1;
    int size = n * m;
    while (i < size) {
        if (d == 0 || d == 2) {
            len++;
        }

        for (int k = 0; k < len; k++) {
            row += delta[d];
            col += delta[d + 1];

            if (row >= 0 && row < n && col >= 0 && col < m) {
                ans.push_back({row, col});
                i++;
            }
        }

        d = (d + 1) % 4;
    }
    return ans;
}

/// Largest Submatrix With Rearrangements

/// Time Complexity - O(n * m * logm)
/// Space Complexity - O(m)
int largestSubmatrix(vector<vector<int>>& matrix) {
    int m = matrix.size();
    int n = matrix[0].size();
    int maxArea = 0;

    // Step 1: Accumulate heights vertically
    // We modify the matrix in-place to save memory.
    for (int i = 1; i < m; i++) {
        for (int j = 0; j < n; j++) {
            // If the current cell is a 1, stack it on top of the cell above it
            if (matrix[i][j] == 1) {
                matrix[i][j] += matrix[i - 1][j];
            }
        }
    }

    // Step 2: Process each row independently
    for (int i = 0; i < m; i++) {
        // Create a copy of the current row so we can sort it
        // without messing up the vertical stacks for the next rows
        vector<int> currRow = matrix[i];

        // Sort the heights in descending order (tallest pillars first)
        sort(currRow.rbegin(), currRow.rend());

        // Step 3: Calculate the maximum area for this sorted row
        for (int j = 0; j < n; j++) {
            int height = currRow[j];
            int width = j + 1;

            maxArea = max(maxArea, height * width);
        }
    }

    return maxArea;
}

/// Find A Safe Walk Through A Grid

/// Time Complexity - O(n * m)
/// Space Complexity - O(n * m)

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

/// Time Complexity - O(W * L + n * m * 8^L) where W = wordsCount, L = length of the longest word
/// Space Complexity - O(26 * W * L + L)
class TrieNode {
public:
    TrieNode** child;
    bool isTerminal;

    TrieNode() {
        this->child = new TrieNode*[26];
        for (int i = 0; i < 26; i++) {
            this->child[i] = NULL;
        }
        this->isTerminal = false;
    }
};

void Insert_In_Trie(TrieNode* root, string temp) {
    if (temp.size() == 0) {
        root->isTerminal = true;
        return;
    }
    int ch;
    if (temp[0] >= 'a' && temp[0] <= 'z') {
        ch = temp[0] - 'a';
    } else {
        ch = temp[0] - 'A';
    }
    if (root->child[ch] == NULL) {
        root->child[ch] = new TrieNode();
    }
    Insert_In_Trie(root->child[ch], temp.substr(1));
}

void Try_To_Find_Word(vector<vector<char>>& board, int i, int j, int n, int m, TrieNode* root, vector<string>& ans, string str) {
    if (root->isTerminal == true) {
        ans.push_back(str);
        root->isTerminal = false;
    }
    if (i < 0 || j < 0 || i >= n || j >= m) {
        return;
    }
    int ch;
    if (board[i][j] >= 'a' && board[i][j] <= 'z') {
        ch = board[i][j] - 'a';
    } else {
        ch = board[i][j] - 'A';
    }
    if (board[i][j] == '$' || root->child[ch] == NULL) {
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

void Delete_Trie(TrieNode* root) {
    if (root == NULL) return;
    for (int i = 0; i < 26; i++) {
        Delete_Trie(root->child[i]);
    }
    delete[] root->child;
    delete root;
}

vector<string> Word_Boggle_Problem(vector<vector<char>>& board, vector<string>& dict) {
    vector<string> ans;
    TrieNode* head = new TrieNode();
    int size = dict.size();
    for (int i = 0; i < size; i++) {
        Insert_In_Trie(head, dict[i]);
    }
    int n = board.size();
    int m = board[0].size();
    string str = "";
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) {
            Try_To_Find_Word(board, i, j, n, m, head, ans, str);
        }
    }
    Delete_Trie(head);
    return ans;
}

/// Replace O's With X's

/// Time Complexity - O(n * m)
/// Space Complexity - O(n * m) recursion stack
void Get_Blocked_Path(vector<vector<char>>& mat, int i, int j, int n, int m) {
    if (i < 0 || j < 0 || i >= n || j >= m || mat[i][j] != 'O') {
        return;
    }
    mat[i][j] = 'B';
    Get_Blocked_Path(mat, i + 1, j, n, m);
    Get_Blocked_Path(mat, i - 1, j, n, m);
    Get_Blocked_Path(mat, i, j + 1, n, m);
    Get_Blocked_Path(mat, i, j - 1, n, m);
}

vector<vector<char>> fill(int n, int m, vector<vector<char>> mat) {
    // Every 'O' connected to the boundary is marked as 'B'
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) {
            if (i == 0 || i == n - 1 || j == 0 || j == m - 1) {
                Get_Blocked_Path(mat, i, j, n, m);
            }
        }
    }

    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) {
            if (mat[i][j] == 'B') {
                mat[i][j] = 'O';
            } else if (mat[i][j] == 'O') {
                mat[i][j] = 'X';
            }
        }
    }
    return mat;
}

/// Find All Groups Of Farmland

/// Time Complexity - O(n * m)
/// Space Complexity - O(n * m) recursion stack
int max_corr[2];
int min_corr[2];
void Get_Farm_Land(int i, int j, vector<vector<int>>& land) {
    int n = land.size();
    int m = land[0].size();
    if (i < 0 || j < 0 || i == n || j == m || land[i][j] == 0) {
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

vector<vector<int>> findFarmland(vector<vector<int>>& land) {
    int n = land.size();
    int m = land[0].size();
    vector<vector<int>> res;

    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) {
            if (land[i][j] == 1) {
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

/// Largest Sub-Square Surrounded By X

/// Time Complexity - O(n^3)
/// Space Complexity - O(n^2)
int largestSubsquare(const vector<vector<char>>& mat) {
    int rows = static_cast<int>(mat.size());
    if (rows == 0 || mat[0].empty()) {
        return 0;
    }
    int cols = static_cast<int>(mat[0].size());

    // right[i][j] = consecutive 'X's starting at (i, j) going right
    // down[i][j]  = consecutive 'X's starting at (i, j) going down
    vector<vector<int>> right(rows, vector<int>(cols, 0));
    vector<vector<int>> down(rows, vector<int>(cols, 0));

    // Pass 1: Precompute runs from bottom-right to top-left
    for (int i = rows - 1; i >= 0; --i) {
        for (int j = cols - 1; j >= 0; --j) {
            if (mat[i][j] == 'X') {
                right[i][j] = (j + 1 < cols) ? right[i][j + 1] + 1 : 1;
                down[i][j]  = (i + 1 < rows) ? down[i + 1][j] + 1 : 1;
            }
        }
    }

    int maxSide = 0;

    // Pass 2: Try every cell (i, j) as the top-left corner
    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j < cols; ++j) {
            int small = min(right[i][j], down[i][j]);

            // Shrink only while candidate side can still beat maxSide
            while (small > maxSide) {
                int bottomRow = i + small - 1;
                int rightCol  = j + small - 1;

                if (right[bottomRow][j] >= small && down[i][rightCol] >= small) {
                    maxSide = small;
                    break; // descending loop: no smaller side here beats maxSide
                }
                --small;
            }
        }
    }

    return maxSide;
}

/// Out of Boundary Paths

/// Time Complexity - O(n * m * moves)
/// Space Complexity - O(n * m * moves)
int Get_All_Paths(int n, int m, int moves, int i, int j, vector<vector<vector<int>>>& dp) {
    if (i < 0 || i >= n || j < 0 || j >= m) {
        return 1;
    }

    if (moves <= 0) {
        return 0;
    }

    if (dp[i][j][moves] != -1) {
        return dp[i][j][moves];
    }

    long long res = 0;

    res += Get_All_Paths(n, m, moves - 1, i + 1, j, dp);
    res += Get_All_Paths(n, m, moves - 1, i - 1, j, dp);
    res += Get_All_Paths(n, m, moves - 1, i, j + 1, dp);
    res += Get_All_Paths(n, m, moves - 1, i, j - 1, dp);

    return dp[i][j][moves] = res % MOD;
}

int findPaths(int m, int n, int maxMove, int startRow, int startColumn) {
    vector<vector<vector<int>>> dp(m, vector<vector<int>>(n, vector<int>(maxMove + 1, -1)));
    return Get_All_Paths(m, n, maxMove, startRow, startColumn, dp);
}

/// Number Of Enclaves

/// Time Complexity - O(n * m)
/// Space Complexity - O(n * m)
bool Check_Boundary_Directions(vector<vector<int>>& grid, int i, int j, int n, int m, vector<vector<bool>>& visit, int& ans) {
    if (i == 0 || j == 0 || i == n - 1 || j == m - 1) {
        return false;
    }
    ans = ans + 1;
    visit[i][j] = true;
    bool res = true;
    for (int k = 0; k < 4; k++) {
        int r_idx = i + dir[k][0];
        int c_idx = j + dir[k][1];

        if (r_idx >= 0 && r_idx < n && c_idx >= 0 && c_idx < m && visit[r_idx][c_idx] == false && grid[r_idx][c_idx] == 1) {
            res = res & Check_Boundary_Directions(grid, r_idx, c_idx, n, m, visit, ans);
        }
    }
    return res;
}

int numEnclaves(vector<vector<int>>& grid) {
    int count = 0;
    int n = grid.size();
    int m = grid[0].size();
    vector<vector<bool>> visit(n, vector<bool>(m, false));
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) {
            if (grid[i][j] == 1 && visit[i][j] == false) {
                int ans = 0;
                if (Check_Boundary_Directions(grid, i, j, n, m, visit, ans) == true) {
                    count += ans;
                }
            }
        }
    }
    return count;
}

/// Game Of Life

/// Time Complexity - O(n * m)
/// Space Complexity - O(1)

/// Cell states (so the board can be updated in place):
///
/// Value | Meaning
/// ------|-------------------------------
///   0   | dead now, stays dead
///   1   | live now, stays live
///   2   | live now, dies next
///   3   | dead now, becomes live
///
/// While counting neighbours, treat 1 and 2 as live (they were alive in the old state).
/// At the end: 2 -> 0 and 3 -> 1.
void gameOfLife(vector<vector<int>>& board) {
    vector<vector<int>> adj = {{-1, -1}, {-1, 0}, {-1, 1}, {0, -1}, {0, 1}, {1, -1}, {1, 0}, {1, 1}};
    int n = board.size();
    int m = board[0].size();
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) {
            int count = 0;
            for (auto x : adj) {
                int a = x[0] + i;
                int b = x[1] + j;
                if (a >= 0 && a < n && b >= 0 && b < m && (board[a][b] == 1 || board[a][b] == 2)) {
                    count++;
                }
            }
            if (board[i][j] == 1) {
                if (count < 2 || count > 3) {
                    board[i][j] = 2;
                }
            } else if (board[i][j] == 0) {
                if (count == 3) {
                    board[i][j] = 3;
                }
            }
        }
    }

    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) {
            if (board[i][j] == 2) {
                board[i][j] = 0;
            }
            if (board[i][j] == 3) {
                board[i][j] = 1;
            }
        }
    }
    return;
}

/// Contain Virus

/// Time Complexity - O(D * n * m) where D = number of days until the virus is contained
/// Space Complexity - O(n * m)
void containVirusDFS(vector<vector<int>>& grid, vector<vector<bool>>& visited, int x, int y, unordered_set<int>& region, unordered_set<int>& frontier, int& walls) {
    int n = grid.size();
    int m = grid[0].size();

    visited[x][y] = true;
    region.insert(x * m + y);

    for (auto& d : dir) {
        int nx = x + d[0];
        int ny = y + d[1];

        if (nx >= 0 && ny >= 0 && nx < n && ny < m) {
            if (grid[nx][ny] == 0) {
                frontier.insert(nx * m + ny);
                walls++;
            } else if (grid[nx][ny] == 1 && !visited[nx][ny]) {
                containVirusDFS(grid, visited, nx, ny, region, frontier, walls);
            }
        }
    }
}

int containVirus(vector<vector<int>>& grid) {
    int n = grid.size();
    int m = grid[0].size();
    int totalWalls = 0;

    while (true) {
        vector<unordered_set<int>> regions;
        vector<unordered_set<int>> frontiers;
        vector<int> walls;
        vector<vector<bool>> visited(n, vector<bool>(m, false));

        // Find all regions
        for (int i = 0; i < n; i++) {
            for (int j = 0; j < m; j++) {
                if (grid[i][j] == 1 && !visited[i][j]) {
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
        for (int i = 1; i < frontiers.size(); i++) {
            if (frontiers[i].size() > frontiers[maxIndex].size()) {
                maxIndex = i;
            }
        }

        totalWalls += walls[maxIndex];

        // Quarantine the most dangerous region
        for (int cell : regions[maxIndex]) {
            int x = cell / m;
            int y = cell % m;
            grid[x][y] = -1;
        }

        // Spread the virus from other regions
        for (int i = 0; i < regions.size(); i++) {
            if (i == maxIndex) continue;
            for (int cell : frontiers[i]) {
                int x = cell / m;
                int y = cell % m;
                grid[x][y] = 1;
            }
        }
    }

    return totalWalls;
}

/// Number Of Palindromic Paths In A Matrix

/// Time Complexity - O(n^2 * m)
/// Space Complexity - O(n^2 * m)
int Count_Palindromic_Path(vector<vector<char>>& mat, int si, int sj, int ei, vector<vector<vector<int>>>& dp) {
    int n = mat.size();
    int m = mat[0].size();

    // Derive 'ej' using the step invariant formula ( si + sj = (n - 1 - ei) + (m - 1 - ej) )
    int ej = n + m - 2 - si - sj - ei;

    // 1. BOUNDARY & CROSSING CHECKS
    // If pointers go out of bounds, or cross each other's path lines
    if (si >= n || sj >= m || ei < 0 || ej < 0 || si > ei || sj > ej) {
        return 0;
    }

    // 2. PALINDROME CHECK
    // Characters must match at both ends to form a valid palindromic path segment
    if (mat[si][sj] != mat[ei][ej]) {
        return 0;
    }

    // 3. BASE CASES (Meeting Points)
    // Case A: They land on the exact same cell (Odd length palindrome)
    // Case B: They are adjacent and about to cross paths (Even length palindrome)
    if ((si == ei && sj == ej) || (si == ei && (ej - sj) == 1) || (sj == ej && (ei - si) == 1)) {
        return 1;
    }

    // 4. MEMOIZATION LOOKUP
    if (dp[si][sj][ei] != -1) {
        return dp[si][sj][ei];
    }

    // 5. EXPLORE 4 SIMULTANEOUS BRANCHES
    // Start moves Down/Right, End moves Up/Left
    long long count = 0;
    count = (count + Count_Palindromic_Path(mat, si, sj + 1, ei, dp)) % MOD;     // Right, Left
    count = (count + Count_Palindromic_Path(mat, si, sj + 1, ei - 1, dp)) % MOD; // Right, Up
    count = (count + Count_Palindromic_Path(mat, si + 1, sj, ei, dp)) % MOD;     // Down, Left
    count = (count + Count_Palindromic_Path(mat, si + 1, sj, ei - 1, dp)) % MOD; // Down, Up

    return dp[si][sj][ei] = count;
}

int countPalindromicPaths(vector<vector<char>> mat) {
    int n = mat.size();
    int m = mat[0].size();
    vector<vector<vector<int>>> dp(n, vector<vector<int>>(m, vector<int>(n, -1)));

    return Count_Palindromic_Path(mat, 0, 0, n - 1, dp);
}

/// Map Of Highest Peak

/// Time Complexity - O(n * m)
/// Space Complexity - O(n * m)
vector<vector<int>> highestPeak(vector<vector<int>>& isWater) {
    int n = isWater.size();
    int m = isWater[0].size();
    queue<pair<int, int>> q;
    vector<vector<int>> visit(n, vector<int>(m, 0));

    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) {
            if (isWater[i][j] == 1) {
                isWater[i][j] = 0;
                q.push({i, j});
                visit[i][j] = 1;
            }
        }
    }

    while (q.size() != 0) {
        auto p = q.front();
        q.pop();
        int i = p.first;
        int j = p.second;
        if ((i + 1) < n && visit[i + 1][j] == 0) {
            isWater[i + 1][j] = isWater[i][j] + 1;
            visit[i + 1][j] = 1;
            q.push({i + 1, j});
        }
        if ((i - 1) >= 0 && visit[i - 1][j] == 0) {
            isWater[i - 1][j] = isWater[i][j] + 1;
            visit[i - 1][j] = 1;
            q.push({i - 1, j});
        }
        if ((j - 1) >= 0 && visit[i][j - 1] == 0) {
            isWater[i][j - 1] = isWater[i][j] + 1;
            visit[i][j - 1] = 1;
            q.push({i, j - 1});
        }
        if ((j + 1) < m && visit[i][j + 1] == 0) {
            isWater[i][j + 1] = isWater[i][j] + 1;
            visit[i][j + 1] = 1;
            q.push({i, j + 1});
        }
    }
    return isWater;
}

/// Maximum Number Of Points With Cost

/// Time Complexity - O(n * m)
/// Space Complexity - O(m)
long long maxPoints(vector<vector<int>>& grid) {
    int n = grid.size();
    int m = grid[0].size();
    vector<long long> prev(m);

    for (int j = 0; j < m; j++) {
        prev[j] = grid[0][j];
    }

    for (int i = 1; i < n; i++) {
        // Best value coming from the left (each step costs 1)
        vector<long long> L_max(m);
        L_max[0] = prev[0];
        for (int k = 1; k < m; k++) {
            L_max[k] = max(L_max[k - 1] - 1, prev[k]);
        }

        // Best value coming from the right
        vector<long long> R_max(m);
        R_max[m - 1] = prev[m - 1];
        for (int k = m - 2; k >= 0; k--) {
            R_max[k] = max(R_max[k + 1] - 1, prev[k]);
        }

        for (int j = 0; j < m; j++) {
            prev[j] = grid[i][j] + max(L_max[j], R_max[j]);
        }
    }
    return *max_element(prev.begin(), prev.end());
}

/// Last Day Where You Can Still Cross

/// Time Complexity - O(row * col * log(cells))
/// Space Complexity - O(row * col)
bool canWalk(vector<vector<int>>& cells, int row, int col, int dayAt);

int latestDayToCross(int row, int col, vector<vector<int>>& cells) {
    int left = 1;
    int right = cells.size();
    int ans = 0;

    while (left <= right) {
        int mid = left + (right - left) / 2;
        if (canWalk(cells, row, col, mid)) {
            ans = mid;
            left = mid + 1;
        } else {
            right = mid - 1;
        }
    }

    return ans;
}

bool canWalk(vector<vector<int>>& cells, int row, int col, int dayAt) {
    vector<vector<int>> grid(row, vector<int>(col, 0));

    // Flood cells up to dayAt
    for (int i = 0; i < dayAt; i++) {
        grid[cells[i][0] - 1][cells[i][1] - 1] = 1;
    }

    queue<pair<int, int>> bfs;

    // Start from top row
    for (int c = 0; c < col; c++) {
        if (grid[0][c] == 0) {
            bfs.push({0, c});
            grid[0][c] = 1; // mark visited
        }
    }

    while (!bfs.empty()) {
        auto [r, c] = bfs.front();
        bfs.pop();

        if (r == row - 1) {
            return true;
        }

        for (auto& d : dir) {
            int nr = r + d[0];
            int nc = c + d[1];

            if (nr < 0 || nr >= row || nc < 0 || nc >= col || grid[nr][nc] == 1) {
                continue;
            }

            grid[nr][nc] = 1;
            bfs.push({nr, nc});
        }
    }

    return false;
}

/// Max Increase To Keep City Skyline

/// Time Complexity - O(n * m)
/// Space Complexity - O(n + m)
int maxIncreaseKeepingSkyline(vector<vector<int>>& grid) {
    int res = 0;
    int n = grid.size();
    int m = grid[0].size();

    vector<int> row(n, 0);
    vector<int> col(m, 0);

    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) {
            row[i] = max(row[i], grid[i][j]);
            col[j] = max(col[j], grid[i][j]);
        }
    }

    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) {
            res += min(row[i], col[j]) - grid[i][j];
        }
    }

    return res;
}

/// Making A Large Island

/// Time Complexity - O(n * m)
/// Space Complexity - O(n * m)
int Label_Island(vector<vector<int>>& grid, int i, int j, int n, int m, int id) {
    if (i < 0 || j < 0 || i >= n || j >= m || grid[i][j] != 1) {
        return 0;
    }
    grid[i][j] = id;                                       // mark the cell with its island id (2, 3, 4, ...)
    return 1 + Label_Island(grid, i + 1, j, n, m, id) +
               Label_Island(grid, i - 1, j, n, m, id) +
               Label_Island(grid, i, j + 1, n, m, id) +
               Label_Island(grid, i, j - 1, n, m, id);
}

int Size_After_Flip(vector<vector<int>>& grid, vector<int>& size, int i, int j, int n, int m) {
    int dx[4] = {1, -1, 0, 0}, dy[4] = {0, 0, 1, -1};
    set<int> seen;                                         // different islands touching this cell
    int total = 1;                                         // the flipped cell itself
    for (int d = 0; d < 4; d++) {
        int x = i + dx[d], y = j + dy[d];
        if (x < 0 || y < 0 || x >= n || y >= m || grid[x][y] == 0) continue;
        int id = grid[x][y];
        if (seen.insert(id).second) total += size[id];     // count each island only once
    }
    return total;
}

int largestIsland(vector<vector<int>> grid) {
    int n = grid.size(), m = grid[0].size();
    vector<int> size(n * m + 2, 0);                        // size[id] = number of cells in island id
    int id = 2, best = 0;
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) {
            if (grid[i][j] == 1) {
                size[id] = Label_Island(grid, i, j, n, m, id);
                best = max(best, size[id]);                // case: the grid has no 0, or flipping does not help
                id++;
            }
        }
    }
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) {
            if (grid[i][j] == 0) {
                best = max(best, Size_After_Flip(grid, size, i, j, n, m));
            }
        }
    }
    return best;
}

/// Count Square Submatrices With All Ones

/// Time Complexity - O(n * m)
/// Space Complexity - O(n * m)
int countSquares(vector<vector<int>>& mat) {
    int n = mat.size();
    int m = mat[0].size();
    int res = 0;
    vector<vector<int>> dp(n, vector<int>(m, 0));

    for (int i = 0; i < n; i++) {
        if (mat[i][0] == 1) {
            dp[i][0] = 1;
            res++;
        }
    }
    for (int j = 1; j < m; j++) {
        if (mat[0][j] == 1) {
            dp[0][j] = 1;
            res++;
        }
    }

    for (int i = 1; i < n; i++) {
        for (int j = 1; j < m; j++) {
            if (mat[i][j] == 1) {
                dp[i][j] = 1 + min({dp[i][j - 1], dp[i - 1][j - 1], dp[i - 1][j]});
            }
            res += dp[i][j];
        }
    }
    return res;
}

/// Knight Probability In Chessboard

/// Time Complexity - O(steps * n^2)
/// Space Complexity - O(n^2)
bool Is_Path_Possible(int n, int i, int j) {
    if (i < 0 || j < 0 || i >= n || j >= n) {
        return false;
    }
    return true;
}

double findProb(int n, int i, int j, int steps) {
    vector<vector<double>> curr(n, vector<double>(n, 0));
    vector<vector<double>> next(n, vector<double>(n, 0));
    curr[i][j] = 1;
    for (int k = 0; k < steps; k++) {
        for (int i = 0; i < n; i++) {
            for (int j = 0; j < n; j++) {
                if (curr[i][j] != 0) {
                    if (Is_Path_Possible(n, i - 2, j - 1) == true) {
                        next[i - 2][j - 1] += curr[i][j] / 8;
                    }
                    if (Is_Path_Possible(n, i - 2, j + 1) == true) {
                        next[i - 2][j + 1] += curr[i][j] / 8;
                    }
                    if (Is_Path_Possible(n, i - 1, j - 2) == true) {
                        next[i - 1][j - 2] += curr[i][j] / 8;
                    }
                    if (Is_Path_Possible(n, i - 1, j + 2) == true) {
                        next[i - 1][j + 2] += curr[i][j] / 8;
                    }
                    if (Is_Path_Possible(n, i + 1, j - 2) == true) {
                        next[i + 1][j - 2] += curr[i][j] / 8;
                    }
                    if (Is_Path_Possible(n, i + 1, j + 2) == true) {
                        next[i + 1][j + 2] += curr[i][j] / 8;
                    }
                    if (Is_Path_Possible(n, i + 2, j - 1) == true) {
                        next[i + 2][j - 1] += curr[i][j] / 8;
                    }
                    if (Is_Path_Possible(n, i + 2, j + 1) == true) {
                        next[i + 2][j + 1] += curr[i][j] / 8;
                    }
                }
            }
        }
        for (int i = 0; i < n; i++) {
            for (int j = 0; j < n; j++) {
                curr[i][j] = next[i][j];
                next[i][j] = 0;
            }
        }
    }

    double res = 0;
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            res += curr[i][j];
        }
    }
    return res;
}

/// Knight Dialer

/// Time Complexity - O(n)
/// Space Complexity - O(n)
int dp[5001][5][4];

int Get_Possible_Numbers(int n, int i, int j) {
    if (i < 0 || i >= 4 || j < 0 || j >= 3 || (i == 3 && j != 1)) {
        return 0;
    }
    if (n == 0) {
        return 1;
    }
    if (dp[n][i][j] != -1) {
        return dp[n][i][j];
    }

    long long res = 0;

    res += Get_Possible_Numbers(n - 1, i + 2, j + 1);
    res += Get_Possible_Numbers(n - 1, i - 2, j + 1);
    res += Get_Possible_Numbers(n - 1, i + 2, j - 1);
    res += Get_Possible_Numbers(n - 1, i - 2, j - 1);

    res += Get_Possible_Numbers(n - 1, i + 1, j + 2);
    res += Get_Possible_Numbers(n - 1, i - 1, j + 2);
    res += Get_Possible_Numbers(n - 1, i + 1, j - 2);
    res += Get_Possible_Numbers(n - 1, i - 1, j - 2);

    return dp[n][i][j] = res % MOD;
}

int knightDialer(int n) {
    long long res = 0;
    memset(dp, -1, sizeof(dp));

    n = n - 1;
    for (int i = 0; i < 4; i++) {
        for (int j = 0; j < 3; j++) {
            res = (res + Get_Possible_Numbers(n, i, j)) % MOD;
        }
    }
    return res;
}

/// Maximum Non Negative Product In A Matrix

/// Time Complexity - O(n * m)
/// Space Complexity - O(n * m)
int maxProductPath(vector<vector<int>>& grid) {
    int m = grid.size();
    int n = grid[0].size();
    long long MOD = 1e9 + 7;

    // DP tables to store max and min product at each cell
    vector<vector<long long>> max_dp(m, vector<long long>(n));
    vector<vector<long long>> min_dp(m, vector<long long>(n));

    max_dp[0][0] = min_dp[0][0] = grid[0][0];

    // Initialize the first row
    for (int j = 1; j < n; j++) {
        max_dp[0][j] = min_dp[0][j] = max_dp[0][j - 1] * grid[0][j];
    }

    // Initialize the first column
    for (int i = 1; i < m; i++) {
        max_dp[i][0] = min_dp[i][0] = max_dp[i - 1][0] * grid[i][0];
    }

    // Fill the rest of the DP table
    for (int i = 1; i < m; i++) {
        for (int j = 1; j < n; j++) {
            long long val = grid[i][j];

            // Potential products from top and left
            long long v1 = max_dp[i - 1][j] * val;
            long long v2 = min_dp[i - 1][j] * val;
            long long v3 = max_dp[i][j - 1] * val;
            long long v4 = min_dp[i][j - 1] * val;

            // Pick the absolute max and absolute min
            max_dp[i][j] = max({v1, v2, v3, v4});
            min_dp[i][j] = min({v1, v2, v3, v4});
        }
    }

    long long result = max_dp[m - 1][n - 1];
    return (result < 0) ? -1 : (result % MOD);
}

/// Snake And Ladder Problem

/// Time Complexity - O(N * 6) where N = 30 cells, so it is constant
/// Space Complexity - O(N)
int Snake_And_Ladder(int n, vector<int> arr) {
    unordered_map<int, int> mp;
    for (int i = 0; i < 2 * n; i+=2) {
        mp[arr[i]] = arr[i + 1];
    }

    vector<bool> visited(31, false);
    visited[1] = true;

    queue<int> q;
    q.push(1);

    int steps = 0;

    while (q.size() != 0) {
        int n = q.size();
        for (int i = 0; i < n; i++) {
            int pos = q.front();
            q.pop();
            if (pos == 30) {
                return steps;
            }
            for (int j = 1; j <= 6; j++) {
                if (pos + j > 30) {
                    break;
                }
                if (visited[pos + j] == false) {
                    visited[pos + j] = true;
                    if (mp.find(pos + j) == mp.end()) {
                        q.push(pos + j);
                    } else {
                        q.push(mp[pos + j]);
                    }
                }
            }
        }
        steps++;
    }
    return -1;
}

/// Where Will The Ball Fall

/// Time Complexity - O(n * m)
/// Space Complexity - O(n) recursion stack
bool Is_Valid(int i, int j, int n, int m) {
    if (i < 0 || j < 0 || i >= n || j >= m) {
        return false;
    }
    return true;
}

void Find_Ball_Helper(int i, int j, vector<vector<int>>& grid, int& col, int n, int m) {
    if (i >= grid.size()) {
        col = j;
        return;
    }

    if (grid[i][j] == 1 && Is_Valid(i, j + 1, n, m) == true && grid[i][j + 1] == 1) {
        Find_Ball_Helper(i + 1, j + 1, grid, col, n, m);
    } else if (grid[i][j] == -1 && Is_Valid(i, j - 1, n, m) == true && grid[i][j - 1] == -1) {
        Find_Ball_Helper(i + 1, j - 1, grid, col, n, m);
    }
}

vector<int> findBall(vector<vector<int>>& grid) {
    int n = grid.size();
    int m = grid[0].size();
    vector<int> ans(m, -1);

    for (int j = 0; j < m; j++) {
        int col = -1;
        Find_Ball_Helper(0, j, grid, col, n, m);
        ans[j] = col;
    }
    return ans;
}

/// Length Of Longest V-Shaped Diagonal Segment

/// Time Complexity - O(n * m)
/// Space Complexity - O(n * m)
vector<vector<int>> DIRS = {
    {1, 1},   // ↘
    {1, -1},  // ↙
    {-1, -1}, // ↖
    {-1, 1}   // ↗
};

int vRows, vCols;
vector<vector<int>> vGrid;

// memo[row][col][canTurn][dir]
int memo[501][501][2][4];

int dfs(int r, int c, int dir, int canTurn, int need) {
    // Move to the next cell
    r += DIRS[dir][0];
    c += DIRS[dir][1];

    // Outside the grid or the value does not match
    if (r < 0 || r >= vRows || c < 0 || c >= vCols || vGrid[r][c] != need) return 0;

    int& res = memo[r][c][canTurn][dir];
    if (res != -1) return res;

    // Continue straight
    res = dfs(r, c, dir, canTurn, 2 - need);

    // One clockwise turn is allowed
    if (canTurn) {
        int newDir = (dir + 1) % 4;
        res = max(res, dfs(r, c, newDir, 0, 2 - need));
    }

    return res = res + 1;
}

int lenOfVDiagonal(vector<vector<int>>& g) {
    vGrid = g;
    vRows = vGrid.size();
    vCols = vGrid[0].size();

    memset(memo, -1, sizeof(memo));

    int ans = 0;

    // The segment starts from a cell with value 1
    for (int i = 0; i < vRows; i++) {
        for (int j = 0; j < vCols; j++) {
            if (vGrid[i][j] == 1) {
                for (int d = 0; d < 4; d++) {
                    ans = max(ans, 1 + dfs(i, j, d, 1, 2));
                }
            }
        }
    }
    return ans;
}

/// Find Maximum Number Of Fruits Collected

/// Time Complexity - O(n^2)
/// Space Complexity - O(n^2)
int maxCollectedFruits(vector<vector<int>>& fruits) {
    int n = fruits.size();
    const int NEG = -1e9;

    // 1️⃣ Diagonal sum (child from (0,0))
    int diagSum = 0;
    for (int i = 0; i < n; i++) {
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
            if (col - 1 >= 0 && col - 1 > nextRow) {
                dp1[nextRow][col - 1] = max(dp1[nextRow][col - 1], dp1[row][col] + fruits[nextRow][col - 1]);
            }

            // Move straight down
            if (col > nextRow) {
                dp1[nextRow][col] = max(dp1[nextRow][col], dp1[row][col] + fruits[nextRow][col]);
            }

            // Move down-right
            if (col + 1 < n && col + 1 > nextRow) {
                dp1[nextRow][col + 1] = max(dp1[nextRow][col + 1], dp1[row][col] + fruits[nextRow][col + 1]);
            }
        }
    }

    // DP table for bottom-left child
    vector<vector<int>> dp2(n, vector<int>(n, NEG));
    dp2[n - 1][0] = fruits[n - 1][0];   // starting point

    for (int col = 0; col < n - 1; col++)        // move right
    {
        for (int row = 0; row < n; row++) {
            if (dp2[row][col] == NEG) continue;

            int nextCol = col + 1;

            // Move right-up
            if (row - 1 >= 0 && row - 1 > nextCol) {
                dp2[row - 1][nextCol] = max(dp2[row - 1][nextCol], dp2[row][col] + fruits[row - 1][nextCol]);
            }

            // Move straight right
            if (row > nextCol) {
                dp2[row][nextCol] = max(dp2[row][nextCol], dp2[row][col] + fruits[row][nextCol]);
            }

            // Move right-down
            if (row + 1 < n && row + 1 > nextCol) {
                dp2[row + 1][nextCol] = max(dp2[row + 1][nextCol], dp2[row][col] + fruits[row + 1][nextCol]);
            }
        }
    }

    // 4️⃣ Combine results
    return diagSum + dp1[n - 1][n - 1] + dp2[n - 1][n - 1] - fruits[n - 1][n - 1];
}

/// Maximum Area Of A Piece Of Cake After Horizontal And Vertical Cuts

/// Time Complexity - O(hlogh + wlogw) where h = horizontal cuts, w = vertical cuts
/// Space Complexity - O(1)
int maxArea(int h, int w, vector<int>& H_cuts, vector<int>& V_cuts) {
    H_cuts.push_back(0);
    H_cuts.push_back(h);
    V_cuts.push_back(0);
    V_cuts.push_back(w);

    sort(H_cuts.begin(), H_cuts.end());
    sort(V_cuts.begin(), V_cuts.end());

    long long length = 0;
    long long width = 0;
    for (int i = 1; i < H_cuts.size(); i++) {
        length = max(length, (long long)(H_cuts[i] - H_cuts[i - 1]));
    }
    for (int i = 1; i < V_cuts.size(); i++) {
        width = max(width, (long long)(V_cuts[i] - V_cuts[i - 1]));
    }
    return (length * width) % MOD;
}

/// Count Maximum Number Of Points On Same Line

/// Time Complexity - O(n^2)
/// Space Complexity - O(n)
int maxPoints(int X[], int Y[], int N) {
    int max_count = 0;

    for (int i = 0; i < N; i++) {
        unordered_map<string, int> mp;

        int vertical_points = 0;
        int horizontal_points = 0;
        int overlapping_points = 0;

        int curr_max = 0;

        for (int j = i + 1; j < N; j++) {
            int xdiff = X[j] - X[i];
            int ydiff = Y[j] - Y[i];

            if (ydiff == 0 && xdiff == 0) {
                overlapping_points++;
            } else if (ydiff == 0) {
                horizontal_points++;
            } else if (xdiff == 0) {
                vertical_points++;
            } else {
                // Reduce the slope and keep the sign on the numerator
                int g = __gcd(abs(ydiff), abs(xdiff));
                xdiff = xdiff / g;
                ydiff = ydiff / g;
                if (xdiff < 0) {
                    xdiff = -xdiff;
                    ydiff = -ydiff;
                }

                string slope = to_string(xdiff) + '#' + to_string(ydiff);
                mp[slope]++;
                curr_max = max(curr_max, mp[slope]);
            }
        }
        curr_max = max({curr_max, horizontal_points, vertical_points});
        max_count = max(max_count, curr_max + overlapping_points + 1);
    }
    return max_count;
}

/// Minimum Cost To Cut A Board Into Squares

/// Time Complexity - O(mlogm + nlogn)
/// Space Complexity - O(m + n)
int minimumCostOfBreaking(vector<int> ver, vector<int> hori, int M, int N) {
    sort(ver.begin(), ver.end());
    sort(hori.begin(), hori.end());

    int j = ver.size() - 1;
    int i = hori.size() - 1;

    int H_edge = 1;
    int V_edge = 1;

    int total_cost = 0;

    while (i >= 0 && j >= 0) {
        if (ver[j] >= hori[i]) {
            total_cost += H_edge * ver[j];
            V_edge++;
            j--;
        } else {
            total_cost += V_edge * hori[i];
            H_edge++;
            i--;
        }
    }

    while (i >= 0) {
        total_cost += V_edge * hori[i];
        H_edge++;
        i--;
    }

    while (j >= 0) {
        total_cost += H_edge * ver[j];
        V_edge++;
        j--;
    }
    return total_cost;
}

/// Check If Grid Can Be Cut Into Sections

/// Time Complexity - O(nlogn)
/// Space Complexity - O(n)
bool check(vector<vector<int>>& intervals) {
    sort(intervals.begin(), intervals.end());

    int sections = 0;
    int max_end = intervals[0][1];

    for (auto& interval : intervals) {
        int start = interval[0];
        int end = interval[1];
        if (max_end <= start) {
            sections++;
        }
        max_end = max(max_end, end);
    }

    return sections >= 2;
}

bool checkValidCuts(int n, vector<vector<int>>& rectangles) {
    vector<vector<int>> x_intervals;
    vector<vector<int>> y_intervals;

    for (auto& rect : rectangles) {
        x_intervals.push_back({rect[0], rect[2]});
        y_intervals.push_back({rect[1], rect[3]});
    }

    return check(x_intervals) || check(y_intervals);
}

/// Unique Path II

/// Time Complexity - O(n * m)
/// Space Complexity - O(n * m)
int Count_Paths(vector<vector<int>>& grid, int i, int j, int m, int n, vector<vector<int>>& dp) {
    if (i >= m || j >= n || grid[i][j] == 1) return 0;     // outside, or an obstacle
    if (i == m - 1 && j == n - 1) return 1;                // reached the goal
    if (dp[i][j] != -1) return dp[i][j];
    return dp[i][j] = Count_Paths(grid, i + 1, j, m, n, dp) + Count_Paths(grid, i, j + 1, m, n, dp);
}

int uniquePathsWithObstacles(vector<vector<int>>& grid) {
    int m = grid.size(), n = grid[0].size();
    vector<vector<int>> dp(m, vector<int>(n, -1));
    return Count_Paths(grid, 0, 0, m, n, dp);
}

/// Unique Path III

/// Time Complexity - O(3^(n * m))
/// Space Complexity - O(n * m) recursion stack
int dx[4] = {-1, 1, 0, 0};
int dy[4] = {0, 0, -1, 1};

int All_Unique_Paths(vector<vector<int>>& grid, int i, int j, int steps, int total_steps) {
    if (i < 0 || j < 0 || i >= grid.size() || j >= grid[0].size() || grid[i][j] == -1) {
        return 0;
    }
    if (grid[i][j] == 2) {
        return steps == total_steps ? 1 : 0;
    }

    grid[i][j] = -1;
    int paths = 0;

    for (int k = 0; k < 4; k++) {
        int x = i + dx[k];
        int y = j + dy[k];
        paths += All_Unique_Paths(grid, x, y, steps + 1, total_steps);
    }

    grid[i][j] = 0;

    return paths;
}

int uniquePathsIII(vector<vector<int>>& grid) {
    int si = 0;
    int sj = 0;
    int total_steps = 0;

    for (int i = 0; i < grid.size(); i++) {
        for (int j = 0; j < grid[0].size(); j++) {
            if (grid[i][j] == 1) {
                si = i;
                sj = j;
            }
            if (grid[i][j] != -1) {
                total_steps++;
            }
        }
    }
    return All_Unique_Paths(grid, si, sj, 1, total_steps);
}

/// Number Of Unique Paths From Top Left To Bottom Right Corner With Exactly K Coins

/// Time Complexity - O(n * m * k)
/// Space Complexity - O(n * m * k)
int dp1[101][101][101];

int Get_Path(vector<vector<int>>& arr, int sum, int i, int j) {
    if (sum < 0 || i < 0 || j < 0) {
        return 0;
    }
    if (i == 0 && j == 0) {
        if (sum == arr[i][j]) {
            return 1;
        }
        return 0;
    }
    if (dp1[i][j][sum] != -1) {
        return dp1[i][j][sum];
    }
    long long paths = 0;
    paths = paths + Get_Path(arr, sum - arr[i][j], i - 1, j);
    paths = paths + Get_Path(arr, sum - arr[i][j], i, j - 1);
    return dp1[i][j][sum] = paths % MOD;
}

int numberOfPaths(vector<vector<int>>& arr, int k) {
    memset(dp1, -1, sizeof(dp1));
    int n = arr.size();
    int m = arr[0].size();
    return Get_Path(arr, k, n - 1, m - 1);
}

/// Path With Maximum Gold

/// Time Complexity - O(g * 3^g) where g = number of cells with gold
/// Space Complexity - O(n * m + g)
int Get_Maximum_Gold(vector<vector<int>>& grid, int i, int j, int n, int m, vector<vector<bool>>& visited) {
    if (i < 0 || j < 0 || i >= n || j >= m || grid[i][j] == 0 || visited[i][j] == true) {
        return 0;
    }

    visited[i][j] = true;
    int temp = 0;

    for (int k = 0; k < 4; k++) {
        int n_x = i + dx[k];
        int n_y = j + dy[k];
        temp = max(temp, Get_Maximum_Gold(grid, n_x, n_y, n, m, visited));
    }

    visited[i][j] = false;
    return (grid[i][j] + temp);
}

int getMaximumGold(vector<vector<int>>& grid) {
    int res = 0;
    int n = grid.size();
    int m = grid[0].size();
    vector<vector<bool>> visited(n, vector<bool>(m, false));

    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) {
            if (grid[i][j] != 0) {
                res = max(res, Get_Maximum_Gold(grid, i, j, n, m, visited));
            }
        }
    }
    return res;
}

/// Minimum Cut Square

/// Time Complexity - O(a * b * (a + b))
/// Space Complexity - O(a * b)
int minCutSquare(int a, int b) {
    vector<vector<int>> dp(a + 1, vector<int>(b + 1, 0));

    for (int i = 1; i <= a; i++) {
        for (int j = 1; j <= b; j++) {
            // If already a square
            if (i == j) {
                dp[i][j] = 1;
            } else {
                dp[i][j] = INT_MAX;

                // Vertical cuts
                for (int k = 1; k < j; k++) {
                    dp[i][j] = min(dp[i][j], dp[i][k] + dp[i][j - k]);
                }

                // Horizontal cuts
                for (int k = 1; k < i; k++) {
                    dp[i][j] = min(dp[i][j], dp[k][j] + dp[i - k][j]);
                }
            }
        }
    }

    return dp[a][b];
}

/// Pacific Atlantic Water Flow

/// Time Complexity - O(n * m)
/// Space Complexity - O(n * m)
void Find_Coordinates(vector<vector<int>>& height, vector<vector<int>>& visited, int i, int j, int last_height) {
    if (i < 0 || j < 0 || i >= height.size() || j >= height[0].size() || visited[i][j] == 1 || last_height > height[i][j]) {
        return;
    }
    visited[i][j] = 1;

    for (int k = 0; k < 4; k++) {
        Find_Coordinates(height, visited, i + dx[k], j + dy[k], height[i][j]);
    }
}

vector<vector<int>> pacificAtlantic(vector<vector<int>>& heights) {
    vector<vector<int>> res;
    int n = heights.size();
    int m = heights[0].size();

    vector<vector<int>> pacific(n, vector<int> (m, 0));
    vector<vector<int>> atlantic(n, vector<int> (m, 0));

    for (int i = 0; i < n; i++) {
        // visit pacific from first col
        Find_Coordinates(heights, pacific, i, 0, -1);

        // visit atlantic from last col
        Find_Coordinates(heights, atlantic, i, m -1, -1);
    }

    for (int j = 0; j < m; j++) {
        // visit pacific from first row
        Find_Coordinates(heights, pacific, 0, j, -1);

        // visit atlantic from last row
        Find_Coordinates(heights, atlantic, n - 1, j, -1);
    }

    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) {
            if (pacific[i][j] == 1 && atlantic[i][j] == 1) {
                res.push_back({i, j});
            }
        }
    }

    return res;
}

/// Trapping Rain Water II

/// Time Complexity - O(n * m * log(n * m))
/// Space Complexity - O(n * m)
int trapRainWater(vector<vector<int>>& arr) {
    int n = arr.size();
    int m = arr[0].size();

    priority_queue<pair<int, pair<int, int>>, vector<pair<int, pair<int, int>>>, greater<pair<int, pair<int, int>>>> pq;
    vector<vector<bool>> visit(n, vector<bool>(m, false));

    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) {
            if (i == 0 || j == 0 || i == n - 1 || j == m - 1) {
                pq.push({arr[i][j], {i, j}});
                visit[i][j] = true;
            }
        }
    }

    int water = 0;
    while (pq.size() != 0) {
        auto it = pq.top();
        pq.pop();
        int height = it.first;
        int x = it.second.first;
        int y = it.second.second;

        for (int k = 0; k < 4; k++) {
            int new_x = x + dx[k];
            int new_y = y + dy[k];

            if (new_x < 0 || new_y < 0 || new_x == n || new_y == m || visit[new_x][new_y] == true) {
                continue;
            }
            if (arr[new_x][new_y] < height) {
                water += height - arr[new_x][new_y];
                pq.push({height, {new_x, new_y}});
            } else {
                pq.push({arr[new_x][new_y], {new_x, new_y}});
            }
            visit[new_x][new_y] = true;
        }
    }
    return water;
}

/// Alphabet Board Path

/// Time Complexity - O(targetLen * 26)
/// Space Complexity - O(26)
struct val {
public:
    int x;
    int y;
    string s;
};

void Alphabet_Board_Helper(char& ch, int& x, int& y, vector<string>& key, string& res, string move) {
    vector<vector<bool>> visited(6, vector<bool>(5, false));
    queue<val> q;
    q.push({x, y, ""});
    visited[x][y] = true;

    while (q.size() != 0) {
        int X = q.front().x;
        int Y = q.front().y;
        string S = q.front().s;
        q.pop();

        if (key[X][Y] == ch) {
            S += '!';
            res += S;
            x = X;
            y = Y;
            return;
        }

        for (int i = 0; i < 4; i++) {
            int XD = dx[i] + X;
            int YD = dy[i] + Y;
            if (XD >= 0 && YD >= 0 && XD < 6 && YD < 5 && visited[XD][YD] == false && key[XD][YD] != '#') {
                visited[XD][YD] = true;
                q.push({XD, YD, S + move[i]});
            }
        }
    }
}

string alphabetBoardPath(string& target) {
    string res = "";
    int x = 0, y = 0;
    vector<string> key = { "abcde", "fghij", "klmno", "pqrst", "uvwxy", "z####" };

    for (char &ch: target) {
        Alphabet_Board_Helper(ch, x, y, key, res, "UDLR");
    }
    return res;
}

/// Minimum Cost Path With Teleportations

/// Time Complexity - O(k * (n * m + maxV)) where maxV = max grid value
/// Space Complexity - O(n * m + maxV)
int minCost(vector<vector<int>>& grid, int k) {
    int m = grid.size(), n = grid[0].size();
    const int INF = INT_MAX / 2;
    const int MAXV = 10000;

    // dp[i][j] = min cost to reach (i,j) using at most `t` teleports (t grows each outer loop)
    vector<vector<int>> dp(m, vector<int>(n, 0));

    // t = 0: only normal right/down moves, no teleports allowed yet
    for (int i = 0; i < m; i++) {
        for (int j = 0; j < n; j++) {
            if (i == 0 && j == 0) continue; // starting cell costs 0, never "paid for"
            int best = INF;
            if (i > 0) best = min(best, dp[i - 1][j]);
            if (j > 0) best = min(best, dp[i][j - 1]);
            dp[i][j] = best + grid[i][j];
        }
    }

    for (int t = 1; t <= k; t++) {
        // bucketMin[v] = cheapest dp cost (from previous t) among cells with grid value == v
        vector<int> bucketMin(MAXV + 2, INF);
        for (int i = 0; i < m; i++)
            for (int j = 0; j < n; j++)
            bucketMin[grid[i][j]] = min(bucketMin[grid[i][j]], dp[i][j]);

        // suffixMin[v] = cheapest dp cost among cells with grid value >= v
        vector<int> suffixMin(MAXV + 2, INF);
        for (int v = MAXV; v >= 0; v--)
            suffixMin[v] = min(bucketMin[v], suffixMin[v + 1]);

        vector<vector<int>> nextDp(m, vector<int>(n, INF));
        for (int i = 0; i < m; i++) {
            for (int j = 0; j < n; j++) {
                int best = suffixMin[grid[i][j]]; // teleport for free into (i, j)
                if (i == 0 && j == 0) best = min(best, 0);
                if (i > 0 && nextDp[i - 1][j] < INF)
                    best = min(best, nextDp[i - 1][j] + grid[i][j]);
                if (j > 0 && nextDp[i][j - 1] < INF)
                    best = min(best, nextDp[i][j - 1] + grid[i][j]);
                nextDp[i][j] = best;
            }
        }
        dp = nextDp;
    }

    return dp[m - 1][n - 1];
}
