#include<bits/stdc++.h>
using namespace std;

/// N - Queen Problem

/// Space Complexity - O(n^2) 
/// Time Complexity - O(n * n!)
int board[11][11];

void Print_Matrix(int n)
{
    for(int i=0; i<n; i++)
    {
        for(int j=0; j<n; j++)
        {
            cout<<board[i][j]<<" ";
        }
    }
    cout<<endl;
    return;
}

bool IsPath_Present(int row, int col, int n)
{
    for(int i=row-1; i>=0; i--)
    {
        if(board[i][col] == 1)
        {
            return false;
        }
    }
    for(int i=row-1,j=col-1; i>=0 && j>=0; i--, j--)
    {
        if(board[i][j] == 1)
        {
            return false;
        }
    }
    for(int i=row-1,j=col+1; i>=0 && j<n; i--, j++)
    {
        if(board[i][j] == 1)
        {
            return false;
        }
    }
    return true;
}

void Find_NQueen(int n, int index)
{
    if(index == n)
    {
        Print_Matrix(n);
        return;
    }
    for(int j=0; j<n; j++)
    {
        if(IsPath_Present(index, j, n) == true)
        {
            board[index][j] = 1;
            Find_NQueen(n, 1 + index);
            board[index][j] = 0;
        }
    }
    return;
}

/// N-Queens II

/// Space Complexity - O(1) 
/// Time Complexity - O(n * n!)
unordered_set<int> used_col;
unordered_set<int> used_45D_diagonal;
unordered_set<int> used_135D_diagonal;
int sum = 0;

bool Is_Valid(int i, int j)
{
    if(used_col.find(j) != used_col.end() || used_45D_diagonal.find(i + j) != used_45D_diagonal.end() || used_135D_diagonal.find(i - j) != used_135D_diagonal.end() )
    {
        return false;
    }
    return true;
}

void Helper_N_Queen(int n, int row)
{
    if(row == n)
    {
        sum++;
        return;
    }
    for(int j=0; j<n; j++)
    {
        if(Is_Valid(row, j) == true)
        {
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

/// Sudoku Problem

/// Space Complexity - O(1) 
/// Time Complexity - O(n^4)
bool Is_Safe_To_Assign(vector<vector<int>>& input, int i, int j, int ch)
{
    for(int k=0; k<9; k++)
    {
        if(input[i][k] == ch || input[k][j] == ch || input[3 * (i / 3) + (k / 3)][3 * (j / 3) + (k % 3)] == ch)
        {
            return false;
        }
    }
    return true;
}

bool Solve_Sudoku(vector<vector<int>> input)
{
    for(int i=0; i<9; i++)
    {
        for(int j=0; j<9; j++)
        {
            if(input[i][j] == 0)
            {
                for(int ch=1; ch<=9; ch++)
                {
                   if(Is_Safe_To_Assign(input, i, j, ch) == true)
                   {
                       input[i][j] = ch;
                       if(Solve_Sudoku(input) == true)
                       {
                           return true;
                       }
                       input[i][j] = 0;
                   }
                }
                return false;
            }
        }
    }
    return false;
}

/// Valid Sudoko

/// Space Complexity - O(n) 
/// Time Complexity - O(n * m)
int isValidSudoku(const vector<string>& A)
{
    unordered_set<string> st;
    int n = A.size();
    int m = A[0].size();
    for(int i=0; i<n; i++)
    {
        for(int j=0; j<m; j++)
        {
            if(A[i][j] != '.')
            {
                string R = "row" + to_string(i) + A[i][j];
                string C = "col" + to_string(j) + A[i][j];
                int num = ((i / 3) * 3) + j / 3;
                string B = "box" + to_string(num) + A[i][j];
                if(st.find(R) != st.end() || st.find(C) != st.end() || st.find(B) != st.end())
                {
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

/// Space Complexity - O(n) 
/// Time Complexity - O(n * m)
void Print_Crossword(char** input)
{
    for(int i=0; i<10; i++)
    {
        for(int j=0; j<10; j++)
        {
            cout<<input[i][j];
        }
        cout<<endl;
    }
}

bool Is_Possible_Horizonatally(char** input, string word, int row, int col)
{
    int n = word.size();
    if(col - 1 >= 0 && input[row][col - 1] != '+')
    {
        return false;
    }
    for(int j=0; j<n; j++)
    {
        if((col + j) >= 10)
        {
            return false;
        }
        if(input[row][col + j] == '-' || input[row][col + j] == word[j])
        {
            continue;
        }
        else
        {
            return false;
        }
    }
    return true;
}

bool Is_Possible_Vertically(char** input, string word, int row, int col)
{
    int n = word.size();
    if(row - 1 >= 0 && input[row - 1][col] != '+')
    {
        return false;
    }
    for(int i=0; i<n; i++)
    {
        if((row + i) >= 10)
        {
            return false;
        }
        if(input[row + i][col] == '-' || input[row + i][col] == word[i])
        {
            continue;
        }
        else
        {
            return false;
        }
    }
    return true;
}

vector<bool> Fill_Word_Horizonatally(char** input, string word, int row, int col)
{
    vector<bool> horizontal;
    int n = word.size();
    for(int j=0; j<n; j++)
    {
        if(input[row][col + j] == '-')
        {
            input[row][col + j] = word[j];
            horizontal.push_back(true);
        }
        else
        {
            horizontal.push_back(false);
        }
    }
    return horizontal;
}

vector<bool> Fill_Word_Vertically(char** input, string word, int row, int col)
{
    vector<bool> vertical;
    int n = word.size();
    for(int i=0; i<n; i++)
    {
        if(input[row + i][col] == '-')
        {
            input[row + i][col] = word[i];
            vertical.push_back(true);
        }
        else
        {
            vertical.push_back(false);
        }
    }
    return vertical;
}

void Unplaced_Horizonatally(char** input, string word, int row, int col, vector<bool> horizontal)
{
    int n = word.size();
    for(int j=0; j<n; j++)
    {
        if(horizontal[j] == true)
        {
            input[row][col + j] = '-';
        }
    }
}

void Unplaced_Vertically(char** input, string word, int row, int col, vector<bool> vertical)
{
    int n = word.size();
    for(int i=0; i<n; i++)
    {
        if(vertical[i] == true)
        {
            input[row + i][col] = '-';
        }
    }
}

void Fill_Crossword_Puzzle(char** input, vector<string>& word, int k)
{
    if(k == word.size())
    {
        Print_Crossword(input);
        return;
    }
    for(int i=0; i<10; i++)
    {
        for(int j=0; j<10; j++)
        {
            if(input[i][j] == '-' || input[i][j] == word[k][0])
            {
                if(Is_Possible_Horizonatally(input, word[k], i, j) == true)
                {
                    vector<bool> horizontal = Fill_Word_Horizonatally(input, word[k], i, j);
                    Fill_Crossword_Puzzle(input, word, k + 1);
                    Unplaced_Horizonatally(input, word[k], i, j, horizontal);

                }
                if(Is_Possible_Vertically(input, word[k], i, j) == true)
                {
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

/// Space Complexity - O(n * 4^n) 
/// Time Complexity - O(n * 4^n)
bool isBeautiful(const vector<int>& count) 
{
    for (int d = 1; d <= 7; ++d) 
    {
        if (count[d] != 0 && count[d] != d) 
        {
            return false;
        }
    }
    return true;
}

int nextBeautifulNumber(int n)
{
    vector<int> list;
    vector<int> count(10, 0);

    generate(0, count, list);
    sort(list.begin(), list.end());

    auto it = upper_bound(list.begin(), list.end(), n);
    return (it != list.end()) ? *it : -1; 
}

void generate(long num, vector<int>& count, vector<int>& list) 
{
    if (num > 0 && isBeautiful(count)) 
    {
        list.push_back((int)num);
    }
        
    if (num > 1224444) return;

    for (int d = 1; d <= 7; ++d) 
    {
        if (count[d] < d) 
        {
            count[d]++;
            generate(num * 10 + d, count, list);
            count[d]--;
        }
    }
}

/// Possible Words From Phone Digits

/// Space Complexity - O(n * 4^n) 
/// Time Complexity - O(n * 4^n)
vector<string> output;
vector<string> input;

void Words_From_Digits(string str, string temp, int idx)
{
    if(idx == str.size())
    {
        output.push_back(temp);
        return;
    }
    int size = input[str[idx] - '0'].size();
    for(int i=0; i<size; i++)
    {
        Words_From_Digits(str, temp + input[str[idx] - '0'][i], idx + 1);
    }
}

vector<string> letterCombinations(string str)
{
    input = {"0", "1", "abc", "def", "ghi", "jkl", "mno", "pqrs", "tuv", "wxyz", ""};
    Words_From_Digits(str, "", 0);
    return output;
}

/// Unique Partitions

/// Space Complexity - O(2^n) 
/// Time Complexity - O(2^n)
vector<vector<int>> ans;

void Get_Unique_Partitions(vector<int>& arr, int idx, int target, vector<int>& out)
{
    if(target == 0)
    {
        ans.push_back(out);
        return;
    }

    if(idx <= -1)
    {
        return;
    }

    if(arr[idx] <= target)
    {
        out.push_back(arr[idx]);
        Get_Unique_Partitions(arr, idx, target - arr[idx], out);
        out.pop_back();
    }
    Get_Unique_Partitions(arr, idx - 1, target, out);
}

vector<vector<int>> UniquePartitions(int n)
{
    vector<int> arr;

    for(int i=0; i<n; i++)
    {
        arr.push_back(i + 1);
    }

    vector<int> out;
    Get_Unique_Partitions(arr, n - 1, n, out);

    return ans;
}

/// Generate All Subset(Subsequence) With Duplicate Elements Present

/// Space Complexity - O(2^n) 
/// Time Complexity - O(n * 2^n + nlogn)
void Generate_Subsets(vector<int>& arr, int n, vector<vector<int>>& output, vector<int> temp, int idx)
{
    output.push_back(temp);
    for(int i=idx; i<n; i++)
    {
        if(i != idx && arr[i - 1] == arr[i])
        {
            continue;
        }
        temp.push_back(arr[i]);
        Generate_Subsets(arr, n, output, temp, i + 1);
        temp.pop_back();
    }
}

vector<vector<int>> Get_Subsequence(vector<int>& arr, int n)
{
    vector<vector<int>> output;
    vector<int> temp;
    sort(arr.begin(), arr.end());
    Generate_Subsets(arr, n, output, temp, 0);
    sort(output.begin(), output.end());
    return output;
}

/// Combination Sum (Unique Digits)

/// Space Complexity - O(2^n) 
/// Time Complexity - O(2^n)
void Combination_Sum_Helper(vector<int>& arr, int n, vector<vector<int>>& output, vector<int>& temp, int idx, int sum)
{
    if(idx == n)
    {
        if(sum == 0)
        {
            output.push_back(temp);
        }
        return;
    }
    if(arr[idx] <= sum)
    {
        temp.push_back(arr[idx]);
        Combination_Sum_Helper(arr, n, output, temp, idx, sum - arr[idx]);
        temp.pop_back();
    }
    Combination_Sum_Helper(arr, n, output, temp, idx + 1, sum);
}

vector<vector<int>> Combination_Sum(vector<int>& arr, int n, int sum)
{
    vector<vector<int>> output;
    vector<int> temp;
    Combination_Sum_Helper(arr, n, output, temp, 0, sum);
    sort(output.begin(), output.end());
    return output;
}

/// Combination Sum (Duplicate Digits)

/// Space Complexity - O(2^n) 
/// Time Complexity - O(2^n)
vector<vector<int>> combinationSum(vector<int> A, int sum)
{
    vector<vector<int>> output;
    vector<int> temp;
    sort(A.begin(), A.end());
    vector<int> arr;
    arr.push_back(A[0]);
    for(int i=1; i<A.size(); i++)
    {
        if(A[i - 1] != A[i])
        {
            arr.push_back(A[i]);
        }
    }
    int n = arr.size();
    Combination_Sum_Helper(arr, n, output, temp, 0, sum);
    sort(output.begin(), output.end());
    return output;
}

/// Combination Sum IV

/// Space Complexity - O(target) 
/// Time Complexity - O(n * target)
int combinationSum4(vector<int>& nums, int target) 
{
    vector<int> memo(target + 1, -1);
    return helper(nums, target, memo);
}

int helper(vector<int>& nums, int target, vector<int>& memo) 
{
    if (target == 0) return 1;
    if (target < 0) return 0;
    if (memo[target] != -1) return memo[target];

    int count = 0;
    for (int num : nums) 
    {
        count += helper(nums, target - num, memo);
    }
    return memo[target] = count;
}

/// Generate Parentheses

/// Space Complexity - O(2 * n) 
/// Time Complexity - O(2^2n)
vector<string> output;
void Get_Possible_Parenthese(int open, int close, string temp)
{
    if(open == 0 && close == 0)
    {
        output.push_back(temp);
        return;
    }
    if(open != 0)
    {
        Get_Possible_Parenthese(open - 1, close, temp + '(');
    }
    if(close > open)
    {
        Get_Possible_Parenthese(open, close - 1, temp + ')');
    }
}

vector<string> AllParenthesis(int n)
{
    int open = n;
    int close = n;
    string temp = "";
    Get_Possible_Parenthese(open, close, temp);
    return output;
}

/// Find All Permutations (Unique Numbers)

/// Space Complexity - O(n!) 
/// Time Complexity - O(n * n!)
vector<vector<int>> out;
void Get_All_Permutations(vector<int>& arr, int n, vector<int> temp, vector<bool> find)
{
    if(temp.size() == n)
    {
        out.push_back(temp);
        return;
    }
    for(int i=0; i<n; i++)
    {
        if(find[i] == false)
        {
            find[i] = true;
            temp.push_back(arr[i]);
            Get_All_Permutations(arr, n, temp, find);
            find[i] = false;
            temp.pop_back();
        }
    }
}

vector<vector<int>> uniquePerms(vector<int> arr ,int n)
{
    vector<bool> find(n, false);
    vector<int> temp;
    Get_All_Permutations(arr, n, temp, find);
    return out;
}

/// Find All Permutations (Duplicate Numbers)

/// Space Complexity - O(n!) 
/// Time Complexity - O(n * n!)
set<vector<int>> st;
void Get_All_Permutations(vector<int>& arr, int n, vector<int> temp, vector<bool> find)
{
    if(temp.size() == n)
    {
        st.insert(temp);

        return;
    }
    for(int i=0; i<n; i++)
    {
        if(find[i] == false)
        {
            find[i] = true;
            temp.push_back(arr[i]);
            Get_All_Permutations(arr, n, temp, find);
            find[i] = false;
            temp.pop_back();
        }
    }
}

vector<vector<int>> uniquePerms(vector<int> arr ,int n)
{
    vector<vector<int>> output;
    vector<bool> find(n, false);
    vector<int> temp;
    Get_All_Permutations(arr, n, temp, find);
    auto it = st.begin();
    while(it != st.end())
    {
        output.push_back(*it);
        it++;
    }
    return output;
}

/// Kth Permutation Sequence

/// Space Complexity - O(n!) 
/// Time Complexity - O(n * n!)
string Get_Kth_Permutation(int n, int k)
{
    string res = "";
    vector<int> nums;
    int fact = 1;
    for(int i=1; i<n; i++)
    {
        fact = fact * i;
        nums.push_back(i);
    }
    nums.push_back(n);
    k = k - 1;
    while(true)
    {
        res = res + to_string(nums[k / fact]);
        nums.erase(nums.begin() + k / fact);
        if(nums.size() == 0)
        {
            break;
        }
        k = k % fact;
        fact = fact / nums.size();
    }
    return res;
}

/// The k-th Lexicographical String of All Happy Strings of Length n

/// Space Complexity - O(1) 
/// Time Complexity - O(3^n)
void Get_Kth_Happy_String(int n, int& k, string& res, string str, string temp)
{
    if(temp.size() == n)
    {
		k--;
		if(k == 0)
        {
			res = temp;
		}
        return;
	}

    if(temp.size() > n || k < 0)
    {
        return;
    }

	for(int i=0; i<str.size(); i++)
	{
		if(temp.size() > 0 && temp.back() == str[i])
        {
            continue;
        }
        temp.push_back(str[i]);
        Get_Kth_Happy_String(n, k, res, str, temp);
		temp.pop_back();
    }
}

string getHappyString(int n, int k)
{
    string res = "";
	string str = "abc";
	string temp = "";
    Get_Kth_Happy_String(n, k, res, str, temp);
	return res;
}

/// Tug of War

/// Space Complexity - O(2) 
/// Time Complexity - O(2^n)
int diff = INT_MAX;
vector<vector<int>> res(2);
void Tug_Of_War(vector<int>& arr, int idx, vector<int>& set1, vector<int>& set2, int sum1, int sum2)
{
    if(idx == arr.size())
    {
        int ans = abs(sum1 - sum2);
        if(ans < diff)
        {
            diff = ans;
            res[0] = set1;
            res[1] = set2;
        }
        return;
    }
    if(set1.size() < (arr.size() + 1) / 2)
    {
        set1.push_back(arr[idx]);
        Tug_Of_War(arr, idx + 1, set1, set2, sum1 + arr[idx], sum2);
        set1.pop_back();
    }
    if(set2.size() < (arr.size() + 1) / 2)
    {
        set2.push_back(arr[idx]);
        Tug_Of_War(arr, idx + 1, set1, set2, sum1, sum2 + arr[idx]);
        set2.pop_back();
    }
}

/// Solving Cryptarithmetic Puzzles

/// Space Complexity - O(k + n + k * n) where k = number of unique characters , n = 10
/// Time Complexity - O(n * k^k)
vector<vector<pair<char,int>>> final_ans;
void Cryptarithmetic_Path_Helper(int idx, string unique, vector<bool>& visited, unordered_map<char,int>& mp, string str1, string str2, string str_res)
{
    if(idx == unique.size())
    {
        int num1 = 0;
        for(int i=0; i<str1.size(); i++)
        {
            num1 += mp[str1[i]];
        }

        int num2 = 0;
        for(int i=0; i<str2.size(); i++)
        {
            num2 += mp[str2[i]];
        }

        int num_res = 0;
        for(int i=0; i<str_res.size(); i++)
        {
            num_res += mp[str_res[i]];
        }

        if(num1 + num2 == num_res)
        {
            vector<pair<char,int>> temp;
            auto it = mp.begin();
            while(it != mp.end())
            {
                temp.push_back({it->first, it->second});
                it++;
            }
            final_ans.push_back(temp);
        }
        return;
    }
    for(int i=0; i<visited.size(); i++)
    {
        if(visited[i] == false)
        {
            visited[i] = true;
            mp[unique[idx]] = i;
            Cryptarithmetic_Path_Helper(idx + 1, unique, visited, mp, str1, str2, str_res);
            visited[i] = false;
            mp[unique[idx]] = -1;
        }
    }
}

vector<vector<pair<char,int>>> Cryptarithmetic_Path(string str1, string str2, string str_res)
{
    unordered_map<char,int> mp;
    for(int i=0; i<str1.size(); i++)
    {
        mp[str1[i]] = -1;
    }
    for(int i=0; i<str2.size(); i++)
    {
        mp[str2[i]] = -1;
    }
    for(int i=0; i<str_res.size(); i++)
    {
        mp[str_res[i]] = -1;
    }

    string unique = "";
    for(auto x : mp)
    {
        unique += x.first;
    }
    vector<bool> visited(10, false);
    Cryptarithmetic_Path_Helper(0, unique, visited, mp, str1, str2, str_res);
    return final_ans;
}