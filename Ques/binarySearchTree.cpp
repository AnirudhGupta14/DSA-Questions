#include <bits/stdc++.h>
using namespace std;

class TreeNode {
public:
    int val;
    TreeNode* left;
    TreeNode* right;

    TreeNode(int val) : val(val), left(NULL), right(NULL) {}
};

/// Minimum Distance Between BST Nodes

/// Time Complexity - O(n) in all cases (in-order traversal visits every node exactly once)
/// Space Complexity - O(h) recursion stack where h = height of BST, O(n) = (Worst Case - Skewed Tree), O(logn) = (Best Case - Balanced Tree)
int min_diff = INT_MAX;
TreeNode* prev_node = NULL;
void Get_Minimum_Difference(TreeNode* root) {
    if (!root) return;

    Get_Minimum_Difference(root->left);

    // in-order gives sorted values, so the min difference is always between neighbours
    if (prev_node) {
        min_diff = min(min_diff, root->val - prev_node->val);
    }
    prev_node = root;

    Get_Minimum_Difference(root->right);
}

/// Insert a node in a BST

/// Time Complexity - O(h) where h = height of BST, O(n) = (Worst Case - Skewed Tree), O(logn) = (Best Case - Balanced Tree)
/// Space Complexity - O(h) recursion stack where h = height of BST, O(n) = (Worst Case - Skewed Tree), O(logn) = (Best Case - Balanced Tree)
TreeNode* insert(TreeNode* root, int Key) {
    if (!root) return new TreeNode(Key);

    // duplicate key: nothing to insert
    if (root->val == Key) return root;

    if (Key < root->val) {
        root->left = insert(root->left, Key);
    } else {
        root->right = insert(root->right, Key);
    }
    return root;
}

/// Delete Given Node From BST

/// Time Complexity - O(h) where h = height of BST, O(n) = (Worst Case - Skewed Tree), O(logn) = (Best Case - Balanced Tree)
/// Space Complexity - O(h) recursion stack where h = height of BST, O(n) = (Worst Case - Skewed Tree), O(logn) = (Best Case - Balanced Tree)
TreeNode* Find_Left_Max_Element(TreeNode* root) {
    // largest value in a subtree is its right-most node
    while (root->right) root = root->right;
    return root;
}

TreeNode* Delete_Node_From_BST(TreeNode* root, int ele) {
    if (!root) return NULL;

    if (ele < root->val) {
        root->left = Delete_Node_From_BST(root->left, ele);
        return root;
    }
    if (ele > root->val) {
        root->right = Delete_Node_From_BST(root->right, ele);
        return root;
    }

    // root->val == ele: this is the node to delete
    // 0 or 1 child: replace the node with its only child (or NULL)
    if (!root->left || !root->right) {
        TreeNode* child = root->left ? root->left : root->right;
        delete root;
        return child;
    }

    // 2 children: copy the in-order predecessor here, then delete it from the left subtree
    TreeNode* pred = Find_Left_Max_Element(root->left);
    root->val = pred->val;
    root->left = Delete_Node_From_BST(root->left, pred->val);
    return root;
}

/// Delete Nodes Greater Than or Equal to K From BST

/// Time Complexity - O(h) where h = height of BST, O(n) = (Worst Case - Skewed Tree), O(logn) = (Best Case - Balanced Tree)
/// Space Complexity - O(h) recursion stack where h = height of BST, O(n) = (Worst Case - Skewed Tree), O(logn) = (Best Case - Balanced Tree)
TreeNode* deleteNodesGreaterOrEqual(TreeNode* root, int k) {
    if (!root) return NULL;

    if (root->val >= k) {
        // this node and everything in its right subtree are >= k
        return deleteNodesGreaterOrEqual(root->left, k);
    }

    // root->val < k: keep it, the left subtree is already < k
    root->right = deleteNodesGreaterOrEqual(root->right, k);
    return root;
}

/// Trim BST (Delete Nodes Outside Range of Low and High)

/// Time Complexity - O(n) where n = number of nodes (nodes outside the range are skipped with their whole subtree, but in the worst case every node is in range and visited)
/// Space Complexity - O(h) recursion stack where h = height of BST, O(n) = (Worst Case - Skewed Tree), O(logn) = (Best Case - Balanced Tree)
TreeNode* trimBST(TreeNode* root, int low, int high) {
    // Base case: If we reach an empty node, return nothing.
    if (root == NULL) {
        return NULL;
    }

    // Case 1: Node is too small.
    // Skip it and its left subtree, return the processed right subtree.
    if (root->val < low) {
        return trimBST(root->right, low, high);
    }

    // Case 2: Node is too large.
    // Skip it and its right subtree, return the processed left subtree.
    if (root->val > high) {
        return trimBST(root->left, low, high);
    }

    // Case 3: Node is within the range.
    // Keep the node, but recursively trim its children.
    root->left = trimBST(root->left, low, high);
    root->right = trimBST(root->right, low, high);

    return root;
}

/// Delete Nodes in Range [Low, High] From BST

/// Time Complexity - O(n) where n = number of nodes (out-of-range subtrees are skipped, but in the worst case every node is in range and visited once)
/// Space Complexity - O(h) recursion stack where h = height of BST, O(n) = (Worst Case - Skewed Tree), O(logn) = (Best Case - Balanced Tree)
TreeNode* deleteNodesInRange(TreeNode* root, int low, int high) {
    if (root == NULL) {
        return NULL;
    }

    // Case 1: node is too small, so its left side is safe. Clean the right.
    if (root->val < low) {
        root->right = deleteNodesInRange(root->right, low, high);
        return root;
    }

    // Case 2: node is too large, so its right side is safe. Clean the left.
    if (root->val > high) {
        root->left = deleteNodesInRange(root->left, low, high);
        return root;
    }

    // Case 3: node is in range and must be deleted.
    // First clean both subtrees.
    root->left  = deleteNodesInRange(root->left,  low, high);
    root->right = deleteNodesInRange(root->right, low, high);

    TreeNode* left  = root->left;
    TreeNode* right = root->right;
    delete root;                          // free the deleted node

    // If one side is empty, return the other.
    if (left == NULL)  return right;
    if (right == NULL) return left;

    // Both exist: all of left < all of right.
    // Attach left to the minimum node of right.
    TreeNode* rightMin = right;
    while (rightMin->left != NULL) {
        rightMin = rightMin->left;
    }
    rightMin->left = left;

    return right;
}

/// Construct BST From Pre-Order Traversal Array
/// Check Whether It Is Possible To Construct BST From Given Pre-Order Or Not

/// Time Complexity - O(n) where n = size of preorder (each element is consumed once, and the total number of calls is at most 2n + 1)
/// Space Complexity - O(h) recursion stack where h = height of BST, O(n) = (Worst Case - Skewed Tree), O(logn) = (Best Case - Balanced Tree)
TreeNode* buildBST(vector<int>& preorder, int& idx, int minVal, int maxVal) {
    // all nodes used
    if (idx >= preorder.size()) return NULL;

    int val = preorder[idx];

    // value out of the allowed range, so it belongs to an ancestor's other side
    if (val < minVal || val > maxVal) return NULL;

    // valid node
    TreeNode* root = new TreeNode(val);
    idx++;

    root->left = buildBST(preorder, idx, minVal, val);
    root->right = buildBST(preorder, idx, val, maxVal);

    return root;
}

TreeNode* constructBSTorNull(vector<int>& preorder) {
    int idx = 0;

    TreeNode* root = buildBST(preorder, idx, INT_MIN, INT_MAX);

    // if all elements were NOT used, the preorder is invalid
    if (idx != preorder.size()) return NULL;

    return root;
}

/// Construct BST From Post-Order Traversal Array
/// Check Whether It Is Possible To Construct BST From Given Post-Order Or Not

/// Time Complexity - O(n) where n = size of postorder (each element is consumed once, and the total number of calls is at most 2n + 1)
/// Space Complexity - O(h) recursion stack where h = height of BST, O(n) = (Worst Case - Skewed Tree), O(logn) = (Best Case - Balanced Tree)
TreeNode* buildBSTFromPost(vector<int>& post, int& idx, int minVal, int maxVal) {
    // all nodes used
    if (idx < 0) return NULL;

    int val = post[idx];

    // value out of the allowed range, so it belongs to an ancestor's other side
    if (val < minVal || val > maxVal) return NULL;

    // valid node (post-order is Left, Right, Root, so we read it from the back)
    TreeNode* root = new TreeNode(val);
    idx--;

    // IMPORTANT: build right first
    root->right = buildBSTFromPost(post, idx, val, maxVal);
    root->left = buildBSTFromPost(post, idx, minVal, val);

    return root;
}

TreeNode* constructBSTorNull_Postorder(vector<int>& postorder) {
    int idx = postorder.size() - 1;

    TreeNode* root = buildBSTFromPost(postorder, idx, INT_MIN, INT_MAX);

    // if some elements were NOT used, the postorder is invalid
    if (idx != -1) return NULL;

    return root;
}

/// Leaf Nodes From Preorder Of A Binary Search Tree

/// Time Complexity - O(n) where n = size of preorder (each element is consumed once)
/// Space Complexity - O(h) recursion stack where h = height of BST, O(n) = (Worst Case - Skewed Tree), O(logn) = (Best Case - Balanced Tree)
void solve(const vector<int>& pre, int& idx, long long lo, long long hi, vector<int>& leaves) {
    if (idx >= (int)pre.size()) return;

    int val = pre[idx];
    if (val < lo || val > hi) return;        // doesn't belong in this subtree

    idx++;                                   // take this node
    int start = idx;

    solve(pre, idx, lo, (long long)val - 1, leaves);   // left subtree
    solve(pre, idx, (long long)val + 1, hi, leaves);   // right subtree

    if (idx == start) leaves.push_back(val);           // no child took anything, so it is a leaf
}

vector<int> leafNodes(vector<int>& pre) {
    vector<int> leaves;
    int idx = 0;
    solve(pre, idx, LLONG_MIN, LLONG_MAX, leaves);
    return leaves;
}

/// Convert Binary Tree To BST

/// Time Complexity - O(nlogn) (in-order O(n) + sort O(nlogn) + rewrite O(n))
/// Space Complexity - O(n) for the in-order array (plus O(h) recursion stack)
void Get_InOrder(TreeNode* root, vector<int>& arr) {
    if (root == NULL) {
        return;
    }
    Get_InOrder(root->left, arr);
    arr.push_back(root->val);
    Get_InOrder(root->right, arr);
}

void Set_To_BST(TreeNode* root, vector<int>& arr, int& idx) {
    if (root == NULL) {
        return;
    }
    Set_To_BST(root->left, arr, idx);
    root->val = arr[idx++];
    Set_To_BST(root->right, arr, idx);
}

TreeNode* binaryTree_To_BST(TreeNode *root) {
    vector<int> arr;
    Get_InOrder(root, arr);
    sort(arr.begin(), arr.end());
    int idx = 0;
    Set_To_BST(root, arr, idx);
    return root;
}

/// Convert BST To Max Heap

/// Time Complexity - O(n) (reverse in-order and the rewrite each visit every node once)
/// Space Complexity - O(n) for the in-order array (plus O(h) recursion stack)
void Reverse_Inorder(TreeNode* root, vector<int>& inorder) {
    if (root == NULL) {
        return;
    }
    Reverse_Inorder(root->right, inorder);
    inorder.push_back(root->val);
    Reverse_Inorder(root->left, inorder);
}

void Get_MAX_Heap(TreeNode* root, vector<int>& inorder, int& idx) {
    if (root == NULL) {
        return;
    }
    root->val = inorder[idx++];
    Get_MAX_Heap(root->right, inorder, idx);
    Get_MAX_Heap(root->left, inorder, idx);
}

void convertToMaxHeapUtil(TreeNode* root) {
    vector<int> inorder;
    Reverse_Inorder(root, inorder);
    int idx = 0;
    Get_MAX_Heap(root, inorder, idx);
}

/// Convert BST To Balanced BST

/// Time Complexity - O(n) (in-order O(n) + building the tree from the sorted array O(n))
/// Space Complexity - O(n) for the array and the new tree (plus O(logn) recursion stack)
TreeNode* Get_balanced_BST(vector<int>& arr, int si, int ei) {
    if (si > ei) {
        return NULL;
    }
    if (si == ei) {
        TreeNode* root = new TreeNode(arr[si]);
        return root;
    }
    int mid = (si + ei) / 2;
    TreeNode* root = new TreeNode(arr[mid]);
    root->left = Get_balanced_BST(arr, si, mid - 1);
    root->right = Get_balanced_BST(arr, mid + 1, ei);
    return root;
}

TreeNode* buildBalancedTree(TreeNode* root) {
    vector<int> arr;
    Get_InOrder(root, arr);
    int n = arr.size();
    return Get_balanced_BST(arr, 0, n - 1);
}

/// Recover Binary Search Tree (Two Nodes Swapped)

/// Time Complexity - O(n) (one in-order traversal)
/// Space Complexity - O(h) recursion stack where h = height of BST, O(n) = (Worst Case - Skewed Tree), O(logn) = (Best Case - Balanced Tree)
TreeNode* first = NULL;
TreeNode* last = NULL;
TreeNode* prev_node = NULL;
void Get_Incorrect_Nodes(TreeNode* root) {
    if (root == NULL) {
        return;
    }
    Get_Incorrect_Nodes(root->left);
    if (prev_node != NULL && prev_node->val > root->val) {
        if (first == NULL) {
            first = prev_node;
        }
        last = root;
    }
    prev_node = root;
    Get_Incorrect_Nodes(root->right);
}

void correctBST(TreeNode* root) {
    Get_Incorrect_Nodes(root);
    swap(first->val, last->val);
}

/// In-order Predecessor And Successor Of BST

/// Time Complexity - O(h) where h = height of BST, O(n) = (Worst Case - Skewed Tree), O(logn) = (Best Case - Balanced Tree)
/// Space Complexity - O(1) (iterative, no recursion stack)
void findPreSuc(TreeNode* root, TreeNode*& pred, TreeNode*& succ, int key) {
    // Initialize them as null
    pred = NULL;
    succ = NULL;

    // 1. Find Successor
    TreeNode* curr = root;
    while (curr != NULL) {
        if (curr->val > key) {
            // Potential successor found, try to find a smaller one on the left
            succ = curr;
            curr = curr->left;
        } else {
            // Current value is too small, go right
            curr = curr->right;
        }
    }

    // 2. Find Predecessor
    curr = root;
    while (curr != NULL) {
        if (curr->val < key) {
            // Potential predecessor found, try to find a larger one on the right
            pred = curr;
            curr = curr->right;
        } else {
            // Current value is too large, go left
            curr = curr->left;
        }
    }
}

/// Replace Every Element With The Least Greater Element On Its Right

/// Time Complexity - O(n*h) where n = size of array and h = height of BST, O(n^2) = (Worst Case - Skewed Tree, e.g. sorted array), O(nlogn) = (Best Case - Balanced Tree)
/// Space Complexity - O(n) for the BST (plus O(h) recursion stack)
TreeNode* insert(TreeNode* root, int key, int& succ) {
    if (root == NULL)
        return new TreeNode(key);

    if (key < root->val) {
        succ = root->val;               // possible successor
        root->left = insert(root->left, key, succ);
    } else {
        root->right = insert(root->right, key, succ);
    }

    return root;
}

vector<int> replaceWithLeastGreater(vector<int>& arr) {
    int n = arr.size();
    vector<int> result(n);
    TreeNode* root = NULL;

    for (int i = n - 1; i >= 0; i--) {
        int succ = -1;
        root = insert(root, arr[i], succ);
        result[i] = succ;
    }

    return result;
}

/// BST Iterator Using Stack

/// Time Complexity - O(1) amortized for next(), peek() and HasNext(), O(n) for a full traversal of n nodes
/// Space Complexity - O(h) stack where h = height of BST, O(n) = (Worst Case - Skewed Tree), O(logn) = (Best Case - Balanced Tree)
class BSTIterator {
public:
    stack<TreeNode*> st;

    BSTIterator(TreeNode* root) {
        Partial_InOrder_Traversal(root);
    }

    void Partial_InOrder_Traversal(TreeNode* root) {
        while (root != NULL) {
            st.push(root);
            root = root->left;
        }
    }

    int peek() {
        return st.top()->val;
    }

    int next() {
        TreeNode* top = st.top();
        st.pop();
        Partial_InOrder_Traversal(top->right);
        return top->val;
    }

    bool HasNext() {
        return !st.empty();
    }
};

/// BST Iterator Using Morris Traversal

/// Time Complexity - O(1) amortized for next(), O(n) for a full traversal (each edge is walked at most twice)
/// Space Complexity - O(1) (no stack, the tree is threaded temporarily)
class MorrisBSTIterator {
public:
    TreeNode* cur;

    MorrisBSTIterator(TreeNode* root) {
        cur = root;
    }

    bool HasNext() {
        return cur != NULL;
    }

    int next() {
        int result = -1;

        while (cur) {
            // Case 1: No left child
            if (cur->left == NULL) {
                result = cur->val;
                cur = cur->right;
                break;
            } else {
                // Find inorder predecessor
                TreeNode* pred = cur->left;
                while (pred->right && pred->right != cur) {
                    pred = pred->right;
                }

                // Create thread
                if (pred->right == NULL) {
                    pred->right = cur;
                    cur = cur->left;
                }
                // Remove thread and visit
                else {
                    pred->right = NULL;
                    result = cur->val;
                    cur = cur->right;
                    break;
                }
            }
        }
        return result;
    }
};

/// Merge Two BSTs Into A Sorted Array

/// Time Complexity - O(n + m) where n and m = number of nodes in the two BSTs
/// Space Complexity - O(n + m) for the output array, plus O(h1 + h2) for the two iterator stacks
vector<int> merge(TreeNode* root1, TreeNode* root2) {
    vector<int> output;

    BSTIterator obj1(root1);
    BSTIterator obj2(root2);

    while (obj1.HasNext() && obj2.HasNext()) {
        if (obj1.peek() <= obj2.peek()) {
            output.push_back(obj1.next());
        } else {
            output.push_back(obj2.next());
        }
    }

    while (obj1.HasNext()) {
        output.push_back(obj1.next());
    }
    while (obj2.HasNext()) {
        output.push_back(obj2.next());
    }

    return output;
}

/// Check If A Pair With Given Sum Exists In BST (Two Pointers With Two Iterators)

/// Time Complexity - O(n) (each node is visited at most once by each iterator)
/// Space Complexity - O(h) for the two stacks where h = height of BST, O(n) = (Worst Case - Skewed Tree), O(logn) = (Best Case - Balanced Tree)
class BST_Iterator {
public:
    stack<TreeNode*> st;
    bool isReverse;

    BST_Iterator(TreeNode* root, bool isReverse) {
        this->isReverse = isReverse;
        Push_val_In_Stack(root);
    }

    void Push_val_In_Stack(TreeNode* root) {
        while (root != NULL) {
            this->st.push(root);
            if (isReverse == true) {
                root = root->right;
            } else {
                root = root->left;
            }
        }
    }

    bool Has_Next() {
        if (st.size() == 0) {
            return false;
        }
        return true;
    }

    int next() {
        TreeNode* temp = st.top();
        st.pop();
        if (isReverse == true) {
            Push_val_In_Stack(temp->left);
        } else {
            Push_val_In_Stack(temp->right);
        }
        return temp->val;
    }
};

bool Is_Pair_Present(TreeNode* root, int target) {
    BST_Iterator Nobj(root, false);
    BST_Iterator Robj(root, true);
    int Left = Nobj.next();
    int Right= Robj.next();
    while (Left < Right) {
        if (Left + Right == target) {
            return true;
        } else if (Left + Right < target) {
            if (Nobj.Has_Next() == true) {
                Left = Nobj.next();
            } else {
                return false;
            }
        } else if (Left + Right > target) {
            if (Robj.Has_Next() == true) {
                Right = Robj.next();
            } else {
                return false;
            }
        }
    }
    return false;
}

/// Get All Traversals (Pre-Order, In-Order, Post-Order) From Single Function

/// Time Complexity - O(n) (every node is visited three times)
/// Space Complexity - O(h) stack where h = height of BST (plus O(n) for the three output arrays)
void Get_Traversal(TreeNode* root, vector<int>& pre, vector<int>& post, vector<int>& in) {
    stack<pair<TreeNode*,int>> st;
    st.push(make_pair(root, 1));
    while (st.size() != 0) {

        pair<TreeNode*,int> temp = st.top();
        if (temp.second == 1) {
            pre.push_back(temp.first->val);
            st.top().second++;
            if (temp.first->left != NULL) {
                st.push(make_pair(temp.first->left, 1));
            }

        } else if (temp.second == 2) {
            in.push_back(temp.first->val);
            st.top().second++;
            if (temp.first->right != NULL) {
                st.push(make_pair(temp.first->right, 1));
            }

        } else if (temp.second == 3) {
            post.push_back(temp.first->val);
            st.pop();
        }
    }
}

/// Flatten BST To Sorted Linked List (In-Order, Using Stack)

/// Time Complexity - O(n) (each node is pushed and popped once)
/// Space Complexity - O(h) stack where h = height of BST, O(n) = (Worst Case - Skewed Tree), O(logn) = (Best Case - Balanced Tree)
void flatten(TreeNode* root) {
    if (!root) return;

    stack<TreeNode*> st;
    TreeNode* curr = root;
    TreeNode* prev = NULL;

    // Push initial leftmost path
    while (curr) {
        st.push(curr);
        curr = curr->left;
    }

    while (!st.empty()) {
        TreeNode* node = st.top();
        st.pop();

        if (prev) {
            prev->right = node;
        }
        node->left = NULL;
        prev = node;

        // Push the right subtree's leftmost path
        TreeNode* right = node->right;
        while (right) {
            st.push(right);
            right = right->left;
        }
    }
}

/// AVL Tree Insertion

/// Time Complexity - O(n) per insertion in this code, because Height_AVL recomputes subtree heights at every level of the O(logn) path (O(logn) if the height is stored in each node)
/// Space Complexity - O(logn) recursion stack, since an AVL tree always has height O(logn)
int Height_AVL(TreeNode* root) {
    if (root == NULL) {
        return 0;
    }
    return max(Height_AVL(root->left), Height_AVL(root->right)) + 1;
}

int Balance_Factor(TreeNode* root) {
    if (root == NULL) {
        return -1;
    }
    return (Height_AVL(root->left) - Height_AVL(root->right));
}

TreeNode* Right_Rotation(TreeNode* root) {
    TreeNode* parent = root->left;
    TreeNode* temp = root->left->right;
    parent->right = root;
    root->left = temp;
    return parent;
}

TreeNode* Left_Rotation(TreeNode* root) {
    TreeNode* parent = root->right;
    TreeNode* temp = root->right->left;
    parent->left = root;
    root->right = temp;
    return parent;
}

TreeNode* insertToAVL(TreeNode* root, int val) {
    if (root == NULL) {
        return new TreeNode(val);
    }
    if (root->val < val) {
        root->right = insertToAVL(root->right, val);
    } else if (root->val > val) {
        root->left = insertToAVL(root->left, val);
    }
    int factor = Balance_Factor(root);

    // Case 1: Left-Left — balance > 1 and key went further left
    if (factor > 1 && val < root->left->val) {
        return Right_Rotation(root);
    }

    // Case 2: Right-Right — balance < -1 and key went further right
    else if (factor < -1 && val > root->right->val) {
        return Left_Rotation(root);
    }

    // Case 3: Left-Right — balance > 1 and key went right of the left child
    else if (factor > 1 && val > root->left->val) {
        root->left = Left_Rotation(root->left);
        return Right_Rotation(root);
    }

    // Case 4: Right-Left — balance < -1 and key went left of the right child
    else if (factor < -1 && val < root->right->val) {
        root->right = Right_Rotation(root->right);
        return Left_Rotation(root);
    }
    return root;
}

/// AVL Tree Deletion

/// Time Complexity - O(n) per deletion in this code, because Height_AVL recomputes subtree heights at every level of the O(logn) path (O(logn) if the height is stored in each node)
/// Space Complexity - O(logn) recursion stack, since an AVL tree always has height O(logn)
TreeNode* Find_Max_Element(TreeNode* root) {
    if (root->right != NULL) {
        return Find_Max_Element(root->right);
    }
    return root;
}

TreeNode* Delete_Node_AVL(TreeNode* root, int ele) {
    if (root == NULL) {
        return NULL;
    }
    if (ele < root->val) {
        root->left = Delete_Node_AVL(root->left, ele);
    } else if (ele > root->val) {
        root->right = Delete_Node_AVL(root->right, ele);
    } else if (root->val == ele) {
        if (root->left == NULL && root->right == NULL) {
            root = NULL;
        } else if (root->left == NULL) {
            root = root->right;
        } else if (root->right == NULL) {
            root = root->left;
        } else {
            TreeNode* temp = Find_Max_Element(root->left);
            root->val = temp->val;
            root->left = Delete_Node_AVL(root->left, temp->val);
        }
    }
    if (root == NULL) {
        return NULL;
    }
    int factor = Balance_Factor(root);

    if (factor > 1) {
        if (Balance_Factor(root->left) >= 0) {
            return Right_Rotation(root);
        } else {
            root->left = Left_Rotation(root->left);
            return Right_Rotation(root);
        }
    } else if (factor < -1) {
        if (Balance_Factor(root->right) <= 0) {
            return Left_Rotation(root);
        } else {
            root->right = Right_Rotation(root->right);
            return Left_Rotation(root);
        }
    }
    return root;
}