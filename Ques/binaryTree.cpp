#include<bits/stdc++.h>
using namespace std;

class TreeNode
{
    public:
    int val;
    TreeNode* left;
    TreeNode* right;

    TreeNode(int val)
    {
        this->val = val;
        this->left = NULL;
        this->right = NULL;
    }
};

/// Lowest Common Ancestor

/// Space Complexity - O(h) where h = height of Binary Tree
/// Time Complexity - O(n) 
TreeNode* Find_Lowest_Commom_Ancestor(TreeNode* root, int a, int b)
{
    if(root == NULL)
    {
        return NULL;
    }
    if(root->val == a || root->val == b)
    {
        return root;
    }
    TreeNode* temp1 = Find_Lowest_Commom_Ancestor(root->left , a, b);
    TreeNode* temp2 = Find_Lowest_Commom_Ancestor(root->right , a, b);
    if(temp1 != NULL && temp2 == NULL)
    {
        return temp1;
    }
    else if(temp1 == NULL && temp2 != NULL)
    {
        return temp2;
    }
    else if(temp1 != NULL && temp2 != NULL)
    {
        return root;
    }
    return NULL;
}

/// Number of Turns in Binary Tree

/// Space Complexity - O(h) where h = height of Binary Tree
/// Time Complexity - O(n) 
int count_turns = 0;
void Find_Turns(TreeNode* root, int a, int b, bool left_check, bool right_check, int turns)
{
    if(root == NULL)
    {
        return;
    }
    if(root->val == a || root->val == b)
    {
        count_turns += turns;
        return;
    }
    Find_Turns(root->left, a, b, true, false, left_check == true ? turns : turns + 1);
    Find_Turns(root->right, a, b, false, true, right_check == true ? turns : turns + 1);
}

int NumberOFTurns(TreeNode* root, int a, int b)
{
    TreeNode* head = Find_Lowest_Commom_Ancestor(root, a, b);
    Find_Turns(head, a, b, true, true, 0);
    if(head->val == a || head->val == b)
    {
        return count_turns;
    }
    return count_turns + 1;
}

/// Step-By-Step Directions From a Binary Tree Node to Another

/// Space Complexity - O(h) where h = height of Binary Tree
/// Time Complexity - O(n) 
bool Find_Lowest_Common_Ancestor(TreeNode* root, int val, string& str)
{
    if(root == NULL)
    {
        return false;
    }
    if(root->val == val)
    {
        return true;
    }
    if(root->left != NULL)
    {
        str.push_back('L');
        if(Find_Lowest_Common_Ancestor(root->left, val, str) == true)
        {
            return true;
        }
        str.pop_back();
    }
    if(root->right != NULL)
    {
        str.push_back('R');
        if(Find_Lowest_Common_Ancestor(root->right, val, str) == true)
        {
            return true;
        }
        str.pop_back();
    }
    return false;
}

string getDirections(TreeNode* root, int startValue, int destValue)
{
    string temp1 = "";
    string temp2 = "";
    Find_Lowest_Common_Ancestor(root, startValue, temp1);
    Find_Lowest_Common_Ancestor(root, destValue, temp2);

    int i = 0;
    int j = 0;
    while(i < temp1.size() && j < temp2.size())
    {
        if(temp1[i] != temp2[j])
        {
            break;
        }
        i++;
        j++;
    }
    string res = "";
    while(i < temp1.size())
    {
        res += 'U';
        i++;
    }
    while(j < temp2.size())
    {
        res += temp2[j];
        j++;
    }
    return res;
}

/// Make Binary Tree From Linked List

/// Space Complexity - O(n) 
/// Time Complexity - O(n) 
void convert(TreeNode* head, TreeNode* &root)
{
    if(head == NULL)
    {
        return;
    }
    queue<TreeNode*> q;
    root =  new TreeNode(head->val);
    q.push(root);
    while(q.size() != 0 && head != NULL)
    {
        TreeNode* temp = q.front();
        q.pop();
        head = head->left;
        if(head != NULL)
        {
            temp->left = new TreeNode(head->val);
            q.push(temp->left);
        }
        if(head == NULL)
        {
            return;
        }
        head = head->left;
        if(head != NULL)
        {
            temp->right = new TreeNode(head->val);
            q.push(temp->right);
        }
    }
}

/// Diagonal Traversal Of Binary Tree

/// Space Complexity - O(n) 
/// Time Complexity - O(n) 
vector<int> Diagonal_Traversal(TreeNode* root)
{
    vector<int> ans;
    if(root == NULL)
    {
        return ans;
    }
    queue<TreeNode*> q;
    q.push(root);
    while(q.size() != 0)
    {
        TreeNode* temp = q.front();
        q.pop();
        while(temp != NULL)
        {
            ans.push_back(temp->val);
            if(temp->left != NULL)
            {
                q.push(temp->left);
            }
            temp = temp->right;
        }
    }
    return ans;
}


/// Boundary Traversal of binary tree

/// Space Complexity - O(n) 
/// Time Complexity - O(n) 
void Left_Boundary_Nodes(TreeNode* root, vector<int>& ans)
{
    if(root == NULL)
    {
        return;
    }
    if(root->left != NULL)
    {
        ans.push_back(root->val);
        Left_Boundary_Nodes(root->left, ans);
    }
    else if(root->right != NULL)
    {
        ans.push_back(root->val);
        Left_Boundary_Nodes(root->right, ans);
    }
}

void Leaf_Nodes(TreeNode* root, vector<int>& ans)
{
    if(root == NULL)
    {
        return;
    }
    if(root->left == NULL && root->right == NULL)
    {
        ans.push_back(root->val);
        return;
    }
    Leaf_Nodes(root->left, ans);
    Leaf_Nodes(root->right, ans);
}

void Right_Boundary_Nodes(TreeNode* root, vector<int>& ans)
{
    if(root == NULL)
    {
        return;
    }
    if(root->right != NULL)
    {
        Right_Boundary_Nodes(root->right, ans);
        ans.push_back(root->val);
    }
    else if(root->left != NULL)
    {
        Right_Boundary_Nodes(root->left, ans);
        ans.push_back(root->val);
    }
}

vector<int> Boundary_Traversal(TreeNode* root)
{
    vector<int> ans;
    if(root == NULL)
    {
        return ans;
    }
    ans.push_back(root->val);
    Left_Boundary_Nodes(root->left, ans);
    Leaf_Nodes(root, ans);
    Right_Boundary_Nodes(root->right, ans);
    return ans;
}

/// Distribute Coins In Binary Tree

/// Space Complexity - O(1) 
/// Time Complexity - O(n) 
void Distribute_Coins_In_Binary_Tree(TreeNode* root, int& moves)
{
    if(root == NULL)
    {
        return;
    }
    if(root->left != NULL)
    {
        Distribute_Coins_In_Binary_Tree(root->left, moves);
        if(root->left->val > 1)
        {
            int extracoins = root->left->val - 1;
            moves = moves + extracoins;
            root->val = root->val + extracoins;
            root->left->val = 1;
        }
        else if(root->left->val < 1)
        {
            int needcoins = abs(root->left->val) + 1;
            moves = moves + needcoins;
            root->val = root->val - needcoins;
            root->left->val = 1;
        }
    }
    if(root->right != NULL)
    {
        Distribute_Coins_In_Binary_Tree(root->right, moves);
        if(root->right->val > 1)
        {
            int extracoins = root->right->val - 1;
            moves = moves + extracoins;
            root->val = root->val + extracoins;
            root->right->val = 1;
        }
        else if(root->right->val < 1)
        {
            int needcoins = abs(root->right->val) + 1;
            moves = moves + needcoins;
            root->val = root->val - needcoins;
            root->right->val = 1;
        }
    }
}

/// Maximum Width of Binary Tree

/// Space Complexity - O(n) 
/// Time Complexity - O(n) 
int widthOfBinaryTree(TreeNode* root)
{
    if(root == NULL)
    {
        return 0;
    }

    int ans = 0;
    deque<pair<TreeNode*, int>> q;
    q.push_back(make_pair(root, 0));

    while(q.size() != 0)
    {
        int n = q.size();
        int start = q.front().second;
        int end = q.back().second;
        ans = max(ans, end - start + 1);

        for(int i=0; i<n; i++)
        {
            int idx = q.front().second;
            TreeNode* root = q.front().first;
            q.pop_front();
            if(root->left != NULL)
            {
                q.push_back(make_pair(root->left, 1ll * idx * 2 + 1));
            }
            if(root->right != NULL)
            {
                q.push_back(make_pair(root->right, 1ll * idx * 2 + 2));
            }
        }
    }
    return ans;
}

/// Path Sum III (value of nodes can be negative also)

/// Space Complexity - O(1) 
/// Time Complexity - O(n) 
int count_path = 0;

void Find_Path_Sum(TreeNode* root, int targetSum, long long sum)
{
    if(root == NULL)
    {
        return;
    }
    if(targetSum == sum)
    {
        count_path++;
    }

    if(root->left != NULL)
    {
        Find_Path_Sum(root->left, targetSum , sum + root->left->val);
    }
    if(root->right != NULL)
    {
        Find_Path_Sum(root->right, targetSum , sum + root->right->val);
    }
}

int pathSum(TreeNode* root, int targetSum)
{
    if(root == NULL)
    {
        return 0;
    }
    Find_Path_Sum(root, targetSum, root->val);

    pathSum(root->left , targetSum);
    pathSum(root->right , targetSum);

    return count_path;
}

/// Pseudo-Palindromic Paths in a Binary Tree

/// Space Complexity - O(n) 
/// Time Complexity - O(n) 
int pseudoPalindromicPaths (TreeNode* root)
{
    queue<pair<TreeNode*, int>> q;
    int mask = (1 << root->val);
    int count = 0;
    q.push(make_pair(root, mask));

    while(q.size() != 0)
    {
        TreeNode* root = q.front().first;
        int mask = q.front().second;
        q.pop();

        if(root->left != NULL)
        {
            q.push(make_pair(root->left, (mask ^ (1 << root->left->val))));
        }
        if(root->right != NULL)
        {
            q.push(make_pair(root->right, (mask ^ (1 << root->right->val))));
        }
        if(root->left == NULL && root->right == NULL)
        {
            if(mask == 0)
            {
                count++;
            }
            for(int i=1; i<=9; i++)
            {
                if((mask ^ (1 << i)) == 0)
                {
                    count++;
                    break;
                }
            }
        }
    }
    return count;
}

/// Is Duplicate Sub-Tree Of Size >= 2 Present Or Not

/// Space Complexity - O(1) 
/// Time Complexity - O(n) 
unordered_map<string, int> dp;
string Get_All_Sub_Trees(TreeNode* root)
{
    if(root == NULL)
    {
        return "$";
    }
    if(root->left == NULL && root->right == NULL)
    {
        string ans = to_string(root->val);
        return ans;
    }
    string Lans = Get_All_Sub_Trees(root->left);
    string Rans = Get_All_Sub_Trees(root->right);
    string ans = Lans + to_string(root->val) + Rans;
    dp[ans]++;
    return ans;
}

bool dupSub(TreeNode* root)
{
    Get_All_Sub_Trees(root);
    auto it = dp.begin();
    while(it != dp.end())
    {
        if(it->second >= 2)
        {
            return true;
        }
        it++;
    }
    return false;
}

/// Nodes at given K distance in binary tree

/// Space Complexity - O(h) where h = height of Binary Tree
/// Time Complexity - O(n) 
unordered_map<TreeNode*, TreeNode*> parent;

// Step 1: Build parent map
void buildParent(TreeNode* root) 
{
    if (!root) return;
    
    if (root->left) 
    {
        parent[root->left] = root;
        buildParent(root->left);
    }
    if (root->right) {
        parent[root->right] = root;
        buildParent(root->right);
    }
}
    
vector<int> distanceK(TreeNode* root, TreeNode* target, int k) 
{
    buildParent(root);
        
    queue<TreeNode*> q;
    unordered_set<TreeNode*> visited;
        
    q.push(target);
    visited.insert(target);
        
    int dist = 0;
        
    // Step 2: BFS
    while (!q.empty()) 
    {
        int size = q.size();
            
        if (dist == k) break;
            
        while (size--) 
        {
            TreeNode* node = q.front();
            q.pop();
                
            // left
            if (node->left && !visited.count(node->left)) 
            {
                visited.insert(node->left);
                q.push(node->left);
            }
                
            // right
            if (node->right && !visited.count(node->right)) 
            {
                visited.insert(node->right);
                q.push(node->right);
            }
                
            // parent
            if (parent.count(node) && !visited.count(parent[node])) 
            {
                visited.insert(parent[node]);
                q.push(parent[node]);
            }
        }
        dist++;
    }
        
    // Step 3: collect results
    vector<int> result;
    while (!q.empty()) 
    {
        result.push_back(q.front()->val);
        q.pop();
    }
    
    return result;
}

/// Amount of Time for Binary Tree to Be Infected

/// Space Complexity - O(h) where h = height of Binary Tree
/// Time Complexity - O(n) 
int amountOfTime(TreeNode* root, int start) 
{
    buildParent(root);

    // Find start node
    TreeNode* startNode = nullptr;
    queue<TreeNode*> q;
    q.push(root);

        while (!q.empty()) {
            TreeNode* node = q.front();
            q.pop();

            if (node->val == start) {
                startNode = node;
                break;
            }
            if (node->left) q.push(node->left);
            if (node->right) q.push(node->right);
        }

    // BFS to spread infection
    unordered_set<TreeNode*> visited;
    q.push(startNode);
    visited.insert(startNode);

    int minutes = -1;

    while (!q.empty()) 
    {
        int size = q.size();
        minutes++;

        while (size--) 
        {
            TreeNode* node = q.front();
            q.pop();

            if (node->left && !visited.count(node->left)) 
            {
                visited.insert(node->left);
                q.push(node->left);
            }

            if (node->right && !visited.count(node->right)) 
            {
                visited.insert(node->right);
                q.push(node->right);
            }

            if (parent.count(node) && !visited.count(parent[node])) 
            {
                visited.insert(parent[node]);
                q.push(parent[node]);
            }
        }
    }

    return minutes;
}

/// Largest Independent Set Problem

/// Space Complexity - O(n) 
/// Time Complexity - O(n) 
unordered_map<TreeNode*,int> mp;
int Largest_Independent_Set(TreeNode* root)
{
    if(root == NULL)
    {
        return 0;
    }
    if(mp.find(root) != mp.end())
    {
        return mp[root];
    }

    int exc = Largest_Independent_Set(root->left) + Largest_Independent_Set(root->right);

    int inc = 1;
    if(root->left != NULL)
    {
        inc += Largest_Independent_Set(root->left->left) + Largest_Independent_Set(root->left->right);
    }
    if(root->right != NULL)
    {
        inc += Largest_Independent_Set(root->right->left) + Largest_Independent_Set(root->right->right);
    }

    return mp[root] = max(inc, exc);
}

/// Get Maximum Difference Between Ancestor And Its Child Node

/// Space Complexity - O(1) 
/// Time Complexity - O(n) 
pair<int,int> Get_Maximum_Difference(TreeNode* root, int& ans)
{
    if(root == NULL)
    {
        return {INT_MAX, INT_MIN};
    }
    if(root->left == NULL && root->right == NULL)
    {
        return {root->val, root->val};
    }
    pair<int,int> Lobj = Get_Maximum_Difference(root->left, ans);
    pair<int,int> Robj = Get_Maximum_Difference(root->right, ans);

    int min_num = min(Lobj.first, Robj.first);
    int max_num = max(Lobj.second, Robj.second);

    ans = max(ans, max(root->val - min_num, max_num - root->val));

    min_num = min(min_num, root->val);
    max_num = max(max_num, root->val);

    return {min_num, max_num};
}

/// Construct Binary Tree from Pre Order & In Order Traversal

/// Space Complexity - O(h) where h = height of Binary Tree
/// Time Complexity - O(n)
unordered_map<int, int> inorderIndex;
int preIdx = 0;

TreeNode* build(vector<int>& preorder, vector<int>& inorder, int left, int right) 
{
    if (left > right) return nullptr;

    int rootVal = preorder[preIdx++];
    TreeNode* root = new TreeNode(rootVal);

    int mid = inorderIndex[rootVal];

    root->left = build(preorder, inorder, left, mid - 1);
    root->right = build(preorder, inorder, mid + 1, right);

    return root;
}

TreeNode* buildTree(vector<int>& preorder, vector<int>& inorder) 
{
    for (int i = 0; i < inorder.size(); i++) 
    {
        inorderIndex[inorder[i]] = i;
    }
    return build(preorder, inorder, 0, inorder.size() - 1);
}

/// Construct Binary Tree from Preorder and Postorder Traversal

/// Space Complexity - O(h) where h = height of Binary Tree
/// Time Complexity - O(n) 
unordered_map<int, int> postIndex;

TreeNode* build(vector<int>& preorder, vector<int>& postorder, int& preIdx, int postL, int postR) 
{
    if (preIdx >= preorder.size() || postL > postR) return nullptr;

    TreeNode* root = new TreeNode(preorder[preIdx++]);

    // Leaf node
    if (postL == postR)
    {
        return root;
    }

    int leftRootVal = preorder[preIdx];
    int idx = postIndex[leftRootVal];
    int leftSize = idx - postL + 1;

    root->left = build(preorder, postorder, preIdx, postL, idx);
    root->right = build(preorder, postorder, preIdx, idx + 1, postR - 1);

    return root;
}

TreeNode* constructFromPrePost(vector<int>& preorder, vector<int>& postorder) 
{
    for (int i = 0; i < postorder.size(); i++)
    {
        postIndex[postorder[i]] = i;
    }

    int preIdx = 0;
    return build(preorder, postorder, preIdx, 0, postorder.size() - 1);
}

/// Pre-order Traversal With Using Stack

/// Space Complexity - O(h) where h = height of Binary Tree
/// Time Complexity - O(n) 
vector<int> preOrder(TreeNode* root)
{
    vector<int> output;
    stack<TreeNode*> st;
    st.push(root);
    while(st.size() != 0)
    {
        root = st.top();
        st.pop();
        output.push_back(root->val);
        if(root->right != NULL)
        {
            st.push(root->right);
        }
        if(root->left != NULL)
        {
            st.push(root->left);
        }
    }
    return output;
}

/// Morris Pre-Order Traversal In Binary Tree 

/// Space Complexity - O(1) 
/// Time Complexity - O(2n) 
vector<int> preorderTraversal(TreeNode* root) 
{
    vector<int> result;
    TreeNode* curr = root;

    while (curr != nullptr) 
    {

        if (curr->left == nullptr) 
        {
            result.push_back(curr->val); // visit
            curr = curr->right;
        } 
        else 
        {
            // find predecessor
            TreeNode* pred = curr->left;
            while (pred->right != nullptr && pred->right != curr) 
            {
                pred = pred->right;
            }

            if (pred->right == nullptr) 
            {
                result.push_back(curr->val); // visit FIRST time
                pred->right = curr;          // create thread
                curr = curr->left;
            } 
            else 
            {
                pred->right = nullptr;       // remove thread
                curr = curr->right;
            }
        }
    }
    return result;
}

/// Post-order Traversal With Using Stack

/// Space Complexity - O(h) where h = height of Binary Tree
/// Time Complexity - O(n) 
vector<int> postOrder(TreeNode* root)
{
    vector<int> output;
    stack<TreeNode*> st;
    st.push(root);
    while(st.size() != 0)
    {
        root = st.top();
        st.pop();
        output.push_back(root->val);
        if(root->left != NULL)
        {
            st.push(root->left);
        }
        if(root->right != NULL)
        {
            st.push(root->right);
        }
    }
    reverse(output.begin(), output.end());
    return output;
}

/// In-order Traversal With Using Stack

/// Space Complexity - O(h) where h = height of Binary Tree
/// Time Complexity - O(n) 
vector<int> inorderTraversal(TreeNode* root) 
{
    vector<int> result;
    stack<TreeNode*> st;
    TreeNode* curr = root;

    while (curr != nullptr || !st.empty()) 
    {
        // 1. Go as left as possible
        while (curr != nullptr) 
        {
            st.push(curr);
            curr = curr->left;
        }

        // 2. Process the node
        curr = st.top();
        st.pop();
        result.push_back(curr->val);

        // 3. Move to right subtree
        curr = curr->right;
    }

    return result;
}

/// Morris In-Order Traversal In Binary Tree

/// Space Complexity - O(1) 
/// Time Complexity - O(2n) 
vector<int> inorderTraversal(TreeNode* root) 
{
    vector<int> result;
    TreeNode* curr = root;

    while (curr != nullptr) 
    {

        if (curr->left == nullptr) 
        {
            result.push_back(curr->val); // visit
            curr = curr->right;
        } 
        else 
        {
            // find predecessor
            TreeNode* pred = curr->left;
            while (pred->right != nullptr && pred->right != curr) 
            {
                pred = pred->right;
            }

            if (pred->right == nullptr) 
            {
                pred->right = curr;      // create thread
                curr = curr->left;
            } 
            else 
            {
                pred->right = nullptr;   // remove thread
                result.push_back(curr->val); // visit
                curr = curr->right;
            }
        }
    }
    return result;
}

/// Flatten Binary Tree 

/// Space Complexity - O(1) 
/// Time Complexity - O(n) 
TreeNode* prevNode = nullptr;
void flatten(TreeNode* root) 
{
    if (root == nullptr) return;

    // Reverse preorder: Right -> Left -> Root
    flatten(root->right);
    flatten(root->left);

    root->right = prevNode;
    root->left = nullptr;

    prevNode = root;
}

/// Flatten Binary Tree (Morris Traveral)

/// Space Complexity - O(1) 
/// Time Complexity - O(n) 
void flatten(TreeNode* root) 
{
    TreeNode* curr = root;

    while (curr != nullptr) 
    {
        if (curr->left != nullptr) 
        {

            // Find the rightmost node of left subtree
            TreeNode* pred = curr->left;
            while (pred->right != nullptr) 
            {
                pred = pred->right;
            }

            // Rewire connections
            pred->right = curr->right;
            curr->right = curr->left;
            curr->left = nullptr;
        }

        // Move to next node
        curr = curr->right;
    }
}

/// Serialize and De - serialize a Binary Tree

/// Space Complexity - O(1) 
/// Time Complexity - O(n) 
void Get_Preorder(TreeNode* root, vector<int>& v)
{
    if(root == NULL)
    {
        v.push_back(int(NULL));
        return;
    }
    v.push_back(root->val);
    Get_Preorder(root->left, v);
    Get_Preorder(root->right, v);
}

vector<int> serialize(TreeNode* root)
{
    vector<int> arr;
    Get_Preorder(root, arr);
    return arr;
}

int idx = 0;
TreeNode* deSerialize(vector<int>& arr)
{
    if(arr.size() <= idx || arr[idx] == int(NULL))
    {
        idx++;
        return NULL;
    }
    TreeNode* root = new TreeNode(arr[idx++]);
    root->left = deSerialize(arr);
    root->right = deSerialize(arr);
    return root;
}

/// Clone Binary Tree With Random Pointers

/// Space Complexity - O(1) 
/// Time Complexity - O(n) 
unordered_map<Node*, Node*> mp;

// Step 1: Clone left & right pointers
Node* cloneStructure(Node* root)
{
    if (!root) return nullptr;

    Node* clone = new Node(root->data);
    mp[root] = clone;

    clone->left = cloneStructure(root->left);
    clone->right = cloneStructure(root->right);

    return clone;
}

// Step 2: Clone random pointers
void cloneRandom(Node* root) 
{
    if (!root) return;

    mp[root]->random = mp[root->random];

    cloneRandom(root->left);
    cloneRandom(root->right);
}

Node* cloneTree(Node* root) 
{
    if (!root) return nullptr;

    Node* clonedRoot = cloneStructure(root);
    cloneRandom(root);

    return clonedRoot;
}

/// Complete Binary Tree Inserter

/// Space Complexity - O(n) 
/// Time Complexity - O(n) 
class CBTInserter
{
    public:
    TreeNode* node;
    queue<TreeNode*> q;

    CBTInserter(TreeNode* root)
    {
        this->node = root;
        q.push(root);
        while(true)
        {
            TreeNode* root = q.front();
            if(root->left != NULL && root->right != NULL)
            {
                q.push(root->left);
                q.push(root->right);
                q.pop();
            }
            else if(root->left != NULL && root->right == NULL)
            {
                q.push(root->left);
                break;
            }
            else if(root->left == NULL && root->right == NULL)
            {
                break;
            }
        }
    }

    int insert(int val)
    {
        TreeNode* root = q.front();
        if(root->left == NULL && root->right == NULL)
        {
            root->left = new TreeNode(val);
            q.push(root->left);
        }
        else if(root->left != NULL && root->right == NULL)
        {
            root->right = new TreeNode(val);
            q.push(root->right);
            q.pop();
        }
        return root->val;
    }

    TreeNode* get_root()
    {
        return node;
    }
};

/// Number of Good Leaf Nodes Pairs

/// Space Complexity - O(1) 
/// Time Complexity - O(n) 
int count_pairs = 0;
vector<int> Get_Good_Leaf_Node_Pair(TreeNode* root, int limit)
{
    vector<int> temp;
	if (root == NULL)
    {
        return temp;
    }

	vector<int> Lnode = Get_Good_Leaf_Node_Pair(root->left, limit);
	vector<int> Rnode = Get_Good_Leaf_Node_Pair(root->right, limit);
    if(Lnode.size() == 0 && Rnode.size() == 0)
    {
        temp.push_back(1);
        return temp;
    }
	for(int& x: Lnode)
    {
		for(int& y : Rnode)
        {
			if(x + y <= limit)
            {
                count_pairs++;
            }
		}
	}
    for(int& x : Lnode)
    {
        temp.push_back(x + 1);
    }
    for(int& y : Rnode)
    {
        temp.push_back(y + 1);
    }
	return temp;
}

/// Delete Nodes And Return Forest

/// Space Complexity - O(n) 
/// Time Complexity - O(n) 
unordered_set<int> del;
vector<TreeNode*> forest;

TreeNode* dfs(TreeNode* root) 
{
    if (!root) return nullptr;

    root->left = dfs(root->left);
    root->right = dfs(root->right);

    if (del.count(root->val)) 
    {
        if (root->left) forest.push_back(root->left);
        if (root->right) forest.push_back(root->right);
        return nullptr;   // delete this node
    }

    return root;
}

vector<TreeNode*> delNodes(TreeNode* root, vector<int>& to_delete) 
{
    for (int x : to_delete) del.insert(x);

    root = dfs(root);

    if (root) forest.push_back(root);
    return forest;
}

/// Maximum Product of Splitted Binary Tree

/// Space Complexity - O(n) 
/// Time Complexity - O(n) 
unordered_map<TreeNode*, long long int> mp;

int Find_Sum_Of_Nodes(TreeNode* root)
{
    if(root == NULL)
    {
        return 0;
    }

    int Lsum = Find_Sum_Of_Nodes(root->left);
    int Rsum = Find_Sum_Of_Nodes(root->right);

    mp[root] = root->val + Lsum + Rsum;
    return mp[root];
}

int maxProduct(TreeNode* root)
{
    int total_sum = Find_Sum_Of_Nodes(root);
    int max_product = INT_MIN;

    for(auto it : mp)
    {
        int sum1 = it.second;
        int sum2 = total_sum - sum1;
        max_product = max(max_product, sum1  * sum2);
    }
    return max_product;
}

/// Count Nodes With the Highest Score

/// Space Complexity - O(n) 
/// Time Complexity - O(n) 
long long maxScore = 0;
int count = 0;
int n;
vector<vector<int>> children;

int dfs(int node) 
{
    long long score = 1;
    int size = 0; // size of all child subtrees

    for (int child : children[node]) 
    {
        int childSize = dfs(child);
        score *= childSize;
        size += childSize;
    }

    int remaining = n - size - 1;
    if (remaining > 0) 
    {
        score *= remaining;
    }

    if (score > maxScore) 
    {
        maxScore = score;
        count = 1;
    } 
    else if (score == maxScore) 
    {
        count++;
    }

    return size + 1; // subtree size including this node
}

int countHighestScoreNodes(vector<int>& parents) 
{
    n = parents.size();
    children.resize(n);

    for (int i = 1; i < n; i++) 
    {
        children[parents[i]].push_back(i);
    }

    dfs(0);
    return count;
}

/// Binary Tree Cameras

/// Space Complexity - O(1) 
/// Time Complexity - O(n) 
int cameras = 0;

// 0 = needs camera
// 1 = has camera
// 2 = covered
int dfs(TreeNode* root) 
{
    if (!root) return 2;  // null is covered

    int left = dfs(root->left);
    int right = dfs(root->right);

    // If any child needs camera, place camera here
    if (left == 0 || right == 0) 
    {
        cameras++;
        return 1;
    }

    // If any child has camera, this node is covered
    if (left == 1 || right == 1) 
    {
        return 2;
    }

    // Otherwise, this node needs a camera
    return 0;
}

int minCameraCover(TreeNode* root) 
{
    if (dfs(root) == 0) 
    {
        cameras++;  // root still needs camera
    }
    return cameras;
}

/// Binary Tree Coloring Game

/// Space Complexity - O(1) 
/// Time Complexity - O(n) 
int leftSize = 0, rightSize = 0;

int dfs(TreeNode* root, int x) 
{
    if (!root) return 0;

    int l = dfs(root->left, x);
    int r = dfs(root->right, x);

    if (root->val == x) 
    {
        leftSize = l;
        rightSize = r;
    }

    return l + r + 1;
}

bool btreeGameWinningMove(TreeNode* root, int n, int x)
{
    dfs(root, x);

    int parentSide = n - (leftSize + rightSize + 1);

    int maxRegion = max({leftSize, rightSize, parentSide});

    return maxRegion > n / 2;
}

/// Height of Binary Tree After Subtree Removal Queries

/// Space Complexity - O(n) 
/// Time Complexity - O(n + q) 
vector<int> depth, height, ans;

int findDepthAndHeight(TreeNode* root, int d) 
{
    if (!root) return -1; // null child height
    depth[root->val] = d;

    int leftHeight = findDepthAndHeight(root->left, d + 1);
    int rightHeight = findDepthAndHeight(root->right, d + 1);

    return height[root->val] = max(leftHeight, rightHeight) + 1;
}

void getHeightOfTreeAfterRemoval(TreeNode* root) 
{
    if (!root) return;

    int u = root->val;
    int leftHeight = root->left ? height[root->left->val] : -1;
    int rightHeight = root->right ? height[root->right->val] : -1;

    if (root->left) 
    {
        int bestThroughU;
        if (root->right) bestThroughU = depth[u] + 1 + rightHeight;
        else bestThroughU = depth[u];

        ans[root->left->val] = max(ans[u], bestThroughU);
        getHeightOfTreeAfterRemoval(root->left);
    }

    if (root->right) 
    {
        int bestThroughU;
        if (root->left) bestThroughU = depth[u] + 1 + leftHeight;
        else bestThroughU = depth[u];

        ans[root->right->val] = max(ans[u], bestThroughU);
        getHeightOfTreeAfterRemoval(root->right);
    }
}

vector<int> treeQueries(TreeNode* root, vector<int>& queries) 
{
    int maxVal = 100000; // constraints
    depth.assign(maxVal + 1, 0);
    height.assign(maxVal + 1, 0);
    ans.assign(maxVal + 1, -1);

    findDepthAndHeight(root, 0);

    ans[root->val] = -1; // removing root leaves empty tree

    getHeightOfTreeAfterRemoval(root);

    vector<int> res;
    for (int x : queries) 
    {
        res.push_back(max(0, ans[x])); // empty tree => 0
    }
    return res;
}

/// Kth Ancestor of a Tree Node 

/// Space Complexity - O(1) 
/// Time Complexity - O(n) 
class TreeAncestor 
{
    public:
    int LOG;
    vector<vector<int>> up;  // up[node][j] = 2^j-th ancestor of node

    TreeAncestor(int n, vector<int>& parent) 
    {
        // Calculate LOG: maximum power of 2 we need
        LOG = 0;
        while ((1 << LOG) < n) 
        {
            LOG++;
        }
        
        // Initialize: up[i][j] = -1 means no ancestor
        // up[node][j] = 2^j-th ancestor of node
        up.assign(n, vector<int>(LOG, -1));
        
        // Base case: 2^0 = 1st ancestor (direct parent)
        for (int i = 0; i < n; i++) 
        {
            up[i][0] = parent[i];
        }
        
        // Fill the table: up[i][j] = 2^j-th ancestor of node i
        // up[i][j] = 2^(j-1)-th ancestor of (2^(j-1)-th ancestor of i)
        for (int v = 0; v < n; v++) 
        {
            for (int j = 1; j < LOG; j++) 
            {
                if (up[v][j - 1] != -1) 
                {
                    up[v][j] = up[up[v][j - 1]][j - 1];
                }
            }
        }
    }
    
    int getKthAncestor(int node, int k) 
    {
        // Jump by powers of 2
        for (int j = 0; j < LOG && node != -1; j++) 
        {
            if (k & (1 << j)) // If j-th bit of k is set
            {  
                node = up[node][j];
            }
        }
        
        return node;
    }
};
