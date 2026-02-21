#include<bits/stdc++.h>
using namespace std;

/// Binary Tree to Doubly Linked List (InOrder Traversal)

/// Space Complexity - O(n) 
/// Time Complexity - O(n)
Node* prev = NULL;
Node* head = NULL;

void convertToDLL(Node* root) 
{
    if (root == NULL) return;

    // 1. Convert left subtree
    convertToDLL(root->left);

    // 2. Process current node
    if (prev == NULL) 
    {
        head = root;  // first (leftmost) node
    } 
    else 
    {
        root->left = prev;
        prev->right = root;
    }

    prev = root;  // move prev forward

    // 3. Convert right subtree
    convertToDLL(root->right);
}


/// Convert Leaves Nodes To Doubly Linked List And Also Remove Leaf Nodes From Binary Tree

/// Space Complexity - O(n) 
/// Time Complexity - O(n)
Node* Leaves_To_DLL(Node* root, Node*& head, Node*& prev, bool& flag)
{
    if(root == NULL)
    {
        return NULL;
    }
    if(root->left == NULL && root->right == NULL)
    {
        if(flag == true)
        {
            flag = false;
            head = root;
            prev = root;
        }
        else
        {
            prev->right = root;
            prev->right->left = prev;
            prev = root;
        }
        return NULL;
    }
    root->left = Leaves_To_DLL(root->left, head, prev, flag);
    root->right = Leaves_To_DLL(root->right, head, prev, flag);
    return root;
}

/// Reverse Doubly Linked List

/// Space Complexity - O(1) 
/// Time Complexity - O(n)
Node* reverseDLL(Node* head) {

    if (head == NULL) return NULL;

    Node* curr = head;
    Node* temp = NULL;

    while (curr != NULL) 
    {
        // Swap prev and next
        temp = curr->prev;
        curr->prev = curr->next;
        curr->next = temp;

        // Move to next node (which is old prev)
        curr = curr->prev;
    }

    // After loop, temp points to previous node
    if (temp != NULL)
    {
        head = temp->prev;
    }
    
    return head;
}

/// Reverse Linked List

/// Space Complexity - O(1) 
/// Time Complexity - O(n)
Node* reverseList(Node* head) 
{
    Node* prev = NULL;
    Node* curr = head;
    Node* next = NULL;

    while (curr != NULL) 
    {
        next = curr->next;   // Store next
        curr->next = prev;   // Reverse link
        prev = curr;         // Move prev
        curr = next;         // Move curr
    }

    return prev;  // New head
}

/// Reverse Linked List 2

/// Space Complexity - O(1) 
/// Time Complexity - O(n)
Node* reverseBetween(Node* head, int left, int right)
{
    Node* dummy = new Node(-1);
    dummy->next = head;

    Node* prev_left = dummy;
    Node* curr = head;

    for(int i=1; i<left; i++)
    {
        prev_left = curr;
        curr = curr->next;
    }

    Node* prev = NULL;
    int n = right - left + 1;

    for(int i=1; i<=n; i++)
    {
        Node* temp = curr->next;
        curr->next = prev;
        prev = curr;
        curr = temp;
    }

    prev_left->next->next = curr;
    prev_left->next = prev;

    return dummy->next;
}

/// Reverse Linked List in Group of K

/// Space Complexity - O(1) 
/// Time Complexity - O(n)
Node* reverseKGroup(Node* head, int k) 
{
    if (head == NULL)
        return NULL;

    Node* curr = head;
    Node* prev = NULL;
    Node* next = NULL;
    
    int count = 0;
    
    // Check if at least k nodes exist
    Node* temp = head;
    for (int i = 0; i < k; i++) 
    {
        if (temp == NULL)
            return head;  // Less than k nodes
        temp = temp->next;
    }

    // Reverse first k nodes
    while (curr != NULL && count < k)
    {
        next = curr->next;
        curr->next = prev;
        prev = curr;
        curr = next;
        count++;
    }

    // Recursively reverse remaining list
    if (next != NULL)
        head->next = reverseKGroup(next, k);

    return prev;  // New head
}

/// Flattening Of Multi-Level Linked List

/// Space Complexity - O(n) 
/// Time Complexity - O(nlogn)
Node* merge(Node* a, Node* b) 
{
    if (!a) return b;
    if (!b) return a;

    Node* result;

    if (a->data < b->data) 
    {
        result = a;
        result->bottom = merge(a->bottom, b);
    } 
    else 
    {
        result = b;
        result->bottom = merge(a, b->bottom);
    }

    result->next = NULL;  // Important
    return result;
}

Node* flatten(Node* head) 
{
    if (!head || !head->next)
        return head;

    // Recursively flatten the right side
    head->next = flatten(head->next);

    // Merge current list with flattened right list
    head = merge(head, head->next);

    return head;
}

/// Flatten a Multilevel Doubly Linked List

/// Space Complexity - O(1) 
/// Time Complexity - O(n)
Node* Flatten_Doubly_Linked_List(Node* head)
{
    Node* curr = head;
    Node* tail = head;

    while(curr != NULL)
    {
        Node* child = curr->child;
        Node* next_node = curr->next;
        if(child != NULL)
        {
            Node* child_tail = Flatten_Doubly_Linked_List(child);
            child_tail->next = next_node;
            if(next_node != NULL)
            {
                next_node->prev = child_tail;
            }
            curr->next = child;
            curr->child = NULL;
            child->prev = curr;
            curr = child_tail;
        }
        if(curr->next == NULL)
        {
            tail = curr;
        }
        curr = curr->next;
    }
    return tail;
}

/// XOR Linked List

/// Space Complexity - O(1) 
/// Time Complexity - O(n)

// Utility function to XOR two node pointers
Node* XOR(Node* a, Node* b) 
{
    return (Node*)((uintptr_t)(a) ^ (uintptr_t)(b));
}

// Insert at beginning
void insert(Node*& head, int data) 
{
    Node* newNode = new Node(data);

    newNode->npx = head;  // Since prev is NULL

    if (head != NULL) {
        // Update old head's npx
        head->npx = XOR(newNode, head->npx);
    }

    head = newNode;
}

// Print list
void printList(Node* head) 
{
    Node* curr = head;
    Node* prev = NULL;
    Node* next;

    while (curr != NULL) 
    {
        cout << curr->data << " ";

        next = XOR(prev, curr->npx);

        prev = curr;
        curr = next;
    }
    cout << endl;
}

/// Linked List in Zig-Zag fashion

/// Space Complexity - O(n * m) 
/// Time Complexity - O(n * m)
void zigZagList(Node* head) 
{
    if (!head || !head->next) return;

    bool flag = true;  // true means "<" expected

    Node* curr = head;

    while (curr->next != NULL) 
    {
        if (flag) 
        {
            // Expect curr < next
            if (curr->data > curr->next->data) 
            {
                swap(curr->data, curr->next->data);
            }
        } 
        else 
        {
            // Expect curr > next
            if (curr->data < curr->next->data) 
            {
                swap(curr->data, curr->next->data);
            }
        }

        curr = curr->next;
        flag = !flag;  // Toggle condition
    }
}

/// Length Of Longest Palindromic Linked List

/// Space Complexity - O(1) 
/// Time Complexity - O(n^2)
int Length_Of_Palindromic_List(Node* head1, Node* head2)
{
    int count = 0;
    while(head1 != NULL && head2 != NULL)
    {
        if(head1->data == head2->data)
        {
            count++;
        }
        else
        {
            break;
        }
        head1 = head1->next;
        head2 = head2->next;
    }
    return count;
}

int maxPalindrome(Node* head)
{
    int result = 0;
    Node* prev = NULL;
    while(head != NULL)
    {
        Node* succ = head->next;
        head->next = prev;
        result = max(result, 2 * Length_Of_Palindromic_List(head, succ));
        result = max(result, 2 * Length_Of_Palindromic_List(prev, succ) + 1);
        prev = head;
        head = succ;
    }
    return result;
}

/// Remove Duplicates From Linked List 2

/// Space Complexity - O(n) 
/// Time Complexity - O(n)
ListNode* deleteDuplicates(ListNode* head) 
{
    if (!head) return head;

    ListNode* dummy = new ListNode(0);
    dummy->next = head;

    ListNode* prev = dummy;
    ListNode* curr = head;

    while (curr) 
    {
        // If duplicate sequence found
        if (curr->next && curr->val == curr->next->val)
        {

            int duplicateValue = curr->val;

            // Skip all nodes with same value
            while (curr && curr->val == duplicateValue) 
            {
                curr = curr->next;
            }

            // Connect prev to next distinct node
            prev->next = curr;
        }
        else 
        {
            prev = curr;
            curr = curr->next;
        }
    }

    return dummy->next;
}

/// Remove Zero Sum Consecutive Nodes from Linked List

/// Space Complexity - O(n) 
/// Time Complexity - O(n)
ListNode* removeZeroSumSublists(ListNode* head) 
{
    // Dummy node to handle edge case (when head gets removed)
    ListNode* dummy = new ListNode(0);
    dummy->next = head;

    unordered_map<int, ListNode*> mp;
    int prefixSum = 0;

    ListNode* curr = dummy;

    while (curr != NULL) 
    {
        prefixSum += curr->val;

        if (mp.find(prefixSum) != mp.end()) 
        {
            // Found same prefix sum → zero sum sublist exists
            ListNode* prev = mp[prefixSum];
            ListNode* temp = prev->next;

            int tempSum = prefixSum;

            // Remove intermediate prefix sums from map
            while (temp != curr) 
            {
                tempSum += temp->val;
                mp.erase(tempSum);
                temp = temp->next;
            }

            // Skip zero-sum nodes
            prev->next = curr->next;
        } 
        else 
        {
            mp[prefixSum] = curr;
        }

        curr = curr->next;
    }

    return dummy->next;
}

/// Split LinkedList into Parts

/// Space Complexity - O(n) 
/// Time Complexity - O(n^2)
vector<ListNode*> splitListToParts(ListNode* head, int k) 
{
    vector<ListNode*> result(k, NULL);
    
    // Step 1: Count total nodes
    int n = 0;
    ListNode* temp = head;
    while (temp) 
    {
        n++;
        temp = temp->next;
    }
    
    int baseSize = n / k;
    int extra = n % k;
    
    ListNode* curr = head;
    
    for (int i = 0; i < k && curr != NULL; i++) 
    {
        result[i] = curr;
        
        int partSize = baseSize + (extra > 0 ? 1 : 0);
        if (extra > 0) extra--;
        
        // Move to end of this part
        for (int j = 1; j < partSize; j++) 
        {
            curr = curr->next;
        }
        
        // Break the list
        ListNode* nextPart = curr->next;
        curr->next = NULL;
        curr = nextPart;
    }
    
    return result;
}

/// Quick Sort On Singly Linked List

/// Space Complexity - O(n) 
/// Time Complexity - O(nlogn)
void append(Node*& head, Node*& tail, Node* curr) 
{
    if (!head) 
    {
        head = tail = curr;
    } 
    else 
    {
        tail->next = curr;
        tail = curr;
    }
}

Node* quickSort(Node* head) 
{
    if (!head || !head->next)
        return head;

    // Choose pivot as head
    int pivot = head->data;

    Node *lessH = NULL, *lessT = NULL;
    Node *equalH = NULL, *equalT = NULL;
    Node *greaterH = NULL, *greaterT = NULL;

    Node* curr = head;

    // Partition into 3 lists
    while (curr) 
    {
        Node* next = curr->next;
        curr->next = NULL;

        if (curr->data < pivot)
            append(lessH, lessT, curr);
        else if (curr->data == pivot)
            append(equalH, equalT, curr);
        else
            append(greaterH, greaterT, curr);

        curr = next;
    }

    // Recursively sort less and greater
    lessH = quickSort(lessH);
    greaterH = quickSort(greaterH);

    // Join lists: less -> equal -> greater
    Node* newHead = NULL;
    Node* tail = NULL;

    if (lessH) {
        newHead = lessH;
        tail = lessH;
        while (tail->next)
            tail = tail->next;
        tail->next = equalH;
    } else {
        newHead = equalH;
    }

    if (greaterH) 
    {
        equalT->next = greaterH;
    }

    return newHead;
}    

/// Add 1 to a number represented as linked list

/// Space Complexity - O(1) 
/// Time Complexity - O(n)
Node* addOne(Node*& head)
{
    if(head == NULL)
    {
        return head;
    }
    head = Reverse_Linked_List(head);
    if(head->data != 9)
    {
        head->data = head->data + 1;
        return Reverse_Linked_List(head);
    }
    else
    {
        Node* new_head = head;
        while(head != NULL && head->data == 9)
        {
            head->data = 0;
            head = head->next;
        }
        if(head != NULL)
        {
            head->data = head->data + 1;
        }
        Node* ans = Reverse_Linked_List(new_head);
        if(head == NULL)
        {
            Node* temp = new Node(1);
            temp->next = ans;
            return temp;
        }
        return ans;
    }
}

/// Add 2 Number In Linked List Form

/// Space Complexity - O(n + m) 
/// Time Complexity - O(n + m)
Node* Add_Numbers(Node* head1, Node* head2)
{
    Node* res = new Node(-1);
    Node* ans = res;
	head1 = Reverse_Linked_List(head1);
	head2 = Reverse_Linked_List(head2);
	int carry = 0;
	while(head1 != NULL && head2 != NULL)
	{
	    int sum = head1->data + head2->data + carry;
	    carry = sum / 10;
	    sum = sum % 10;
	    Node* temp = new Node(sum);

	    res->next = temp;
	    res = temp;

	    head1 = head1->next;
	    head2 = head2->next;
	}
	while(head1 != NULL)
    {
        int sum = head1->data + carry;
	    carry = sum / 10;
	    sum = sum % 10;
	    Node* temp = new Node(sum);

	    res->next = temp;
	    res = temp;

	    head1 = head1->next;
    }
    while(head2 != NULL)
    {
        int sum = head2->data + carry;
	    carry = sum / 10;
	    sum = sum % 10;
	    Node* temp = new Node(sum);

	    res->next = temp;
	    res = temp;

	    head2 = head2->next;
    }
    if(carry != 0)
    {
        Node* temp = new Node(carry);
        res->next = temp;
	    res = temp;
    }
	return Reverse_Linked_List(ans->next);
}


/// Subtract 2 Linked List

/// Space Complexity - O(max(n,m)) 
/// Time Complexity - O(max(n,m))
Node* Subtraction_Linked_List(Node* head1, Node* head2)
{
    Node* dummy = new Node(-1);
    Node* prev = dummy;
    int borrow = 0;
    while(head1 != NULL && head2 != NULL)
    {
        int diff = (head1->data - head2->data) + borrow;
        if(diff < 0)
        {
            diff = diff + 10;
            borrow = -1;
        }
        else
        {
            borrow = 0;
        }
        prev->next = new Node(diff);
        head1 = head1->next;
        head2 = head2->next;
        prev = prev->next;
    }
    if(head1 != NULL)
    {
        if(borrow == -1)
        {
            head1->data = head1->data + borrow;
        }
        prev->next = head1;
    }
    return dummy->next;
}

int Length(Node* head)
{
    int count = 0;
    while(head != NULL)
    {
        count++;
        head = head->next;
    }
    return count;
}

Node* subLinkedList(Node* head1, Node* head2)
{
    if(head1 == NULL && head2 == NULL)
    {
        return NULL;
    }
    else if(head2 == NULL)
    {
        return head1;
    }
    else if(head1 == NULL)
    {
        head2->data = head2->data * (-1);
        return head2;
    }
    int length1 = Length(head1);
    int length2 = Length(head2);
    if(length2 > length1)
    {
        swap(head1, head2);
    }
    head1 = Reverse_Linked_List(head1);
    head2 = Reverse_Linked_List(head2);
    Node* res = Subtraction_Linked_List(head1, head2);
    res = Reverse_Linked_List(res);
    while(res != NULL && res->data == 0)
    {
        res = res->next;
    }
    if(res == NULL)
    {
        return new Node(0);
    }
    return res;
}

/// Multiply 2 Linked List

/// Space Complexity - O(max(n, m)) 
/// Time Complexity - O(n * m)
Node* Multiply_Linked_List(Node* curr, int digit)
{
    int carry = 0;
    Node* dummy = new Node(-1);
    Node* prev = dummy;
    while(curr != NULL)
    {
        int temp = (digit * curr->data + carry);
        carry = temp / 10;
        prev->next = new Node(temp % 10);
        curr = curr->next;
        prev = prev->next;
    }
    if(carry != 0)
    {
        prev->next = new Node(carry);
    }
    return dummy->next;
}

void Add_Linked_List(Node* curr, Node* head)
{
	int carry = 0;
	while(curr->next != NULL && head != NULL)
	{
	    int sum = curr->next->data + head->data + carry;
	    carry = sum / 10;
	    sum = sum % 10;
	    curr->next->data = sum;
	    curr = curr->next;
	    head = head->next;
	}
	while(head != NULL)
    {
        int sum = head->data + carry;
	    carry = sum / 10;
	    sum = sum % 10;
	    curr->next = new Node(sum);
	    curr = curr->next;
	    head = head->next;
    }
    if(carry != 0)
    {
	    curr->next = new Node(carry);
	    curr = curr->next;
    }
}

int Get_Number_From_Linked_List(Node* head)
{
    int ans = 0;
    while(head != NULL)
    {
        ans = ans * 10 + head->data;
        head = head->next;
    }
    return ans;
}

int multiplyTwoLists(Node* head1, Node* head2)
{
    head1 = Reverse_Linked_List(head1);
    head2 = Reverse_Linked_List(head2);
    Node* dummy = new Node(-1);
    Node* curr = dummy;
    while(head2 != NULL)
    {
        Node* temp = Multiply_Linked_List(head1, head2->data);
        Add_Linked_List(curr, temp);
        curr = curr->next;
        head2 = head2->next;
    }
    dummy = Reverse_Linked_List(dummy->next);
    return Get_Number_From_Linked_List(dummy);
}

/// LRU Cache

/// Space Complexity - O(n) 
/// Time Complexity - O(n)
class LRUCache 
{

    public:
    
    class Node 
    {
        public:
        int key, value;
        Node* prev;
        Node* next;
        
        Node(int k, int v) 
        {
            key = k;
            value = v;
            prev = next = NULL;
        }
    };
    
    int capacity;
    unordered_map<int, Node*> mp;
    Node* head;
    Node* tail;
    
    LRUCache(int cap) 
    {
        capacity = cap;
        
        head = new Node(0, 0);  // dummy head
        tail = new Node(0, 0);  // dummy tail
        
        head->next = tail;
        tail->prev = head;
    }
    
    // Remove node from list
    void remove(Node* node) 
    {
        node->prev->next = node->next;
        node->next->prev = node->prev;
    }
    
    // Insert node right after head (most recent)
    void insert(Node* node) 
    {
        node->next = head->next;
        node->prev = head;
        
        head->next->prev = node;
        head->next = node;
    }
    
    int get(int key) 
    {
        if (mp.find(key) == mp.end())
        {
            return -1;
        }
        
        Node* node = mp[key];
        
        remove(node);   // move to front
        insert(node);
        
        return node->value;
    }
    
    void put(int key, int value)
    {
        
        if (mp.find(key) != mp.end()) 
        {
            // Update existing
            Node* node = mp[key];
            node->value = value;
            
            remove(node);
            insert(node);
        } 
        else 
        {
            // New key
            if (mp.size() == capacity) 
            {
                // Remove least recent (before tail)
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