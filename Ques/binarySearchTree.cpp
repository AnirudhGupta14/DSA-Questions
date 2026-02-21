#include <bits/stdc++.h>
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

/// Minimum Distance Between BST Nodes

/// Space Complexity - O(h) where h = height of BST
/// Time Complexity - O(n) = (Worst Case - Skewed Tree), O(h) = (Average Case), O(nlogn) = (Best Case - Balanced Tree)
int min_diff = INT_MAX;
TreeNode* prev_node = NULL;
void Get_Minimum_Difference(TreeNode* root)
{
    if(root == NULL)
    {
        return;
    }
    Get_Minimum_Difference(root->left);
    if(prev_node != NULL)
    {
        min_diff = min(min_diff, abs(root->val - prev_node->val));
    }
    prev_node = root;
    Get_Minimum_Difference(root->right);
}

/// Insert a node in a BST

/// Space Complexity - O(h) where h = height of BST
/// Time Complexity - O(n) = (Worst Case - Skewed Tree), O(h) = (Average Case), O(nlogn) = (Best Case - Balanced Tree)
TreeNode* insert(TreeNode* root, int Key)
{
    if(root == NULL)
    {
        return new TreeNode(Key);
    }
    if(root->val == Key)
    {
        return root;
    }
    if(root->val > Key)
    {
        root->left = insert(root->left, Key);
    }
    else if(root->val < Key)
    {
        root->right = insert(root->right, Key);
    }
    return root;
}

/// Delete Given Node From BST

/// Space Complexity - O(h) where h = height of BST
/// Time Complexity - O(n) = (Worst Case - Skewed Tree), O(h) = (Average Case), O(nlogn) = (Best Case - Balanced Tree)
TreeNode* Find_Left_Max_Element(TreeNode* root)
{
    if(root->right != NULL)
    {
        return Find_Left_Max_Element(root->right);
    }
    else
    {
        return root;
    }
}

TreeNode* Delete_Node_From_BST(TreeNode* root, int ele)
{
    if(root == NULL)
    {
        return NULL;
    }
    if(ele < root->val)
    {
        root->left = Delete_Node_From_BST(root->left, ele);
    }
    else if(ele > root->val)
    {
        root->right = Delete_Node_From_BST(root->right, ele);
    }
    else if(root->val == ele)
    {
        if(root->left == NULL && root->right == NULL)
        {
            return NULL;
        }
        else if(root->left == NULL)
        {
            return root->right;
        }
        else if(root->right == NULL)
        {
            return root->left;
        }
        else
        {
            TreeNode* temp = Find_Left_Max_Element(root->left);
            root->val = temp->val;
            root->left = Delete_Node_From_BST(root->left, temp->val);
        }
    }
    return root;
}

/// Delete nodes greater than or equal to k

/// Space Complexity - O(h) where h = height of BST
/// Time Complexity - O(n) = (Worst Case - Skewed Tree), O(h) = (Average Case), O(nlogn) = (Best Case - Balanced Tree)
TreeNode* deleteNode(TreeNode* root, int k)
{
    if(root == NULL)
    {
        return NULL;
    }
    if(root->val == k)
    {
        return root->left;
    }
    else if(root->val > k)
    {
        return deleteNode(root->left, k);
    }
    else if(root->val < k)
    {
        root->right = deleteNode(root->right, k);
    }
    return root;
}

/// Delete Nodes outside range of low and high

/// Space Complexity - O(h) where h = height of BST
/// Time Complexity - O(n) = (Worst Case - Skewed Tree), O(h) = (Average Case), O(nlogn) = (Best Case - Balanced Tree)
TreeNode* trimBST(TreeNode* root, int low, int high) 
{
    if (!root) return nullptr;

    // Case 1: node value too small
    if (root->val < low) 
    {
        return trimBST(root->right, low, high);
    }

    // Case 2: node value too large
    if (root->val > high) 
    {
        return trimBST(root->left, low, high);
    }

    // Case 3: node is within range
    root->left  = trimBST(root->left, low, high);
    root->right = trimBST(root->right, low, high);

    return root;
}

/// Delete Nodes in range of low and high

/// Space Complexity - O(h) where h = height of BST
/// Time Complexity - O(n) = (Worst Case - Skewed Tree), O(h) = (Average Case), O(nlogn) = (Best Case - Balanced Tree)
TreeNode* Remove_Keys_In_Range(TreeNode* root, int low, int high)
{
    if (root == NULL)
        return NULL;

    // First handle current node
    if (root->val >= low && root->val <= high)
    {
        TreeNode* leftSub  = Remove_Keys_In_Range(root->left, low, high);
        TreeNode* rightSub = Remove_Keys_In_Range(root->right, low, high);

        // If left subtree is empty, return right subtree
        if (leftSub == NULL)
            return rightSub;

        // Attach right subtree to rightmost node of left subtree
        TreeNode* temp = leftSub;
        while (temp->right != NULL)
            temp = temp->right;

        temp->right = rightSub;
        return leftSub;
    }

    // If node should be kept
    root->left  = Remove_Keys_In_Range(root->left, low, high);
    root->right = Remove_Keys_In_Range(root->right, low, high);

    return root;
}

/// Construct BST From Pre-Order Traversal array
/// Check Weather Possible To Construct BST From Given Pre-Order Or Not

/// Space Complexity - O(h) where h = height of BST
/// Time Complexity - O(n)
TreeNode* buildBST(vector<int>& preorder, int& idx, int minVal, int maxVal)
{
    // all nodes used OR value out of range
    if (idx >= preorder.size())
        return NULL;

    int val = preorder[idx];

    if (val < minVal || val > maxVal)
        return NULL;

    // valid node
    TreeNode* root = new TreeNode(val);
    idx++;

    root->left  = buildBST(preorder, idx, minVal, val);
    root->right = buildBST(preorder, idx, val, maxVal);

    return root;
}

TreeNode* constructBSTorNull(vector<int>& preorder)
{
    int idx = 0;

    TreeNode* root = buildBST(preorder, idx, INT_MIN, INT_MAX);

    // if all elements were NOT used → invalid preorder
    if (idx != preorder.size())
        return NULL;

    return root;
}

/// Construct BST From Post-Order Traversal array

/// Space Complexity - O(h) where h = height of BST
/// Time Complexity - O(n)
TreeNode* buildBSTFromPost(vector<int>& post, int& idx, int minVal, int maxVal)
{
    if (idx < 0)
        return NULL;

    int val = post[idx];

    if (val < minVal || val > maxVal)
        return NULL;

    TreeNode* root = new TreeNode(val);
    idx--;

    // IMPORTANT: build right first
    root->right = buildBSTFromPost(post, idx, val, maxVal);
    root->left  = buildBSTFromPost(post, idx, minVal, val);

    return root;
}

TreeNode* constructBSTorNull_Postorder(vector<int>& postorder)
{
    int idx = postorder.size() - 1;

    TreeNode* root = buildBSTFromPost(postorder, idx, INT_MIN, INT_MAX);

    // if some elements not used → invalid postorder
    if (idx != -1)
        return NULL;

    return root;
}

/// Leaf nodes from Preorder of a Binary Search Tree

/// Space Complexity - O(h) where h = height of BST
/// Time Complexity - O(n)
void findLeaves(vector<int>& preorder, vector<int>& inorder, int& preIdx, int l, int r) 
{
    if (l > r)
        return;

    int rootVal = preorder[preIdx++];

    // Find root index in inorder using binary search
    int idx = lower_bound(inorder.begin() + l, inorder.begin() + r + 1, rootVal) - inorder.begin();

    // Leaf node condition
    if (l == r) 
    {
        cout << rootVal << " ";
        return;
    }

    // Left subtree
    findLeaves(preorder, inorder, preIdx, l, idx - 1);

    // Right subtree
    findLeaves(preorder, inorder, preIdx, idx + 1, r);
}

/// Convert Binary Tree To BST

/// Space Complexity - O(n) 
/// Time Complexity - O(nlogn)
void Get_InOrder(TreeNode* root, vector<int>& arr)
{
    if(root == NULL)
    {
        return;
    }
    Get_InOrder(root->left, arr);
    arr.push_back(root->val);
    Get_InOrder(root->right, arr);
}

void Set_To_BST(TreeNode* root, vector<int>& arr, int& idx)
{
    if(root == NULL)
    {
        return;
    }
    Set_To_BST(root->left, arr, idx);
    root->val = arr[idx++];
    Set_To_BST(root->right, arr, idx);
}

TreeNode* binaryTree_To_BST(TreeNode *root)
{
    vector<int> arr;
    Get_InOrder(root, arr);
    sort(arr.begin(), arr.end());
    int idx = 0;
    Set_To_BST(root, arr, idx);
    return root;
}

/// Convert BST To MAX Heap

/// Space Complexity - O(n) 
/// Time Complexity - O(n)
void Reverse_Inorder(TreeNode* root, vector<int>& inorder)
{
    if(root == NULL)
    {
        return;
    }
    Reverse_Inorder(root->right, inorder);
    inorder.push_back(root->val);
    Reverse_Inorder(root->left, inorder);
}

void Get_MAX_Heap(TreeNode* root, vector<int>& inorder, int& idx)
{
    if(root == NULL)
    {
        return;
    }
    root->val = inorder[idx++];
    Get_MAX_Heap(root->right, inorder, idx);
    Get_MAX_Heap(root->left, inorder, idx);
}

void convertToMaxHeapUtil(TreeNode* root)
{
    vector<int> inorder;
    Reverse_Inorder(root, inorder);
    int idx = 0;
    Get_MAX_Heap(root, inorder, idx);
}

/// Convert BST To Balanced BST

/// Space Complexity - O(n) 
/// Time Complexity - O(nlogn) 
TreeNode* Get_balanced_BST(vector<int>& arr, int si, int ei)
{
   if(si > ei)
   {
       return NULL;
   }
   if(si == ei)
   {
       TreeNode* root = new TreeNode(arr[si]);
       return root;
   }
   int mid = (si + ei) / 2;
   TreeNode* root = new TreeNode(arr[mid]);
   root->left = Get_balanced_BST(arr, si, mid - 1);
   root->right = Get_balanced_BST(arr, mid + 1, ei);
   return root;
}

TreeNode* buildBalancedTree(TreeNode* root)
{
   vector<int> arr;
   Get_InOrder(root, arr);
   int n = arr.size();
   return Get_balanced_BST(arr, 0, n - 1);
}

/// Valid BST from Preorder

/// Space Complexity - O(n) 
/// Time Complexity - O(n) 
bool canRepresentBST(vector<int>& pre)
{
    stack<int> st;
    int root = INT_MIN;

    for (int x : pre)
    {
        if (x < root)
            return false;

        while (!st.empty() && st.top() < x)
        {
            root = st.top();
            st.pop();
        }

        st.push(x);
    }
    return true;
}

/// Recover Binary Search Tree

/// Space Complexity - O(h) where h = height of BST
/// Time Complexity - O(n)
TreeNode* first = NULL;
TreeNode* last = NULL;
TreeNode* prev_node = NULL;
void Get_Incorrect_Nodes(TreeNode* root)
{
    if(root == NULL)
    {
        return;
    }
    Get_Incorrect_Nodes(root->left);
    if(prev_node != NULL && prev_node->val > root->val)
    {
        if(first == NULL)
        {
            first = prev_node;
        }
        last = root;
    }
    prev_node = root;
    Get_Incorrect_Nodes(root->right);
}

void correctBST(TreeNode* root)
{
    Get_Incorrect_Nodes(root);
    swap(first->val, last->val);
}

/// In-order Predecessor and Successor Of BST

/// Space Complexity - O(h) where h = height of BST
/// Time Complexity - O(n) = (Worst Case - Skewed Tree), O(h) = (Average Case), O(nlogn) = (Best Case - Balanced Tree)
TreeNode* pre = NULL;
TreeNode* succ = NULL;
void Find_Successor(TreeNode* root, int ele)
{
    while(root != NULL)
    {
        succ = root;
        root = root->left;
    }
}

void Find_Predecessor(TreeNode* root, int ele)
{
    while(root != NULL)
    {
        pre = root;
        root = root->right;
    }
}

void findPreSuc(TreeNode* root, int ele)
{
    if(root == NULL)
    {
        return;
    }
    if(root->val == ele)
    {
        if(root->left != NULL)
        {
            Find_Predecessor(root->left, ele);
        }
        if(root->right != NULL)
        {
            Find_Successor(root->right, ele);
        }
        return;
    }
    if(root->val < ele)
    {
        pre = root;
        findPreSuc(root->right, ele);
    }
    else if(root->val > ele)
    {
        succ = root;
        findPreSuc(root->left, ele);
    }
}

/// Replace every element with the least greater element on its right

/// Space Complexity - O(h) where h = height of BST
/// Time Complexity - O(n) = (Worst Case - Skewed Tree), O(h) = (Average Case), O(nlogn) = (Best Case - Balanced Tree)
TreeNode* insert(TreeNode* root, int key, int& succ)
{
    if (root == NULL)
        return new TreeNode(key);

    if (key < root->val)
    {
        succ = root->val;               // possible successor
        root->left = insert(root->left, key, succ);
    }
    else
    {
        root->right = insert(root->right, key, succ);
    }

    return root;
}

vector<int> replaceWithLeastGreater(vector<int>& arr)
{
    int n = arr.size();
    vector<int> result(n);
    TreeNode* root = NULL;

    for (int i = n - 1; i >= 0; i--)
    {
        int succ = -1;
        root = insert(root, arr[i], succ);
        result[i] = succ;
    }

    return result;
}

/// BST Iterator Using Stack (Space Complexity - 0(log(n))

/// Space Complexity - O(n) 
/// Time Complexity - O(n) 
class BSTIterator
{
    public:
    stack<TreeNode*> st;

    BSTIterator(TreeNode* root)
    {
        Partial_InOrder_Traversal(root);
    }

    void Partial_InOrder_Traversal(TreeNode* root)
    {
        while(root != NULL)
        {
            st.push(root);
            root = root->left;
        }
    }

    int next()
    {
        TreeNode* top = st.top();
        st.pop();
        Partial_InOrder_Traversal(top->right);
        return top->val;
    }

    bool HasNext()
    {
        if(st.size() == 0)
        {
            return false;
        }
        return true;
    }
};

/// BST Iterator Using Morris Traversal 

/// Space Complexity - O(1) where h = height of BST
/// Time Complexity - O(n)
class BSTIterator 
{
    TreeNode* cur;

    BSTIterator(TreeNode* root) 
    {
        cur = root;
    }

    bool hasNext() 
    {
        return cur != nullptr;
    }

    int next() 
    {
        int result = -1;

        while (cur) {
            // Case 1: No left child
            if (cur->left == nullptr) 
            {
                result = cur->val;
                cur = cur->right;
                break;
            }
            else 
            {
                // Find inorder predecessor
                TreeNode* pred = cur->left;
                while (pred->right && pred->right != cur) 
                {
                    pred = pred->right;
                }

                // Create thread
                if (pred->right == nullptr) 
                {
                    pred->right = cur;
                    cur = cur->left;
                }
                // Remove thread and visit
                else 
                {
                    pred->right = nullptr;
                    result = cur->val;
                    cur = cur->right;
                    break;
                }
            }
        }
        return result;
    }
};

/// Merge two BST 's

/// Space Complexity - O(n + m) 
/// Time Complexity - O(n) = (Worst Case - Skewed Tree), O(h) = (Average Case)
vector<int> merge(TreeNode* root1, TreeNode* root2)
{
    vector<int> output;

    BSTIterator obj1(root1);
    BSTIterator obj2(root2);

    int num1 = obj1.next();
    int num2 = obj2.next();

    while(true)
    {
        if(num1 <= num2)
        {
            output.push_back(num1);
            if(obj1.HasNext() == true)
            {
                num1 = obj1.next();
            }
            else
            {
                output.push_back(num2);
                break;
            }
        }
        else
        {
            output.push_back(num2);
            if(obj2.HasNext() == true)
            {
                num2 = obj2.next();
            }
            else
            {
                output.push_back(num1);
                break;
            }
        }
    }

    while(obj1.HasNext() == true)
    {
        output.push_back(obj1.next());

    }
    while(obj2.HasNext() == true)
    {
        output.push_back(obj2.next());

    }

    return output;
}

/// Print All Pairs In BST With Given Sum

/// Space Complexity - O(n) 
/// Time Complexity - O(n) 
class BST_Iterator
{
    public:
    stack<TreeNode*> st;
    bool isReverse;

    BST_Iterator(TreeNode* root, bool isReverse)
    {
        this->isReverse = isReverse;
        Push_val_In_Stack(root);
    }

    void Push_val_In_Stack(TreeNode* root)
    {
        while(root != NULL)
        {
            this->st.push(root);
            if(isReverse == true)
            {
                root = root->right;
            }
            else
            {
                root = root->left;
            }
        }
    }

    bool Has_Next()
    {
        if(st.size() == 0)
        {
            return false;
        }
        return true;
    }

    int next()
    {
        TreeNode* temp = st.top();
        st.pop();
        if(isReverse == true)
        {
            Push_val_In_Stack(temp->left);
        }
        else
        {
            Push_val_In_Stack(temp->right);
        }
        return temp->val;
    }
};

bool Is_Pair_Present(TreeNode* root, int target)
{
    BST_Iterator Nobj(root, false);
    BST_Iterator Robj(root, true);
    int Left = Nobj.next();
    int Right= Robj.next();
    while(Left < Right)
    {
        if(Left + Right == target)
        {
            return true;
        }
        else if(Left + Right < target)
        {
            if(Nobj.Has_Next() == true)
            {
                Left = Nobj.next();
            }
            else
            {
                return false;
            }
        }
        else if(Left + Right > target)
        {
            if(Robj.Has_Next() == true)
            {
                Right = Robj.next();
            }
            else
            {
                return false;
            }
        }
    }
    return false;
}

/// Get All Traversal From Single Function

/// Space Complexity - O(h) where h = height of BST
/// Time Complexity - O(n)
void Get_Traversal(TreeNode* root, vector<int>& pre, vector<int>& post, vector<int>& in)
{
    stack<pair<TreeNode*,int>> st;
    st.push(make_pair(root, 1));
    while(st.size() != 0)
    {
        pair<TreeNode*,int> temp = st.top();
        if(temp.second == 1)
        {
            pre.push_back(temp.first->val);
            st.top().second++;
            if(temp.first->left != NULL)
            {
                st.push(make_pair(temp.first->left, 1));
            }
        }
        else if(temp.second == 2)
        {
            in.push_back(temp.first->val);
            st.top().second++;
            if(temp.first->right != NULL)
            {
                st.push(make_pair(temp.first->right, 1));
            }
        }
        else if(temp.second == 3)
        {
            post.push_back(temp.first->val);
            st.pop();
        }
    }
}

/// Flatten Binary Search Tree InOrder Traversal

/// Space Complexity - O(n) 
/// Time Complexity - O(n)
TreeNode* prev_node = NULL;
void Flatten_Binary_Search_Tree(TreeNode* root)
{
    if(root == NULL)
    {
        return;
    }
    Flatten_Binary_Search_Tree(root->left);
    prev_node->left = NULL;
    prev_node->right = root;
    prev_node = root;
    Flatten_Binary_Search_Tree(root->right);
}

TreeNode* Flatten(TreeNode* root)
{
    TreeNode* dummy = new TreeNode(-1);
    prev_node = dummy;
    Flatten_Binary_Search_Tree(root);
    return dummy->right;
}

/// AVL Tree Insertion

/// Space Complexity - O(1) 
/// Time Complexity - O(n) = (Worst Case - Skewed Tree), O(h) = (Average Case)
int Height_AVL(TreeNode* root)
{
    if(root == NULL)
    {
        return 0;
    }
    return max(Height_AVL(root->left), Height_AVL(root->right)) + 1;
}

int Balance_Factor(TreeNode* root)
{
    if(root == NULL)
    {
        return -1;
    }
    return (Height_AVL(root->left) - Height_AVL(root->right));
}

TreeNode* Right_Rotation(TreeNode* root)
{
    TreeNode* parent = root->left;
    TreeNode* temp = root->left->right;
    parent->right = root;
    root->left = temp;
    return parent;
}

TreeNode* Left_Rotation(TreeNode* root)
{
    TreeNode* parent = root->right;
    TreeNode* temp = root->right->left;
    parent->left = root;
    root->right = temp;
    return parent;
}

TreeNode* insertToAVL(TreeNode* root, int val)
{
    if(root == NULL)
    {
        return new TreeNode(val);
    }
    if(root->val < val)
    {
        root->right = insertToAVL(root->right, val);
    }
    else if(root->val > val)
    {
        root->left = insertToAVL(root->left, val);
    }
    int factor = Balance_Factor(root);
    if(factor > 1 && val < root->left->val)
    {
        return Right_Rotation(root);
    }
    else if(factor < -1 && val > root->right->val)
    {
        return Left_Rotation(root);
    }
    else if(factor > 1 && val > root->left->val)
    {
        root->left = Left_Rotation(root->left);
        return Right_Rotation(root);
    }
    else if(factor < -1 && val < root->right->val)
    {
        root->right = Right_Rotation(root->right);
        return Left_Rotation(root);
    }
    return root;
}

/// AVL Tree Deletion

/// Space Complexity - O(1) 
/// Time Complexity - O(n) = (Worst Case - Skewed Tree), O(h) = (Average Case)
TreeNode* Find_Max_Element(TreeNode* root)
{
    if(root->right != NULL)
    {
        return Find_Max_Element(root->right);
    }
    return root;
}

TreeNode* Delete_Node_AVL(TreeNode* root, int ele)
{
    if(root == NULL)
    {
        return NULL;
    }
    if(ele < root->val)
    {
        root->left = Delete_Node_AVL(root->left, ele);
    }
    else if(ele > root->val)
    {
        root->right = Delete_Node_AVL(root->right, ele);
    }
    else if(root->val == ele)
    {
        if(root->left == NULL && root->right == NULL)
        {
            root = NULL;
        }
        else if(root->left == NULL)
        {
            root = root->right;
        }
        else if(root->right == NULL)
        {
            root = root->left;
        }
        else
        {
            TreeNode* temp = Find_Max_Element(root->left);
            root->val = temp->val;
            root->left = Delete_Node_AVL(root->left, temp->val);
        }
    }
    if(root == NULL)
    {
        return NULL;
    }
    int height = Height_AVL(root);
    int factor = Balance_Factor(root);

    if(factor > 1)
    {
        if(Balance_Factor(root->left) >= 0)
        {
            return Right_Rotation(root);
        }
        else
        {
            root->left = Left_Rotation(root->left);
            return Right_Rotation(root);
        }
    }
    else if(factor < -1)
    {
        if(Balance_Factor(root->right) <= 0)
        {
            return Left_Rotation(root);
        }
        else
        {
            root->right = Right_Rotation(root->right);
            return Left_Rotation(root);
        }
    }
    return root;
}