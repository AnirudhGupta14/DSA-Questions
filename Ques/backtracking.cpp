#include <bits/stdc++.h>
using namespace std;

/// N-Queens (Print All Solutions)

/// Time Complexity - O(n * n!)
/// Space Complexity - O(n^2) for the board
int board[11][11];

void Print_Matrix(int n) {
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            cout << board[i][j] << " ";
        }
    }
    cout << endl;
    return;
}

bool IsPath_Present(int row, int col, int n) {
    for (int i = row - 1; i >= 0; i--) {
        if (board[i][col] == 1) {
            return false;
        }
    }
    for (int i = row - 1, j = col - 1; i >= 0 && j >= 0; i--, j--) {
        if (board[i][j] == 1) {
            return false;
        }
    }
    for (int i = row - 1, j = col + 1; i >= 0 && j < n; i--, j++) {
        if (board[i][j] == 1) {
            return false;
        }
    }
    return true;
}

void Find_NQueen(int n, int index) {
    if (index == n) {
        Print_Matrix(n);
        return;
    }
    for (int j = 0; j < n; j++) {
        if (IsPath_Present(index, j, n) == true) {
            board[index][j] = 1;
            Find_NQueen(n, 1 + index);
            board[index][j] = 0;
        }
    }
    return;
}

/// N-Queens II

/// Time Complexity - O(n!)
/// Space Complexity - O(n)
unordered_set<int> used_col;
unordered_set<int> used_45D_diagonal;
unordered_set<int> used_135D_diagonal;
int queenCount = 0;

bool Is_Valid(int i, int j) {
    if (used_col.find(j) != used_col.end() || used_45D_diagonal.find(i + j) != used_45D_diagonal.end() || used_135D_diagonal.find(i - j) != used_135D_diagonal.end() ) {
        return false;
    }
    return true;
}

void Helper_N_Queen(int n, int row) {
    if (row == n) {
        queenCount++;
        return;
    }
    for (int j = 0; j < n; j++) {
        if (Is_Valid(row, j) == true) {
            used_col.insert(j);
            used_45D_diagonal.insert(row + j);
            used_135D_diagonal.insert(row - j);

            Helper_N_Queen(n, row + 1);

            used_col.erase(j);
            used_45D_diagonal.erase(row + j);
            used_135D_diagonal.erase(row - j);
        }
    }
}

int totalNQueens(int n) {
    used_col.clear();
    used_45D_diagonal.clear();
    used_135D_diagonal.clear();
    queenCount = 0;
    Helper_N_Queen(n, 0);
    return queenCount;
}

/// Sudoku Solver

/// Time Complexity - O(9^m) where m = number of empty cells
/// Space Complexity - O(m) recursion stack
bool Is_Safe_To_Assign(vector<vector<int>>& input, int i, int j, int ch) {
    for (int k = 0; k < 9; k++) {
        if (input[i][k] == ch || input[k][j] == ch || input[3 * (i / 3) + (k / 3)][3 * (j / 3) + (k % 3)] == ch) {
            return false;
        }
    }
    return true;
}

bool Solve_Sudoku(vector<vector<int>>& input) {
    for (int i = 0; i < 9; i++) {
        for (int j = 0; j < 9; j++) {
            if (input[i][j] == 0) {
                for (int ch = 1; ch <= 9; ch++) {
                    if (Is_Safe_To_Assign(input, i, j, ch) == true) {
                        input[i][j] = ch;
                        if (Solve_Sudoku(input) == true) {
                            return true;
                        }
                        input[i][j] = 0;
                    }
                }
                return false;   // no digit fits in this cell
            }
        }
    }
    return true;   // no empty cell is left, so the board is solved
}

/// Valid Sudoku

/// Time Complexity - O(n * m)
/// Space Complexity - O(n * m)
bool isValidSudoku(const vector<string>& A) {
    if (A.empty()) return true;

    unordered_set<string> st;
    int n = A.size();
    int m = A[0].size();
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) {
            if (A[i][j] != '.') {
                string R = "row" + to_string(i) + A[i][j];
                string C = "col" + to_string(j) + A[i][j];
                int num = ((i / 3) * 3) + j / 3;
                string B = "box" + to_string(num) + A[i][j];
                if (st.find(R) != st.end() || st.find(C) != st.end() || st.find(B) != st.end()) {
                    return false;
                }
                st.insert(R);
                st.insert(C);
                st.insert(B);
            }
        }
    }
    return true;
}

/// Crossword Problem

/// Time Complexity - O((2 * 10 * 10 * L)^w) where w = number of words, L = length of the longest word
/// Space Complexity - O(w * L) recursion stack
void Print_Crossword(char** input) {
    for (int i = 0; i < 10; i++) {
        for (int j = 0; j < 10; j++) {
            cout << input[i][j];
        }
        cout << endl;
    }
}

bool Is_Possible_Horizonatally(char** input, string word, int row, int col) {
    int n = word.size();
    // The cell before the word must be blocked or outside the grid
    if (col - 1 >= 0 && input[row][col - 1] != '+') {
        return false;
    }
    for (int j = 0; j < n; j++) {
        if ((col + j) >= 10) {
            return false;
        }
        if (input[row][col + j] != '-' && input[row][col + j] != word[j]) {
            return false;
        }
    }
    // The cell after the word must be blocked or outside the grid
    if (col + n < 10 && input[row][col + n] != '+') {
        return false;
    }
    return true;
}

bool Is_Possible_Vertically(char** input, string word, int row, int col) {
    int n = word.size();
    // The cell above the word must be blocked or outside the grid
    if (row - 1 >= 0 && input[row - 1][col] != '+') {
        return false;
    }
    for (int i = 0; i < n; i++) {
        if ((row + i) >= 10) {
            return false;
        }
        if (input[row + i][col] != '-' && input[row + i][col] != word[i]) {
            return false;
        }
    }
    // The cell below the word must be blocked or outside the grid
    if (row + n < 10 && input[row + n][col] != '+') {
        return false;
    }
    return true;
}

vector<bool> Fill_Word_Horizonatally(char** input, string word, int row, int col) {
    vector<bool> horizontal;
    int n = word.size();
    for (int j = 0; j < n; j++) {
        if (input[row][col + j] == '-') {
            input[row][col + j] = word[j];
            horizontal.push_back(true);
        } else {
            horizontal.push_back(false);
        }
    }
    return horizontal;
}

vector<bool> Fill_Word_Vertically(char** input, string word, int row, int col) {
    vector<bool> vertical;
    int n = word.size();
    for (int i = 0; i < n; i++) {
        if (input[row + i][col] == '-') {
            input[row + i][col] = word[i];
            vertical.push_back(true);
        } else {
            vertical.push_back(false);
        }
    }
    return vertical;
}

void Unplaced_Horizonatally(char** input, string word, int row, int col, vector<bool> horizontal) {
    int n = word.size();
    for (int j = 0; j < n; j++) {
        if (horizontal[j] == true) {
            input[row][col + j] = '-';
        }
    }
}

void Unplaced_Vertically(char** input, string word, int row, int col, vector<bool> vertical) {
    int n = word.size();
    for (int i = 0; i < n; i++) {
        if (vertical[i] == true) {
            input[row + i][col] = '-';
        }
    }
}

void Fill_Crossword_Puzzle(char** input, vector<string>& word, int k) {
    if (k == (int)word.size()) {
        Print_Crossword(input);
        return;
    }
    for (int i = 0; i < 10; i++) {
        for (int j = 0; j < 10; j++) {
            if (input[i][j] == '-' || input[i][j] == word[k][0]) {
                if (Is_Possible_Horizonatally(input, word[k], i, j) == true) {
                    vector<bool> horizontal = Fill_Word_Horizonatally(input, word[k], i, j);
                    Fill_Crossword_Puzzle(input, word, k + 1);
                    Unplaced_Horizonatally(input, word[k], i, j, horizontal);
                }
                if (Is_Possible_Vertically(input, word[k], i, j) == true) {
                    vector<bool> vertical = Fill_Word_Vertically(input, word[k], i, j);
                    Fill_Crossword_Puzzle(input, word, k + 1);
                    Unplaced_Vertically(input, word[k], i, j, vertical);
                }
            }
        }
    }
    return;
}

/// Next Greater Numerically Balanced Number

/// Time Complexity - O(7^L) where L = 7 (max digits), so it is effectively constant
/// Space Complexity - O(L) recursion stack + O(r) for the list of balanced numbers, r is small
bool isBeautiful(const vector<int>& count) {
    for (int d = 1; d <= 7; ++d) {
        if (count[d] != 0 && count[d] != d) {
            return false;
        }
    }
    return true;
}

void generateBeautiful(long num, vector<int>& count, vector<int>& list) {
    if (num > 0 && isBeautiful(count)) {
        list.push_back((int)num);
    }

    if (num > 1224444) return;

    for (int d = 1; d <= 7; d++) {
        if (count[d] < d) {
            count[d]++;
            generateBeautiful(num * 10 + d, count, list);
            count[d]--;
        }
    }
}

int nextBeautifulNumber(int n) {
    vector<int> list;
    vector<int> count(10, 0);

    generateBeautiful(0, count, list);
    sort(list.begin(), list.end());

    auto it = upper_bound(list.begin(), list.end(), n);
    return (it != list.end()) ? *it : -1;
}

/// Letter Combinations Of A Phone Number

/// Time Complexity - O(n * 4^n)
/// Space Complexity - O(n * 4^n) for the output, O(n) recursion stack
vector<string> phoneOutput;
vector<string> phoneMap;

void Words_From_Digits(const string& str, string temp, int idx) {
    if (idx == (int)str.size()) {
        phoneOutput.push_back(temp);
        return;
    }
    string letters = phoneMap[str[idx] - '0'];
    for (int i = 0; i < letters.size(); i++) {
        Words_From_Digits(str, temp + letters[i], idx + 1);
    }
}

vector<string> letterCombinations(string str) {
    phoneOutput.clear();
    phoneMap = {"0", "1", "abc", "def", "ghi", "jkl", "mno", "pqrs", "tuv", "wxyz"};
    if (str.empty()) return phoneOutput;

    Words_From_Digits(str, "", 0);
    return phoneOutput;
}

/// Unique Partitions

/// Time Complexity - O(2^n)
/// Space Complexity - O(n) recursion stack, plus the output
vector<vector<int>> ans;

void Get_Unique_Partitions(vector<int>& arr, int idx, int target, vector<int>& out) {
    if (target == 0) {
        ans.push_back(out);
        return;
    }

    if (idx <= -1) {
        return;
    }

    if (arr[idx] <= target) {
        out.push_back(arr[idx]);
        Get_Unique_Partitions(arr, idx, target - arr[idx], out);
        out.pop_back();
    }
    Get_Unique_Partitions(arr, idx - 1, target, out);
}

vector<vector<int>> UniquePartitions(int n) {
    ans.clear();
    vector<int> arr;
    for (int i = 0; i < n; i++) {
        arr.push_back(i + 1);
    }

    vector<int> out;
    Get_Unique_Partitions(arr, n - 1, n, out);
    return ans;
}

/// Subsets II (Subsets With Duplicate Elements)

/// Time Complexity - O(n * 2^n + nlogn)
/// Space Complexity - O(n) recursion stack, O(n * 2^n) for the output
void Generate_Subsets(vector<int>& arr, int n, vector<vector<int>>& output, vector<int>& temp, int idx) {
    output.push_back(temp);
    for (int i = idx; i < n; i++) {
        // Skip duplicates at the same level
        if (i != idx && arr[i - 1] == arr[i]) {
            continue;
        }
        temp.push_back(arr[i]);
        Generate_Subsets(arr, n, output, temp, i + 1);
        temp.pop_back();
    }
}

vector<vector<int>> Get_Subsequence(vector<int>& arr, int n) {
    vector<vector<int>> output;
    vector<int> temp;
    sort(arr.begin(), arr.end());
    // The DFS order is already lexicographically sorted
    Generate_Subsets(arr, n, output, temp, 0);
    return output;
}

/// Combination Sum (Unique Digits)

/// Time Complexity - O(2^(n + t / m)) where t = sum, m = smallest element
/// Space Complexity - O(n + t / m) recursion stack, plus the output
void Combination_Sum_Helper(vector<int>& arr, int n, vector<vector<int>>& output, vector<int>& temp, int idx, int sum) {
    if (idx == n) {
        if (sum == 0) {
            output.push_back(temp);
        }
        return;
    }
    if (arr[idx] <= sum) {
        temp.push_back(arr[idx]);
        Combination_Sum_Helper(arr, n, output, temp, idx, sum - arr[idx]);
        temp.pop_back();
    }
    Combination_Sum_Helper(arr, n, output, temp, idx + 1, sum);
}

vector<vector<int>> Combination_Sum(vector<int>& arr, int n, int sum) {
    vector<vector<int>> output;
    vector<int> temp;
    Combination_Sum_Helper(arr, n, output, temp, 0, sum);
    sort(output.begin(), output.end());
    return output;
}

/// Combination Sum (Duplicate Digits)

/// Time Complexity - O(nlogn + 2^(n + t / m)) where t = sum, m = smallest element
/// Space Complexity - O(n + t / m) recursion stack, plus the output
void Combination_Sum_Helper(vector<int>& arr, int n, vector<vector<int>>& output, vector<int>& temp, int idx, int sum, bool prevTaken) {
    if (idx == n) {
        if (sum == 0) {
            output.push_back(temp);
        }
        return;
    }

    // take arr[idx] once. If it equals the previous element and that one was skipped,
    // taking it would repeat a combination we already have.
    bool repeatCase = (idx > 0 && arr[idx] == arr[idx - 1] && !prevTaken);
    if (arr[idx] <= sum && !repeatCase) {
        temp.push_back(arr[idx]);
        Combination_Sum_Helper(arr, n, output, temp, idx + 1, sum - arr[idx], true);   // idx + 1: used only once
        temp.pop_back();
    }

    // skip arr[idx]
    Combination_Sum_Helper(arr, n, output, temp, idx + 1, sum, false);
}

vector<vector<int>> Combination_Sum(vector<int> arr, int n, int sum) {
    sort(arr.begin(), arr.end());                          // equal values must be neighbours
    vector<vector<int>> output;
    vector<int> temp;
    Combination_Sum_Helper(arr, n, output, temp, 0, sum, true);
    sort(output.begin(), output.end());
    return output;
}

/// Combination Sum IV

/// Time Complexity - O(n * target)
/// Space Complexity - O(target)
unsigned int combinationSum4_Helper(vector<int>& nums, int target, vector<long long>& memo) {
    if (target == 0) return 1;
    if (target < 0) return 0;
    if (memo[target] != -1) return memo[target];

    // Unsigned, so intermediate overflow wraps around instead of being undefined
    unsigned int count = 0;
    for (int num : nums) {
        count += combinationSum4_Helper(nums, target - num, memo);
    }
    return memo[target] = count;
}

int combinationSum4(vector<int>& nums, int target) {
    vector<long long> memo(target + 1, -1);
    return combinationSum4_Helper(nums, target, memo);
}

/// Generate Parentheses

/// Time Complexity - O(4^n / sqrt(n)) - O(n · Cₙ)
/// Space Complexity - O(n) recursion stack, O(4^n / sqrt(n)) for the output
vector<string> parenthesesOutput;
void Get_Possible_Parenthese(int open, int close, string& temp) {
    if (open == 0 && close == 0) { parenthesesOutput.push_back(temp); return; }
    if (open != 0) {
        temp.push_back('(');
        Get_Possible_Parenthese(open - 1, close, temp);
        temp.pop_back();
    }
    if (close > open) {
        temp.push_back(')');
        Get_Possible_Parenthese(open, close - 1, temp);
        temp.pop_back();
    }
}

/// Find All Permutations (Unique Numbers)

/// Time Complexity - O(n * n!)
/// Space Complexity - O(n) recursion stack, O(n * n!) for the output
vector<vector<int>> permutationsOut;
void Get_All_Permutations(vector<int>& arr, int n, vector<int>& temp, vector<bool>& find) {
    if (temp.size() == n) {
        permutationsOut.push_back(temp);
        return;
    }
    for (int i = 0; i < n; i++) {
        if (find[i] == false) {
            find[i] = true;
            temp.push_back(arr[i]);
            Get_All_Permutations(arr, n, temp, find);
            find[i] = false;
            temp.pop_back();
        }
    }
}

vector<vector<int>> uniquePerms(vector<int> arr, int n) {
    permutationsOut.clear();
    vector<bool> find(n, false);
    vector<int> temp;
    Get_All_Permutations(arr, n, temp, find);
    return permutationsOut;
}

/// Find All Permutations (Duplicate Numbers)

/// Time Complexity - O(n * n!)
/// Space Complexity - O(n) recursion stack, O(n * n!) for the output
void backtrack(vector<int>& nums, vector<bool>& used, vector<int>& current, vector<vector<int>>& result) {
    // Base case: a complete permutation
    if (current.size() == nums.size()) {
        result.push_back(current);
        return;
    }

    for (int i = 0; i < nums.size(); i++) {
        if (used[i]) continue;

        // Skip a duplicate if its previous copy is not used in the current path
        if (i > 0 && nums[i] == nums[i - 1] && !used[i - 1]) {
            continue;
        }

        used[i] = true;
        current.push_back(nums[i]);
        backtrack(nums, used, current, result);
        used[i] = false;
        current.pop_back();
    }
}

vector<vector<int>> permuteUnique(vector<int> nums) {
    sort(nums.begin(), nums.end());   // duplicates must be next to each other
    vector<vector<int>> result;
    vector<bool> used(nums.size(), false);
    vector<int> current;
    backtrack(nums, used, current, result);
    return result;
}

/// Kth Permutation Sequence

/// Time Complexity - O(n^2)
/// Space Complexity - O(n)
string Get_Kth_Permutation(int n, int k) {
    string res = "";
    vector<int> nums;
    int fact = 1;
    for (int i = 1; i < n; i++) {
        fact = fact * i;
        nums.push_back(i);
    }
    nums.push_back(n);
    k = k - 1;
    while (true) {
        res += to_string(nums[k / fact]);
        nums.erase(nums.begin() + k / fact);
        if (nums.size() == 0) {
            break;
        }
        k = k % fact;
        fact = fact / nums.size();
    }
    return res;
}

/// K-th Lexicographical Happy String Of Length N (Backtracking)

/// Time Complexity - O(n * min(k, 3 * 2^(n - 1)))
/// Space Complexity - O(n) recursion stack
void Get_Kth_Happy_String(int n, int& k, string& res, const string& str, string& temp) {
    // Stop as soon as the answer is found
    if (k <= 0) return;

    if ((int)temp.size() == n) {
        k--;
        if (k == 0) {
            res = temp;
        }
        return;
    }

    for (int i = 0; i < str.size(); i++) {
        if (temp.size() > 0 && temp.back() == str[i]) {
            continue;
        }
        temp.push_back(str[i]);
        Get_Kth_Happy_String(n, k, res, str, temp);
        temp.pop_back();
    }
}

string getHappyString_Backtracking(int n, int k) {
    string res = "";
    string str = "abc";
    string temp = "";
    Get_Kth_Happy_String(n, k, res, str, temp);
    return res;
}

/// K-th Lexicographical Happy String Of Length N (Math)

/// Time Complexity - O(n)
/// Space Complexity - O(n) for the result, O(1) extra
string getHappyString(int n, int k) {
    // Total possible happy strings = 3 * 2^(n-1)
    long long total = 3 * (1 << (n - 1));
    if (k > total) return "";

    string res = "";
    vector<char> chars = {'a', 'b', 'c'};

    // 1. Determine the first character
    long long blockSize = total / 3;
    int index = (k - 1) / blockSize;
    res += chars[index];
    k -= index * blockSize;

    // 2. Determine the remaining n-1 characters
    for (int i = 1; i < n; i++) {
        blockSize /= 2;
        vector<char> nextChars;
        for (char c : chars) {
            if (c != res.back()) nextChars.push_back(c);
        }

        index = (k - 1) / blockSize;
        res += nextChars[index];
        k -= index * blockSize;
    }

    return res;
}

/// Tug Of War

/// Time Complexity - O(n * 2^n)
/// Space Complexity - O(n)
int minDiff = INT_MAX;
vector<vector<int>> tugResult(2);
void Tug_Of_War(vector<int>& arr, int idx, vector<int>& set1, vector<int>& set2, int sum1, int sum2) {
    if (idx == arr.size()) {
        int ans = abs(sum1 - sum2);
        if (ans < minDiff) {
            minDiff = ans;
            tugResult[0] = set1;
            tugResult[1] = set2;
        }
        return;
    }
    // Each set can hold at most ceil(n / 2) elements
    if (set1.size() < (arr.size() + 1) / 2) {
        set1.push_back(arr[idx]);
        Tug_Of_War(arr, idx + 1, set1, set2, sum1 + arr[idx], sum2);
        set1.pop_back();
    }
    if (set2.size() < (arr.size() + 1) / 2) {
        set2.push_back(arr[idx]);
        Tug_Of_War(arr, idx + 1, set1, set2, sum1, sum2 + arr[idx]);
        set2.pop_back();
    }
}

vector<vector<int>> tugOfWar(vector<int>& arr) {
    minDiff = INT_MAX;
    tugResult.assign(2, vector<int>());
    vector<int> set1, set2;
    Tug_Of_War(arr, 0, set1, set2, 0, 0);
    return tugResult;
}

/// Solving Cryptarithmetic Puzzles

/// Time Complexity - O(P(10, U) * L) where U = number of unique letters (<= 10), L = total length of the 3 words
/// Space Complexity - O(U) recursion stack + O(K * U) for the stored answers, K = number of solutions
vector<vector<pair<char, int>>> final_ans;
long long Get_Word_Value(const string& str, unordered_map<char, int>& mp) {
    long long num = 0;
    for (int i = 0; i < str.size(); i++) {
        num = num * 10 + mp[str[i]];
    }
    return num;
}

void Cryptarithmetic_Path_Helper(int idx, const string& unique, vector<bool>& visited, unordered_map<char, int>& mp, const string& str1, const string& str2, const string& str_res) {
    if (idx == unique.size()) {
        // A word cannot start with 0
        if ((str1.size() > 1 && mp[str1[0]] == 0) || (str2.size() > 1 && mp[str2[0]] == 0) || (str_res.size() > 1 && mp[str_res[0]] == 0)) {
            return;
        }

        if (Get_Word_Value(str1, mp) + Get_Word_Value(str2, mp) == Get_Word_Value(str_res, mp)) {
            vector<pair<char, int>> temp;
            for (auto it = mp.begin(); it != mp.end(); it++) {
                temp.push_back({it->first, it->second});
            }
            final_ans.push_back(temp);
        }
        return;
    }
    for (int i = 0; i < visited.size(); i++) {
        if (visited[i] == false) {
            visited[i] = true;
            mp[unique[idx]] = i;
            Cryptarithmetic_Path_Helper(idx + 1, unique, visited, mp, str1, str2, str_res);
            visited[i] = false;
            mp[unique[idx]] = -1;
        }
    }
}

vector<vector<pair<char, int>>> Cryptarithmetic_Path(string str1, string str2, string str_res) {
    unordered_map<char, int> mp;
    for (int i = 0; i < str1.size(); i++) {
        mp[str1[i]] = -1;
    }
    for (int i = 0; i < str2.size(); i++) {
        mp[str2[i]] = -1;
    }
    for (int i = 0; i < str_res.size(); i++) {
        mp[str_res[i]] = -1;
    }

    string unique = "";
    for (auto x : mp) {
        unique += x.first;
    }
    vector<bool> visited(10, false);
    Cryptarithmetic_Path_Helper(0, unique, visited, mp, str1, str2, str_res);
    return final_ans;
}
