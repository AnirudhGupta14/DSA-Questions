#include<bits/stdc++.h>
using namespace std;

class TreeNode {
public:
    int val;
    TreeNode* left;
    TreeNode* right;

    TreeNode(int val) {
        this->val = val;
        this->left = NULL;
        this->right = NULL;
    }
};
struct Node {
    int data;
    Node* left;
    Node* right;
    Node* random;
    Node(int val) : data(val), left(NULL), right(NULL), random(NULL) {}
};

/// Lowest Common Ancestor Of A Binary Tree

/// Time Complexity - O(n) (every node is visited once)
/// Space Complexity - O(h) recursion stack where h = height of Binary Tree, O(n) = (Worst Case - Skewed Tree), O(logn) = (Best Case - Balanced Tree)
TreeNode* Find_Lowest_Common_Ancestor(TreeNode* root, int a, int b) {
    if (root == NULL) {
        return NULL;
    }
    if (root->val == a || root->val == b) {
        return root;
    }
    TreeNode* temp1 = Find_Lowest_Common_Ancestor(root->left , a, b);
    TreeNode* temp2 = Find_Lowest_Common_Ancestor(root->right , a, b);
    if (temp1 != NULL && temp2 == NULL) {
        return temp1;
    } else if (temp1 == NULL && temp2 != NULL) {
        return temp2;
    } else if (temp1 != NULL && temp2 != NULL) {
        return root;
    }
    return NULL;
}

/// Number Of Turns In Binary Tree

/// Time Complexity - O(n) (one LCA search + one path search per node)
/// Space Complexity - O(h) recursion stack where h = height of Binary Tree, O(n) = (Worst Case - Skewed Tree), O(logn) = (Best Case - Balanced Tree)
Node* findLCA(Node* root, int n1, int n2) {
    if (!root || root->data == n1 || root->data == n2) return root;

    Node* left = findLCA(root->left, n1, n2);
    Node* right = findLCA(root->right, n1, n2);

    if (left && right) return root;
    return left ? left : right;
}

// Step 2: Backtracking function to build the "LLR" direction string
bool getPath(Node* root, int target, string& path) {
    if (!root) return false;
    if (root->data == target) return true;

    // Try Left
    path.push_back('L');
    if (getPath(root->left, target, path)) return true;
    path.pop_back();

    // Try Right
    path.push_back('R');
    if (getPath(root->right, target, path)) return true;
    path.pop_back();

    return false;
}

// Step 3: Count character changes in the path string
int countTurns(const string& path) {
    if (path.length() < 2) return 0;
    int turns = 0;
    for (int i = 1; i < path.length(); i++) {
        if (path[i] != path[i - 1]) {
            turns++;
        }
    }
    return turns;
}

int NumberOFTurns(Node* root, int first, int second) {
    Node* lca = findLCA(root, first, second);
    if (!lca) return -1;  // Safety check

    string path1 = "";
    string path2 = "";

    getPath(lca, first, path1);
    getPath(lca, second, path2);

    int totalTurns = countTurns(path1) + countTurns(path2);

    // Step 4: The LCA Pivot Rule
    // If the LCA is not one of the target nodes, we crossed subtrees
    if (lca->data != first && lca->data != second) {
        totalTurns += 1;
    }

    return totalTurns;
}

/// Step-By-Step Directions From A Binary Tree Node To Another

/// Time Complexity - O(n) (two root-to-node path searches + one comparison pass)
/// Space Complexity - O(h) recursion stack where h = height of Binary Tree, O(n) = (Worst Case - Skewed Tree), O(logn) = (Best Case - Balanced Tree)
bool Find_Path_To_Node(TreeNode* root, int val, string& str) {
    if (root == NULL) {
        return false;
    }
    if (root->val == val) {
        return true;
    }
    if (root->left != NULL) {
        str.push_back('L');
        if (Find_Path_To_Node(root->left, val, str) == true) {
            return true;
        }
        str.pop_back();
    }
    if (root->right != NULL) {
        str.push_back('R');
        if (Find_Path_To_Node(root->right, val, str) == true) {
            return true;
        }
        str.pop_back();
    }
    return false;
}

string getDirections(TreeNode* root, int startValue, int destValue) {
    string temp1 = "";
    string temp2 = "";
    Find_Path_To_Node(root, startValue, temp1);
    Find_Path_To_Node(root, destValue, temp2);

    int i = 0;
    int j = 0;
    while (i < temp1.size() && j < temp2.size()) {
        if (temp1[i] != temp2[j]) {
            break;
        }
        i++;
        j++;
    }
    string res = "";
    while (i < temp1.size()) {
        res += 'U';
        i++;
    }
    while (j < temp2.size()) {
        res += temp2[j];
        j++;
    }
    return res;
}

/// Make Binary Tree From Linked List

/// Time Complexity - O(n) (every list node is visited once)
/// Space Complexity - O(n) for the queue
void convert(TreeNode* head, TreeNode* &root) {
    if (head == NULL) {
        return;
    }
    queue<TreeNode*> q;
    root =  new TreeNode(head->val);
    q.push(root);
    while (q.size() != 0 && head != NULL) {
        TreeNode* temp = q.front();
        q.pop();
        head = head->left;
        if (head != NULL) {
            temp->left = new TreeNode(head->val);
            q.push(temp->left);
        }
        if (head == NULL) {
            return;
        }
        head = head->left;
        if (head != NULL) {
            temp->right = new TreeNode(head->val);
            q.push(temp->right);
        }
    }
}

/// Diagonal Traversal Of Binary Tree

/// Time Complexity - O(n) (every node is visited once)
/// Space Complexity - O(n) for the queue (it holds the start of every pending diagonal)
vector<int> Diagonal_Traversal(TreeNode* root) {
    vector<int> ans;
    if (root == NULL) {
        return ans;
    }
    queue<TreeNode*> q;
    q.push(root);
    while (q.size() != 0) {
        TreeNode* temp = q.front();
        q.pop();
        while (temp != NULL) {
            ans.push_back(temp->val);
            if (temp->left != NULL) {
                q.push(temp->left);
            }
            temp = temp->right;
        }
    }
    return ans;
}

/// Boundary Traversal Of Binary Tree

/// Time Complexity - O(n) (left boundary + leaves + right boundary, every node is visited at most once)
/// Space Complexity - O(h) recursion stack where h = height of Binary Tree, O(n) = (Worst Case - Skewed Tree), O(logn) = (Best Case - Balanced Tree) (plus O(n) for the output)
void Left_Boundary_Nodes(TreeNode* root, vector<int>& ans) {
    if (root == NULL) {
        return;
    }
    if (root->left != NULL) {
        ans.push_back(root->val);
        Left_Boundary_Nodes(root->left, ans);
    } else if (root->right != NULL) {
        ans.push_back(root->val);
        Left_Boundary_Nodes(root->right, ans);
    }
}

void Leaf_Nodes(TreeNode* root, vector<int>& ans) {
    if (root == NULL) {
        return;
    }
    if (root->left == NULL && root->right == NULL) {
        ans.push_back(root->val);
        return;
    }
    Leaf_Nodes(root->left, ans);
    Leaf_Nodes(root->right, ans);
}

void Right_Boundary_Nodes(TreeNode* root, vector<int>& ans) {
    if (root == NULL) {
        return;
    }
    if (root->right != NULL) {
        Right_Boundary_Nodes(root->right, ans);
        ans.push_back(root->val);
    } else if (root->left != NULL) {
        Right_Boundary_Nodes(root->left, ans);
        ans.push_back(root->val);
    }
}

vector<int> Boundary_Traversal(TreeNode* root) {
    vector<int> ans;
    if (root == NULL) {
        return ans;
    }
    if (root->left == NULL && root->right == NULL) {
        ans.push_back(root->val);
        return ans;
    }
    ans.push_back(root->val);
    Left_Boundary_Nodes(root->left, ans);
    Leaf_Nodes(root, ans);
    Right_Boundary_Nodes(root->right, ans);
    return ans;
}

/// Distribute Coins In Binary Tree

/// Time Complexity - O(n) (one post-order traversal)
/// Space Complexity - O(h) recursion stack where h = height of Binary Tree, O(n) = (Worst Case - Skewed Tree), O(logn) = (Best Case - Balanced Tree)
void Distribute_Coins_In_Binary_Tree(TreeNode* root, int& moves) {
    if (root == NULL) {
        return;
    }
    if (root->left != NULL) {
        Distribute_Coins_In_Binary_Tree(root->left, moves);
        if (root->left->val > 1) {
            int extracoins = root->left->val - 1;
            moves = moves + extracoins;
            root->val = root->val + extracoins;
            root->left->val = 1;
        } else if (root->left->val < 1) {
            int needcoins = abs(root->left->val) + 1;
            moves = moves + needcoins;
            root->val = root->val - needcoins;
            root->left->val = 1;
        }
    }
    if (root->right != NULL) {
        Distribute_Coins_In_Binary_Tree(root->right, moves);
        if (root->right->val > 1) {
            int extracoins = root->right->val - 1;
            moves = moves + extracoins;
            root->val = root->val + extracoins;
            root->right->val = 1;
        } else if (root->right->val < 1) {
            int needcoins = abs(root->right->val) + 1;
            moves = moves + needcoins;
            root->val = root->val - needcoins;
            root->right->val = 1;
        }
    }
}

/// Maximum Width Of Binary Tree

/// Time Complexity - O(n) (level order traversal)
/// Space Complexity - O(n) for the queue (it holds one full level)
int widthOfBinaryTree(TreeNode* root) {
    if (root == NULL) {
        return 0;
    }

    int ans = 1;
    deque<pair<TreeNode*, int>> q;
    q.push_back(make_pair(root, 0));

    while (q.size() != 0) {
        int n = q.size();
        int start = q.front().second;
        int end = q.back().second;
        ans = max(ans, end - start + 1);

        for (int i = 0; i < n; i++) {
            int idx = q.front().second;
            TreeNode* root = q.front().first;
            q.pop_front();
            if (root->left != NULL) {
                q.push_back(make_pair(root->left, 1ll * idx * 2 + 1));
            }
            if (root->right != NULL) {
                q.push_back(make_pair(root->right, 1ll * idx * 2 + 2));
            }
        }
    }
    return ans;
}

/// Path Sum III (Value Of Nodes Can Be Negative Also)

/// Time Complexity - O(n^2) = (Worst Case - Skewed Tree), O(n * logn) = (Best Case - Balanced Tree) (every node starts one downward path search of at most h nodes)
/// Space Complexity - O(h) recursion stack where h = height of Binary Tree, O(n) = (Worst Case - Skewed Tree), O(logn) = (Best Case - Balanced Tree)
int Find_Path_Sum(TreeNode* root, long long targetSum) {
    if (root == NULL) {
        return 0;
    }
    int count = 0;
    if (root->val == targetSum) {
        count++;
    }
    count += Find_Path_Sum(root->left, targetSum - root->val);
    count += Find_Path_Sum(root->right, targetSum - root->val);
    return count;
}

int pathSum(TreeNode* root, int targetSum) {
    if (root == NULL) {
        return 0;
    }
    return Find_Path_Sum(root, targetSum) + pathSum(root->left, targetSum) + pathSum(root->right, targetSum);
}

/// Path Sum III (Using Prefix Sum And Hash Map)

/// Time Complexity - O(n) (every node is visited once and the map lookups are O(1))
/// Space Complexity - O(n) for the prefix sum map (plus O(h) recursion stack)
int total_paths = 0;
long long path_target = 0;
unordered_map<long long, int> prefix_map;

void Find_Path_Sum_Prefix(TreeNode* node, long long current_sum) {
    if (node == NULL) return;

    // 1. Update the running sum
    current_sum += node->val;

    // 2. Check if a valid path ends at the current node
    // If (current_sum - path_target) exists in our map, a valid sub-path exists!
    long long lookup_value = current_sum - path_target;
    if (prefix_map.count(lookup_value)) {
        total_paths += prefix_map[lookup_value];
    }

    // 3. Add the current sum to the map so children can use it
    prefix_map[current_sum]++;

    // 4. Recurse down to the children
    Find_Path_Sum_Prefix(node->left, current_sum);
    Find_Path_Sum_Prefix(node->right, current_sum);

    // 5. Backtrack (Crucial Step)
    // Before returning to the parent, remove this node's sum from the map.
    // This ensures parallel branches don't cross-contaminate each other's prefix sums.
    prefix_map[current_sum]--;
}

int pathSumPrefix(TreeNode* root, int targetSum) {
    path_target = targetSum;
    total_paths = 0;
    prefix_map.clear();

    // Base case: A prefix sum of 0 has occurred exactly 1 time (before the path starts)
    prefix_map[0] = 1;

    Find_Path_Sum_Prefix(root, 0);

    return total_paths;
}

/// Pseudo-Palindromic Paths In A Binary Tree

/// Time Complexity - O(n) (level order traversal, O(1) work per node)
/// Space Complexity - O(n) for the queue (it holds one full level)
int pseudoPalindromicPaths(TreeNode* root) {
    if (root == NULL) {
        return 0;
    }
    queue<pair<TreeNode*, int>> q;
    int count = 0;
    q.push(make_pair(root, 1 << root->val));

    while (q.size() != 0) {
        TreeNode* node = q.front().first;
        int mask = q.front().second;
        q.pop();

        if (node->left != NULL) {
            q.push(make_pair(node->left, mask ^ (1 << node->left->val)));
        }
        if (node->right != NULL) {
            q.push(make_pair(node->right, mask ^ (1 << node->right->val)));
        }
        if (node->left == NULL && node->right == NULL) {
            // at most one digit has an odd count, so at most one bit is set
            if ((mask & (mask - 1)) == 0) {
                count++;
            }
        }
    }
    return count;
}

/// Nodes At Given K Distance In Binary Tree

/// Time Complexity - O(n) (build the parent map + one BFS)
/// Space Complexity - O(n) for the parent map, the visited set and the queue
unordered_map<TreeNode*, TreeNode*> parent;

// Step 1: Build parent map
void buildParent(TreeNode* root) {
    if (!root) return;

    if (root->left) {
        parent[root->left] = root;
        buildParent(root->left);
    }
    if (root->right) {
        parent[root->right] = root;
        buildParent(root->right);
    }
}

vector<int> distanceK(TreeNode* root, TreeNode* target, int k) {
    parent.clear();
    buildParent(root);

    queue<TreeNode*> q;
    unordered_set<TreeNode*> visited;

    q.push(target);
    visited.insert(target);

    int dist = 0;

    // Step 2: BFS
    while (!q.empty()) {
        int size = q.size();

        if (dist == k) break;

        while (size--) {
            TreeNode* node = q.front();
            q.pop();

            // left
            if (node->left && !visited.count(node->left)) {
                visited.insert(node->left);
                q.push(node->left);
            }

            // right
            if (node->right && !visited.count(node->right)) {
                visited.insert(node->right);
                q.push(node->right);
            }

            // parent
            if (parent.count(node) && !visited.count(parent[node])) {
                visited.insert(parent[node]);
                q.push(parent[node]);
            }
        }
        dist++;
    }

    // Step 3: collect results
    vector<int> result;
    while (!q.empty()) {
        result.push_back(q.front()->val);
        q.pop();
    }

    return result;
}

/// Amount Of Time For Binary Tree To Be Infected

/// Time Complexity - O(n) (build the graph + one BFS)
/// Space Complexity - O(n) for the graph, the visited set and the queue
void buildGraph(TreeNode* node, int parent, unordered_map<int, vector<int>>& graph) {
    if (node == NULL) return;

    // If this node has a parent, add the bidirectional edge
    // (Assuming node values are strictly positive integers, so 0 means no parent)
    if (parent != 0) {
        graph[node->val].push_back(parent);
        graph[parent].push_back(node->val);
    }

    // Recurse for children, passing the current node's value as the new parent
    buildGraph(node->left, node->val, graph);
    buildGraph(node->right, node->val, graph);
}

int amountOfTime(TreeNode* root, int start) {
    unordered_map<int, vector<int>> graph;
    buildGraph(root, 0, graph);

    queue<int> q;
    unordered_set<int> visited;
    q.push(start);
    visited.insert(start);

    int minutes = -1;                       // the first pass only processes the start node

    while (!q.empty()) {
        int level_size = q.size();
        minutes++;

        for (int i = 0; i < level_size; i++) {
            int curr = q.front();
            q.pop();
            for (int neighbor : graph[curr]) {
                if (visited.find(neighbor) == visited.end()) {
                    visited.insert(neighbor);
                    q.push(neighbor);
                }
            }
        }
    }
    return minutes;
}

/// Largest Independent Set Problem (In A Binary Tree)

/// Time Complexity - O(n) (every node is solved once and then read from the memo)
/// Space Complexity - O(n) for the memo map (plus O(h) recursion stack)
unordered_map<TreeNode*, int> lis_memo;
int Largest_Independent_Set(TreeNode* root) {
    if (root == NULL) {
        return 0;
    }
    if (lis_memo.find(root) != lis_memo.end()) {
        return lis_memo[root];
    }

    int exc = Largest_Independent_Set(root->left) + Largest_Independent_Set(root->right);

    int inc = 1;
    if (root->left != NULL) {
        inc += Largest_Independent_Set(root->left->left) + Largest_Independent_Set(root->left->right);
    }
    if (root->right != NULL) {
        inc += Largest_Independent_Set(root->right->left) + Largest_Independent_Set(root->right->right);
    }

    return lis_memo[root] = max(inc, exc);
}

/// Maximum Difference Between A Node And Its Ancestor

/// Time Complexity - O(n) (one post-order traversal)
/// Space Complexity - O(h) recursion stack where h = height of Binary Tree, O(n) = (Worst Case - Skewed Tree), O(logn) = (Best Case - Balanced Tree)
pair<int, int> Get_Maximum_Difference(TreeNode* root, int& ans) {
    if (root == NULL) {
        return {INT_MAX, INT_MIN};
    }
    if (root->left == NULL && root->right == NULL) {
        return {root->val, root->val};
    }
    pair<int, int> Lobj = Get_Maximum_Difference(root->left, ans);
    pair<int, int> Robj = Get_Maximum_Difference(root->right, ans);

    int min_num = min(Lobj.first, Robj.first);
    int max_num = max(Lobj.second, Robj.second);

    ans = max(ans, max(root->val - min_num, max_num - root->val));

    min_num = min(min_num, root->val);
    max_num = max(max_num, root->val);

    return {min_num, max_num};
}

int maxAncestorDiff(TreeNode* root) {
    int ans = 0;
    Get_Maximum_Difference(root, ans);
    return ans;
}

/// Construct Binary Tree From Pre-Order And In-Order Traversal

/// Time Complexity - O(n) (every node is built once, the root lookup is O(1))
/// Space Complexity - O(n) for the in-order index map (plus O(h) recursion stack)
TreeNode* buildTreeHelper(vector<int>& preorder, int& preIndex, int inStart, int inEnd, unordered_map<int, int>& inMap) {

    // Base case: If the start index exceeds the end index, this subtree is empty
    if (inStart > inEnd) {
        return NULL;
    }

    // 1. Get the current root from the preorder array and increment the pointer
    int rootVal = preorder[preIndex++];
    TreeNode* root = new TreeNode(rootVal);

    // 2. Find where this root is located in the inorder array
    int inRootIndex = inMap[rootVal];

    // 3. Build the Left Subtree
    // The left subtree uses the inorder elements strictly to the left of the pivot
    root->left = buildTreeHelper(preorder, preIndex, inStart, inRootIndex - 1, inMap);

    // 4. Build the Right Subtree
    // The right subtree uses the inorder elements strictly to the right of the pivot
    root->right = buildTreeHelper(preorder, preIndex, inRootIndex + 1, inEnd, inMap);

    return root;
}

TreeNode* buildTree(vector<int>& preorder, vector<int>& inorder) {
    // Map to store the indices of the inorder elements for O(1) lookups
    unordered_map<int, int> inMap;
    for (int i = 0; i < inorder.size(); i++) {
        inMap[inorder[i]] = i;
    }

    int preIndex = 0;
    // Start the recursive building process using the full boundaries of the inorder array
    return buildTreeHelper(preorder, preIndex, 0, inorder.size() - 1, inMap);
}

/// Construct Binary Tree From Pre-Order And Post-Order Traversal

/// Time Complexity - O(n) (every node is built once, the left boss lookup is O(1))
/// Space Complexity - O(n) for the post-order index map (plus O(h) recursion stack)
TreeNode* build(vector<int>& pre, int preStart, int preEnd,
vector<int>& post, int postStart, int postEnd,
unordered_map<int, int>& postMap) {

    // Base case: No elements left to construct a tree
    if (preStart > preEnd || postStart > postEnd) {
        return NULL;
    }

    // 1. The first element in preorder is always the root
    TreeNode* root = new TreeNode(pre[preStart]);

    // Base case: If there's only one element, it's a leaf node.
    // We must return early to avoid going out of bounds looking for a Left Boss.
    if (preStart == preEnd) {
        return root;
    }

    // 2. Identify the "Left Boss" (the next element in preorder)
    int leftBossVal = pre[preStart + 1];

    // 3. Find the Left Boss in the postorder array to determine the size of the left subtree
    int leftBossPostIndex = postMap[leftBossVal];

    // Number of nodes in the left subtree
    int leftTeamSize = leftBossPostIndex - postStart + 1;

    // 4. Recursively build the Left and Right subtrees using exact index boundaries
    root->left = build(pre, preStart + 1, preStart + leftTeamSize, post, postStart, leftBossPostIndex, postMap);
    root->right = build(pre, preStart + leftTeamSize + 1, preEnd, post, leftBossPostIndex + 1, postEnd - 1, postMap);

    return root;
}

TreeNode* constructFromPrePost(vector<int>& preorder, vector<int>& postorder) {
    // Map to store the indices of the postorder elements for O(1) lookups
    unordered_map<int, int> postMap;
    for (int i = 0; i < postorder.size(); i++) {
        postMap[postorder[i]] = i;
    }

    return build(preorder, 0, preorder.size() - 1,
    postorder, 0, postorder.size() - 1, postMap);
}

/// Pre-Order Traversal Using Stack

/// Time Complexity - O(n) (every node is pushed and popped once)
/// Space Complexity - O(h) stack where h = height of Binary Tree, O(n) = (Worst Case - Skewed Tree), O(logn) = (Best Case - Balanced Tree)
vector<int> preOrder(TreeNode* root) {
    vector<int> output;
    if (root == NULL) {
        return output;
    }
    stack<TreeNode*> st;
    st.push(root);
    while (st.size() != 0) {
        root = st.top();
        st.pop();
        output.push_back(root->val);
        if (root->right != NULL) {
            st.push(root->right);
        }
        if (root->left != NULL) {
            st.push(root->left);
        }
    }
    return output;
}

/// Morris Pre-Order Traversal In Binary Tree

/// Time Complexity - O(n) (every edge is walked at most twice)
/// Space Complexity - O(1) (no stack and no recursion, the tree is threaded temporarily)
vector<int> morrisPreorderTraversal(TreeNode* root) {
    vector<int> result;
    TreeNode* curr = root;

    while (curr != NULL) {

        if (curr->left == NULL) {
            result.push_back(curr->val);  // visit
            curr = curr->right;
        } else {
            // find predecessor
            TreeNode* pred = curr->left;
            while (pred->right != NULL && pred->right != curr) {
                pred = pred->right;
            }

            if (pred->right == NULL) {
                result.push_back(curr->val);  // visit FIRST time
                pred->right = curr;           // create thread
                curr = curr->left;
            } else {
                pred->right = NULL;        // remove thread
                curr = curr->right;
            }
        }
    }
    return result;
}

/// Post-Order Traversal Using Stack (Reverse Of Root-Right-Left)

/// Time Complexity - O(n) (every node is pushed and popped once + one reverse)
/// Space Complexity - O(h) stack where h = height of Binary Tree, O(n) = (Worst Case - Skewed Tree), O(logn) = (Best Case - Balanced Tree)
vector<int> postOrder(TreeNode* root) {
    vector<int> output;
    if (root == NULL) {
        return output;
    }
    stack<TreeNode*> st;
    st.push(root);
    while (st.size() != 0) {
        root = st.top();
        st.pop();
        output.push_back(root->val);
        if (root->left != NULL) {
            st.push(root->left);
        }
        if (root->right != NULL) {
            st.push(root->right);
        }
    }
    reverse(output.begin(), output.end());
    return output;
}

/// In-Order Traversal Using Stack

/// Time Complexity - O(n) (every node is pushed and popped once)
/// Space Complexity - O(h) stack where h = height of Binary Tree, O(n) = (Worst Case - Skewed Tree), O(logn) = (Best Case - Balanced Tree)
vector<int> inorderTraversal(TreeNode* root) {
    vector<int> result;
    stack<TreeNode*> st;
    TreeNode* curr = root;

    while (curr != NULL || !st.empty()) {
        // 1. Go as left as possible
        while (curr != NULL) {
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

/// Time Complexity - O(n) (every edge is walked at most twice)
/// Space Complexity - O(1) (no stack and no recursion, the tree is threaded temporarily)
vector<int> morrisInorderTraversal(TreeNode* root) {
    vector<int> result;
    TreeNode* curr = root;

    while (curr != NULL) {

        if (curr->left == NULL) {
            result.push_back(curr->val);  // visit
            curr = curr->right;
        } else {
            // find predecessor
            TreeNode* pred = curr->left;
            while (pred->right != NULL && pred->right != curr) {
                pred = pred->right;
            }

            if (pred->right == NULL) {
                pred->right = curr;       // create thread
                curr = curr->left;
            } else {
                pred->right = NULL;    // remove thread
                result.push_back(curr->val);  // visit
                curr = curr->right;
            }
        }
    }
    return result;
}

/// Flatten Binary Tree To Linked List (Recursive)

/// Time Complexity - O(n) (every node is visited once)
/// Space Complexity - O(h) recursion stack where h = height of Binary Tree, O(n) = (Worst Case - Skewed Tree), O(logn) = (Best Case - Balanced Tree)
TreeNode* flattenAndGetTail(TreeNode* node) {
    if (node == nullptr) {
        return nullptr;
    }
    if (node->left == nullptr && node->right == nullptr) {
        return node;
    }

    TreeNode* leftTail  = flattenAndGetTail(node->left);
    TreeNode* rightTail = flattenAndGetTail(node->right);

    // Splice flattened left subtree between node and flattened right subtree
    if (leftTail != nullptr) {
        leftTail->right = node->right;
        node->right = node->left;
        node->left = nullptr;
    }

    return (rightTail != nullptr) ? rightTail : leftTail;
}

/// Flatten Binary Tree To Linked List (Morris Traversal)

/// Time Complexity - O(n) (the right spine of every left subtree is walked once)
/// Space Complexity - O(1) (no stack and no recursion)
void flatten(TreeNode* root) {
    TreeNode* curr = root;

    while (curr != nullptr) {
        if (curr->left != nullptr) {
            // 1. Find the rightmost node in the left subtree (predecessor)
            TreeNode* prev = curr->left;
            while (prev->right != nullptr) {
                prev = prev->right;
            }

            // 2. Attach curr's right subtree onto the predecessor's right
            prev->right = curr->right;

            // 3. Move left subtree to the right and clear left
            curr->right = curr->left;
            curr->left = nullptr;
        }

        // 4. Advance to the next node in preorder
        curr = curr->right;
    }
}

/// Serialize And Deserialize A Binary Tree

/// Time Complexity - O(n) (every node is written once and read once)
/// Space Complexity - O(n) for the serialized string and the token list (plus O(h) recursion stack)
void serializeHelper(TreeNode* node, string& out) {
    if (node == nullptr) {
        out += "#,";
        return;
    }
    out += to_string(node->val) + ",";
    serializeHelper(node->left, out);
    serializeHelper(node->right, out);
}

string serialize(TreeNode* root) {
    string out;
    serializeHelper(root, out);
    if (!out.empty()) {
        out.pop_back(); // remove trailing comma
    }
    return out;
}

TreeNode* deserializeHelper(stringstream& ss) {
    string token;
    if (!getline(ss, token, ',') || token == "#") {
        return nullptr;
    }

    // Root -> Left -> Right matches serializeHelper
    TreeNode* node = new TreeNode(stoi(token));
    node->left = deserializeHelper(ss);
    node->right = deserializeHelper(ss);
    return node;
}

TreeNode* deserialize(string data) {
    if (data.empty()) {
        return nullptr;
    }
    stringstream ss(data);
    return deserializeHelper(ss);
}

/// Clone Binary Tree With Random Pointers

/// Time Complexity - O(n) (two traversals, the map lookups are O(1))
/// Space Complexity - O(n) for the map from original nodes to cloned nodes (plus O(h) recursion stack)
unordered_map<Node*, Node*> clone_map;

// Step 1: Clone left & right pointers
Node* cloneStructure(Node* root) {
    if (!root) return NULL;

    Node* clone = new Node(root->data);
    clone_map[root] = clone;

    clone->left = cloneStructure(root->left);
    clone->right = cloneStructure(root->right);

    return clone;
}

// Step 2: Clone random pointers
void cloneRandom(Node* root) {
    if (!root) return;

    clone_map[root]->random = clone_map[root->random];

    cloneRandom(root->left);
    cloneRandom(root->right);
}

Node* cloneTree(Node* root) {
    if (!root) return NULL;

    Node* clonedRoot = cloneStructure(root);
    cloneRandom(root);

    return clonedRoot;
}

/// Complete Binary Tree Inserter

/// Time Complexity - O(n) for the constructor, O(1) for insert() and get_root()
/// Space Complexity - O(n) for the queue
class CBTInserter {
public:
    TreeNode* node;
    queue<TreeNode*> q;

    CBTInserter(TreeNode* root) {
        this->node = root;
        q.push(root);
        while (true) {
            TreeNode* root = q.front();
            if (root->left != NULL && root->right != NULL) {
                q.push(root->left);
                q.push(root->right);
                q.pop();
            } else if (root->left != NULL && root->right == NULL) {
                q.push(root->left);
                break;
            } else if (root->left == NULL && root->right == NULL) {
                break;
            }
        }
    }

    int insert(int val) {
        TreeNode* root = q.front();
        if (root->left == NULL && root->right == NULL) {
            root->left = new TreeNode(val);
            q.push(root->left);
        } else if (root->left != NULL && root->right == NULL) {
            root->right = new TreeNode(val);
            q.push(root->right);
            q.pop();
        }
        return root->val;
    }

    TreeNode* get_root() {
        return node;
    }
};

/// Number Of Good Leaf Nodes Pairs

/// Time Complexity - O(n^2) = (Worst Case, every pair of leaves is compared once at their lowest common ancestor)
/// Space Complexity - O(n) for the distance lists (plus O(h) recursion stack)
int count_pairs = 0;
vector<int> Get_Good_Leaf_Node_Pair(TreeNode* root, int limit) {
    vector<int> temp;
    if (root == NULL) {
        return temp;
    }

    vector<int> Lnode = Get_Good_Leaf_Node_Pair(root->left, limit);
    vector<int> Rnode = Get_Good_Leaf_Node_Pair(root->right, limit);
    if (Lnode.size() == 0 && Rnode.size() == 0) {
        temp.push_back(1);
        return temp;
    }
    for (int& x: Lnode) {
        for (int& y : Rnode) {
            if (x + y <= limit) {
                count_pairs++;
            }
        }
    }
    for (int& x : Lnode) {
        temp.push_back(x + 1);
    }
    for (int& y : Rnode) {
        temp.push_back(y + 1);
    }
    return temp;
}

int countPairs(TreeNode* root, int distance) {
    count_pairs = 0;
    Get_Good_Leaf_Node_Pair(root, distance);
    return count_pairs;
}

/// Delete Nodes And Return Forest

/// Time Complexity - O(n) (one post-order traversal, the set lookups are O(1))
/// Space Complexity - O(n) for the delete set and the forest (plus O(h) recursion stack)
unordered_set<int> del;
vector<TreeNode*> forest;

TreeNode* Delete_Nodes_Dfs(TreeNode* root) {
    if (!root) return NULL;

    root->left = Delete_Nodes_Dfs(root->left);
    root->right = Delete_Nodes_Dfs(root->right);

    if (del.count(root->val)) {
        if (root->left) forest.push_back(root->left);
        if (root->right) forest.push_back(root->right);
        return NULL;    // delete this node
    }

    return root;
}

vector<TreeNode*> delNodes(TreeNode* root, vector<int>& to_delete) {
    del.clear();
    forest.clear();
    for (int x : to_delete) del.insert(x);

    root = Delete_Nodes_Dfs(root);

    if (root) forest.push_back(root);
    return forest;
}

/// Maximum Product Of Splitted Binary Tree

/// Time Complexity - O(n) (one post-order traversal + one pass over the sub-tree sums)
/// Space Complexity - O(n) for the sub-tree sum map (plus O(h) recursion stack)
unordered_map<TreeNode*, long long> subtree_sum;

long long Find_Sum_Of_Nodes(TreeNode* root) {
    if (root == NULL) {
        return 0;
    }

    long long Lsum = Find_Sum_Of_Nodes(root->left);
    long long Rsum = Find_Sum_Of_Nodes(root->right);

    subtree_sum[root] = root->val + Lsum + Rsum;
    return subtree_sum[root];
}

int maxProduct(TreeNode* root) {
    subtree_sum.clear();
    long long total_sum = Find_Sum_Of_Nodes(root);
    long long max_product = 0;

    for (auto& it : subtree_sum) {
        long long sum1 = it.second;
        long long sum2 = total_sum - sum1;
        max_product = max(max_product, sum1 * sum2);
    }
    return max_product % 1000000007;
}

/// Count Nodes With The Highest Score

/// Time Complexity - O(n) (one DFS, every node is visited once)
/// Space Complexity - O(n) for the children lists (plus O(h) recursion stack)
int computeSubtreeSize(int u, const vector<int>& left, const vector<int>& right, vector<int>& subtreeSize) {
    if (u == -1) {
        return 0;
    }
    subtreeSize[u] = 1
                    + computeSubtreeSize(left[u], left, right, subtreeSize)
                    + computeSubtreeSize(right[u], left, right, subtreeSize);
    return subtreeSize[u];
}

int countHighestScoreNodes(vector<int>& parents) {
    int n = static_cast<int>(parents.size());

    // Step 1: Build tree using left/right child arrays
    vector<int> left(n, -1);
    vector<int> right(n, -1);
    int root = 0;

    for (int i = 0; i < n; ++i) {
        int p = parents[i];
        if (p == -1) {
            root = i;
        } else if (left[p] == -1) {
            left[p] = i;
        } else {
            right[p] = i;
        }
    }

    // Step 2: Fill subtreeSize for every node
    vector<int> subtreeSize(n, 0);
    computeSubtreeSize(root, left, right, subtreeSize);

    // Step 3: Virtually remove edges around each node u and look up the 3 parts
    long long maxScore = 0;
    int count = 0;

    for (int u = 0; u < n; ++u) {
        long long score = 1;

        if (left[u] != -1) {
            score *= subtreeSize[left[u]];
        }
        if (right[u] != -1) {
            score *= subtreeSize[right[u]];
        }

        int parentPart = n - subtreeSize[u];
        if (parentPart > 0) {
            score *= parentPart;
        }

        if (score > maxScore) {
            maxScore = score;
            count = 1;
        } else if (score == maxScore) {
            count++;
        }
    }

    return count;
}

/// Binary Tree Cameras

/// Time Complexity - O(n) (one post-order traversal)
/// Space Complexity - O(h) recursion stack where h = height of Binary Tree, O(n) = (Worst Case - Skewed Tree), O(logn) = (Best Case - Balanced Tree)
int cameras = 0;

// 0 = needs camera
// 1 = has camera
// 2 = covered
int Camera_Dfs(TreeNode* root) {
    if (!root) return 2;   // null is covered

    int left = Camera_Dfs(root->left);
    int right = Camera_Dfs(root->right);

    // If any child needs camera, place camera here
    if (left == 0 || right == 0) {
        cameras++;
        return 1;
    }

    // If any child has camera, this node is covered
    if (left == 1 || right == 1) {
        return 2;
    }

    // Otherwise, this node needs a camera
    return 0;
}

int minCameraCover(TreeNode* root) {
    cameras = 0;
    if (Camera_Dfs(root) == 0) {
        cameras++;   // root still needs camera
    }
    return cameras;
}

/// Binary Tree Coloring Game

/// Time Complexity - O(n) (one DFS counts the sizes of the three zones)
/// Space Complexity - O(h) recursion stack where h = height of Binary Tree, O(n) = (Worst Case - Skewed Tree), O(logn) = (Best Case - Balanced Tree)
int countNodes(TreeNode* node, int x, int& leftCount, int& rightCount) {
    if (node == nullptr) {
        return 0;
    }

    int leftSize  = countNodes(node->left, x, leftCount, rightCount);
    int rightSize = countNodes(node->right, x, leftCount, rightCount);

    if (node->val == x) {
        leftCount  = leftSize;
        rightCount = rightSize;
    }

    return 1 + leftSize + rightSize;
}

bool btreeGameWinningMove(TreeNode* root, int n, int x) {
    int leftCount = 0;
    int rightCount = 0;

    countNodes(root, x, leftCount, rightCount);

    int parentCount = n - (1 + leftCount + rightCount);
    int bestRegion = max({leftCount, rightCount, parentCount});

    return bestRegion > n / 2;
}

/// Height Of Binary Tree After Subtree Removal Queries

/// Time Complexity - O(n + q) where q = number of queries (two DFS passes + O(1) per query)
/// Space Complexity - O(n) for the depth, height and answer arrays (node values are 1 to n)
vector<int> depth, height, ans;

int findDepthAndHeight(TreeNode* root, int d) {
    if (!root) return -1;  // null child height
    depth[root->val] = d;

    int leftHeight = findDepthAndHeight(root->left, d + 1);
    int rightHeight = findDepthAndHeight(root->right, d + 1);

    return height[root->val] = max(leftHeight, rightHeight) + 1;
}

void getHeightOfTreeAfterRemoval(TreeNode* root) {
    if (!root) return;

    int u = root->val;
    int leftHeight = root->left ? height[root->left->val] : -1;
    int rightHeight = root->right ? height[root->right->val] : -1;

    if (root->left) {
        int bestThroughU;
        if (root->right) bestThroughU = depth[u] + 1 + rightHeight;
        else bestThroughU = depth[u];

        ans[root->left->val] = max(ans[u], bestThroughU);
        getHeightOfTreeAfterRemoval(root->left);
    }

    if (root->right) {
        int bestThroughU;
        if (root->left) bestThroughU = depth[u] + 1 + leftHeight;
        else bestThroughU = depth[u];

        ans[root->right->val] = max(ans[u], bestThroughU);
        getHeightOfTreeAfterRemoval(root->right);
    }
}

vector<int> treeQueries(TreeNode* root, vector<int>& queries) {
    int maxVal = 100000;  // constraints
    depth.assign(maxVal + 1, 0);
    height.assign(maxVal + 1, 0);
    ans.assign(maxVal + 1, -1);

    findDepthAndHeight(root, 0);

    ans[root->val] = -1;  // removing root leaves empty tree

    getHeightOfTreeAfterRemoval(root);

    vector<int> res;
    for (int x : queries) {
        res.push_back(max(0, ans[x]));  // empty tree => 0
    }
    return res;
}