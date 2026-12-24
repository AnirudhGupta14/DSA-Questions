#include <bits/stdc++.h>
using namespace std;

struct Node {
    int data;
    Node* left;
    Node* right;

    Node* npx;

    Node* prev;
    Node* next;

    Node* child;

    Node(int val) : data(val), left(NULL), right(NULL), npx(NULL), prev(NULL), next(NULL), child(NULL) {}
};

void freeList(Node* head) {
    while (head != NULL) {
        Node* temp = head;
        head = head->next;
        delete temp;
    }
}

/// Binary Tree To Doubly Linked List (InOrder Traversal)

/// Time Complexity - O(n)
/// Space Complexity - O(h) recursion stack where h = height of tree, O(n) = (Worst Case - Skewed Tree), O(logn) = (Best Case - Balanced Tree)
void inorderLink(Node* curr, Node*& prev, Node*& head) {
    if (curr == nullptr) {
        return;
    }

    // 1. Convert left subtree first
    inorderLink(curr->left, prev, head);

    // 2. Link previous DLL node with curr
    if (prev == nullptr) {
        head = curr;         // leftmost node is the DLL head
    } else {
        prev->right = curr;
        curr->left = prev;
    }
    prev = curr;

    // 3. Convert right subtree
    inorderLink(curr->right, prev, head);
}

Node* bToDLL(Node* root) {
    Node* head = nullptr;
    Node* prev = nullptr;
    inorderLink(root, prev, head);
    return head;
}

/// Convert Leaf Nodes To Doubly Linked List And Remove Them From Binary Tree

/// Time Complexity - O(n)
/// Space Complexity - O(h) recursion stack where h = height of tree, O(n) = (Worst Case - Skewed Tree), O(logn) = (Best Case - Balanced Tree)
// Call with head = prev = NULL and flag = true
Node* Leaves_To_DLL(Node* root, Node*& head, Node*& prev, bool& flag) {
    if (root == NULL) return NULL;

    if (root->left == NULL && root->right == NULL) {
        if (flag) {
            flag = false;
            head = root;
        } else {
            prev->right = root;
            root->left = prev;
        }
        prev = root;
        return NULL;
    }

    root->left = Leaves_To_DLL(root->left, head, prev, flag);
    root->right = Leaves_To_DLL(root->right, head, prev, flag);
    return root;
}

/// Reverse Doubly Linked List

/// Time Complexity - O(n)
/// Space Complexity - O(1)
Node* reverseList(Node* head) {
    Node* prev = NULL;
    Node* curr = head;

    while (curr != NULL) {
        Node* next = curr->next;
        curr->next = prev;
        curr->prev = next;     
        prev = curr;
        curr = next;
    }
    return prev;
}

/// Reverse Linked List

/// Time Complexity - O(n)
/// Space Complexity - O(1)
Node* reverseList(Node* head) {
    Node* prev = NULL;
    Node* curr = head;

    while (curr != NULL) {
        Node* next = curr->next;
        curr->next = prev;
        prev = curr;
        curr = next;
    }
    return prev;
}

/// Reverse Linked List (Recursive)

/// Time Complexity - O(n)
/// Space Complexity - O(n) recursion stack
Node* reverseRecursive(Node* head) {
    if (head == NULL || head->next == NULL) return head;

    Node* newHead = reverseRecursive(head->next);

    // head->next is the tail of the reversed part, attach head after it
    head->next->next = head;
    head->next = NULL;
    return newHead;
}

/// Reverse Linked List II

/// Time Complexity - O(n)
/// Space Complexity - O(1)
Node* reverseBetween(Node* head, int left, int right) {
    Node* dummy = new Node(-1);
    dummy->next = head;

    Node* prevLeft = dummy;
    Node* curr = head;
    for (int i = 1; i < left; i++) {
        prevLeft = curr;
        curr = curr->next;
    }

    Node* prev = NULL;
    int n = right - left + 1;
    for (int i = 0; i < n; i++) {
        Node* temp = curr->next;
        curr->next = prev;
        prev = curr;
        curr = temp;
    }

    // prevLeft->next is now the tail of the reversed part
    prevLeft->next->next = curr;
    prevLeft->next = prev;

    Node* newHead = dummy->next;
    delete dummy;
    return newHead;
}

/// Reverse Nodes In K-Group

/// Time Complexity - O(n)
/// Space Complexity - O(n / k) recursion stack
Node* reverseKGroup(Node* head, int k) {
    if (head == NULL) return NULL;

    // Less than k nodes left, keep them as they are
    Node* temp = head;
    for (int i = 0; i < k; i++) {
        if (temp == NULL) return head;
        temp = temp->next;
    }

    // Reverse first k nodes
    Node* curr = head;
    Node* prev = NULL;
    Node* next = NULL;
    for (int count = 0; count < k; count++) {
        next = curr->next;
        curr->next = prev;
        prev = curr;
        curr = next;
    }

    // head is now the tail of this group
    if (next != NULL) {
        head->next = reverseKGroup(next, k);
    }
    return prev;
}

/// XOR Linked List (Forward Traversal)

/// Time Complexity - O(n)
/// Space Complexity - O(n) for the output vector, O(1) extra
Node* XOR(Node* a, Node* b) {
    return (Node*)((uintptr_t)(a) ^ (uintptr_t)(b));
}

vector<int> traverseForward(Node* head) {
    vector<int> result;
    Node* prev = NULL;
    Node* curr = head;

    while (curr != NULL) {
        result.push_back(curr->data);
        Node* next = XOR(prev, curr->npx);   // recover the real next node
        prev = curr;
        curr = next;
    }
    return result;
}

/// Linked List In Zig-Zag Fashion

/// Time Complexity - O(n)
/// Space Complexity - O(1)
void zigZag(Node* head) {
    bool shouldBeLessThan = true;
    Node* curr = head;

    while (curr != NULL && curr->next != NULL) {
        if (shouldBeLessThan) {
            if (curr->data > curr->next->data) swap(curr->data, curr->next->data);
        } else {
            if (curr->data < curr->next->data) swap(curr->data, curr->next->data);
        }
        shouldBeLessThan = !shouldBeLessThan;
        curr = curr->next;
    }
}

/// Length Of Longest Palindromic Linked List

/// Time Complexity - O(n^2)
/// Space Complexity - O(1)
int Length_Of_Palindromic_List(Node* head1, Node* head2) {
    int count = 0;
    while (head1 != NULL && head2 != NULL && head1->data == head2->data) {
        count++;
        head1 = head1->next;
        head2 = head2->next;
    }
    return count;
}

int maxPalindrome(Node* head) {
    int result = 0;
    Node* prev = NULL;

    // Reverse the list one node at a time, and expand around every node
    while (head != NULL) {
        Node* succ = head->next;
        head->next = prev;
        result = max(result, 2 * Length_Of_Palindromic_List(head, succ));
        result = max(result, 2 * Length_Of_Palindromic_List(prev, succ) + 1);
        prev = head;
        head = succ;
    }

    // Restore the list
    reverseList(prev);
    return result;
}

/// Remove Duplicates From Sorted Linked List II

/// Time Complexity - O(n)
/// Space Complexity - O(1)
Node* deleteDuplicates(Node* head) {
    Node* dummy = new Node(0);
    dummy->next = head;

    Node* prev = dummy;   // last node that is kept
    Node* curr = head;

    while (curr != NULL) {
        if (curr->next != NULL && curr->data == curr->next->data) {
            int dupValue = curr->data;
            // Skip all nodes with this value
            while (curr != NULL && curr->data == dupValue) {
                curr = curr->next;
            }
            prev->next = curr;
        } else {
            prev = curr;
            curr = curr->next;
        }
    }

    Node* newHead = dummy->next;
    delete dummy;
    return newHead;
}

/// Remove Zero Sum Consecutive Nodes From Linked List

/// Time Complexity - O(n)
/// Space Complexity - O(n) for the hash map
Node* removeZeroSumSublists(Node* head) {
    Node* dummy = new Node(0);
    dummy->next = head;

    // Pass 1: last node seen for each prefix sum
    unordered_map<int, Node*> lastNodeWithSum;
    int prefixSum = 0;
    lastNodeWithSum[0] = dummy;

    for (Node* curr = dummy->next; curr != NULL; curr = curr->next) {
        prefixSum += curr->data;
        lastNodeWithSum[prefixSum] = curr;
    }

    // Pass 2: jump to the node after the last occurrence of the same prefix sum, which skips the zero sum part
    prefixSum = 0;
    for (Node* curr = dummy; curr != NULL; curr = curr->next) {
        prefixSum += curr->data;
        curr->next = lastNodeWithSum[prefixSum]->next;
    }

    Node* newHead = dummy->next;
    delete dummy;
    return newHead;
}

/// Split Linked List Into Parts

/// Time Complexity - O(n + k)
/// Space Complexity - O(k) for the output, O(1) extra
vector<Node*> splitListToParts(Node* head, int k) {
    int n = 0;
    for (Node* curr = head; curr != NULL; curr = curr->next) {
        n++;
    }

    int baseSize = n / k;
    int extraCount = n % k;

    vector<Node*> result(k, NULL);
    Node* curr = head;

    for (int i = 0; i < k && curr != NULL; i++) {
        result[i] = curr;

        int partSize = baseSize + (i < extraCount ? 1 : 0);
        Node* partTail = curr;
        for (int step = 0; step < partSize - 1; step++) {
            partTail = partTail->next;
        }

        curr = partTail->next;
        partTail->next = NULL;
    }
    return result;
}

/// Quick Sort On Singly Linked List

/// Time Complexity - O(nlogn) average, O(n^2) worst case (already sorted list, since head is the pivot)
/// Space Complexity - O(logn) recursion stack on average, O(n) in worst case
void append(Node*& head, Node*& tail, Node* curr) {
    if (head == NULL) {
        head = tail = curr;
    } else {
        tail->next = curr;
        tail = curr;
    }
}

Node* quickSort(Node* head) {
    if (head == NULL || head->next == NULL) return head;

    // Head is the pivot
    int pivot = head->data;

    Node *lessH = NULL, *lessT = NULL;
    Node *equalH = NULL, *equalT = NULL;
    Node *greaterH = NULL, *greaterT = NULL;

    // Partition into 3 lists
    Node* curr = head;
    while (curr != NULL) {
        Node* next = curr->next;
        curr->next = NULL;

        if (curr->data < pivot) {
            append(lessH, lessT, curr);
        } else if (curr->data == pivot) {
            append(equalH, equalT, curr);
        } else {
            append(greaterH, greaterT, curr);
        }
        curr = next;
    }

    lessH = quickSort(lessH);
    greaterH = quickSort(greaterH);

    // Join: less -> equal -> greater
    Node* newHead = equalH;
    if (lessH != NULL) {
        newHead = lessH;
        Node* tail = lessH;
        while (tail->next != NULL) {
            tail = tail->next;
        }
        tail->next = equalH;
    }
    equalT->next = greaterH;
    return newHead;
}

/// Add 1 To A Number Represented As Linked List

/// Time Complexity - O(n)
/// Space Complexity - O(1)
Node* addOne(Node* head) {
    if (head == NULL) return NULL;

    head = reverseList(head);

    // Carry moves over the trailing 9s
    Node* curr = head;
    while (curr != NULL && curr->data == 9) {
        curr->data = 0;
        curr = curr->next;
    }
    if (curr != NULL) {
        curr->data++;
    }

    head = reverseList(head);

    // All digits were 9
    if (curr == NULL) {
        Node* newHead = new Node(1);
        newHead->next = head;
        return newHead;
    }
    return head;
}

/// Add 2 Numbers In Linked List Form

/// Time Complexity - O(n + m)
/// Space Complexity - O(max(n, m)) for the result list
Node* Add_Numbers(Node* head1, Node* head2) {
    Node* a = reverseList(head1);
    Node* b = reverseList(head2);

    Node* dummy = new Node(-1);
    Node* tail = dummy;
    int carry = 0;

    Node* p = a;
    Node* q = b;
    while (p != NULL || q != NULL || carry != 0) {
        int sum = carry;
        if (p != NULL) {
            sum += p->data;
            p = p->next;
        }
        if (q != NULL) {
            sum += q->data;
            q = q->next;
        }
        tail->next = new Node(sum % 10);
        tail = tail->next;
        carry = sum / 10;
    }

    // Restore the input lists
    reverseList(a);
    reverseList(b);

    Node* result = reverseList(dummy->next);
    delete dummy;
    return result;
}

/// Subtract 2 Linked List (Absolute Difference)

/// Time Complexity - O(n + m)
/// Space Complexity - O(max(n, m)) for the result list
int Length(Node* head) {
    int count = 0;
    while (head != NULL) {
        count++;
        head = head->next;
    }
    return count;
}

// Both lists are reversed (least significant digit first) and head1 >= head2
Node* Subtraction_Linked_List(Node* head1, Node* head2) {
    Node* dummy = new Node(-1);
    Node* tail = dummy;
    int borrow = 0;

    while (head1 != NULL) {
        int diff = head1->data - borrow - (head2 != NULL ? head2->data : 0);
        if (diff < 0) {
            diff += 10;
            borrow = 1;
        } else {
            borrow = 0;
        }
        tail->next = new Node(diff);
        tail = tail->next;
        head1 = head1->next;
        if (head2 != NULL) head2 = head2->next;
    }

    Node* result = dummy->next;
    delete dummy;
    return result;
}

Node* subLinkedList(Node* head1, Node* head2) {
    if (head1 == NULL && head2 == NULL) return NULL;
    if (head2 == NULL) return head1;
    if (head1 == NULL) return head2;

    // Skip leading zeros
    while (head1->next != NULL && head1->data == 0) head1 = head1->next;
    while (head2->next != NULL && head2->data == 0) head2 = head2->next;

    // Make head1 the bigger number
    int length1 = Length(head1);
    int length2 = Length(head2);
    bool needSwap = length2 > length1;
    if (length1 == length2) {
        Node* a = head1;
        Node* b = head2;
        while (a != NULL && a->data == b->data) {
            a = a->next;
            b = b->next;
        }
        if (a != NULL && a->data < b->data) needSwap = true;
    }
    if (needSwap) swap(head1, head2);

    head1 = reverseList(head1);
    head2 = reverseList(head2);
    Node* result = Subtraction_Linked_List(head1, head2);

    // Restore the input lists
    reverseList(head1);
    reverseList(head2);

    result = reverseList(result);
    while (result->next != NULL && result->data == 0) {
        Node* temp = result;
        result = result->next;
        delete temp;
    }
    return result;
}

/// Multiply 2 Linked List

/// Time Complexity - O(n * m)
/// Space Complexity - O(n + m) for the product list
const long long MOD = 1000000007;

// Multiplies a reversed number with a single digit
Node* Multiply_Linked_List(Node* curr, int digit) {
    int carry = 0;
    Node* dummy = new Node(-1);
    Node* tail = dummy;

    while (curr != NULL) {
        int temp = digit * curr->data + carry;
        carry = temp / 10;
        tail->next = new Node(temp % 10);
        tail = tail->next;
        curr = curr->next;
    }
    if (carry != 0) {
        tail->next = new Node(carry);
    }

    Node* result = dummy->next;
    delete dummy;
    return result;
}

// Adds a reversed number to the list that starts after curr
void Add_Linked_List(Node* curr, Node* head) {
    int carry = 0;
    while (head != NULL || carry != 0) {
        if (curr->next == NULL) {
            curr->next = new Node(0);
        }
        curr = curr->next;

        int sum = curr->data + carry;
        if (head != NULL) {
            sum += head->data;
            head = head->next;
        }
        curr->data = sum % 10;
        carry = sum / 10;
    }
}

long long Get_Number_From_Linked_List(Node* head) {
    long long ans = 0;
    while (head != NULL) {
        ans = (ans * 10 + head->data) % MOD;
        head = head->next;
    }
    return ans;
}

long long multiplyTwoLists(Node* head1, Node* head2) {
    if (head1 == NULL || head2 == NULL) return 0;

    Node* a = reverseList(head1);
    Node* b = reverseList(head2);

    Node* dummy = new Node(-1);
    Node* curr = dummy;

    // Each digit of b adds one shifted partial product
    for (Node* q = b; q != NULL; q = q->next) {
        Node* partial = Multiply_Linked_List(a, q->data);
        Add_Linked_List(curr, partial);
        freeList(partial);
        curr = curr->next;
    }

    // Restore the input lists
    reverseList(a);
    reverseList(b);

    Node* product = reverseList(dummy->next);
    long long ans = Get_Number_From_Linked_List(product);
    freeList(product);
    delete dummy;
    return ans;
}

/// LRU Cache

/// Time Complexity - O(1) for each get and put
/// Space Complexity - O(capacity)
class LRUCache {
public:
    class Node {
    public:
        int key, value;
        Node* prev;
        Node* next;

        Node(int k, int v) {
            key = k;
            value = v;
            prev = next = NULL;
        }
    };

    int capacity;
    unordered_map<int, Node*> mp;
    Node* head;
    Node* tail;

    LRUCache(int cap) {
        capacity = cap;

        head = new Node(0, 0);   // dummy head
        tail = new Node(0, 0);   // dummy tail
        head->next = tail;
        tail->prev = head;
    }

    ~LRUCache() {
        Node* curr = head;
        while (curr != NULL) {
            Node* next = curr->next;
            delete curr;
            curr = next;
        }
    }

    void remove(Node* node) {
        node->prev->next = node->next;
        node->next->prev = node->prev;
    }

    // Insert right after head (most recent)
    void insert(Node* node) {
        node->next = head->next;
        node->prev = head;

        head->next->prev = node;
        head->next = node;
    }

    int get(int key) {
        if (mp.find(key) == mp.end()) return -1;

        Node* node = mp[key];
        remove(node);
        insert(node);
        return node->value;
    }

    void put(int key, int value) {
        if (capacity <= 0) return;

        if (mp.find(key) != mp.end()) {
            Node* node = mp[key];
            node->value = value;
            remove(node);
            insert(node);
        } else {
            // Remove the least recent node (just before tail)
            if ((int)mp.size() >= capacity) {
                Node* lru = tail->prev;
                remove(lru);
                mp.erase(lru->key);
                delete lru;
            }

            Node* node = new Node(key, value);
            mp[key] = node;
            insert(node);
        }
    }
};
