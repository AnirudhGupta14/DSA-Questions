#include<bits/stdc++.h>
using namespace std;

/// Get Path From Source To Destination (DFS & Undirected)

/// Space Complexity - O(V + E) 
/// Time Complexity - O(V + E)
bool dfs(int current, int destination, vector<vector<int>> &graph, vector<bool> &visited, vector<int> &path) 
{
    visited[current] = true;       // mark current node as visited
    path.push_back(current);       // add current node to path

    if (current == destination) 
    {
        return true;               // destination found
    }

    // Explore all neighbors
    for (int neighbor : graph[current]) 
    {
        if (!visited[neighbor]) {
            if (dfs(neighbor, destination, graph, visited, path)) 
            {
                return true;       // path found via this neighbor
            }
        }
    }

    path.pop_back();               // backtrack if no path found from this node
    return false;
}

/// Get Path From Source To Destination (BFS & Undirected)

/// Space Complexity - O(V + E)
/// Time Complexity - O(V + E)
vector<int> bfs(int source, int destination, vector<vector<int>> &graph, int n) 
{
    vector<bool> visited(n + 1, false);
    vector<int> parent(n + 1, -1); // to reconstruct the path

    queue<int> q;
    q.push(source);
    visited[source] = true;

    // Standard BFS loop
    while (!q.empty()) 
    {
        int current = q.front();
        q.pop();

        if (current == destination) 
        {
            break; // destination reached
        }

        for (int neighbor : graph[current]) 
        {
            if (!visited[neighbor]) 
            {
                visited[neighbor] = true;
                parent[neighbor] = current; // store how we reached this node
                q.push(neighbor);
            }
        }
    }

    // Reconstruct path from source to destination
    vector<int> path;
    if (!visited[destination]) 
    {
        return path; // empty path, destination not reachable
    }

    for (int v = destination; v != -1; v = parent[v]) 
    {
        path.push_back(v);
    }
    reverse(path.begin(), path.end()); // reverse to get source -> destination
    return path;
}

/// All Paths From Source to Target (DFS & Directed & Acyclic)

/// Space Complexity - O(P × L + V + E) 
/// Time Complexity - O(P × L) P = number of paths from source to target, L = average path length
void dfsAllPaths(int current, int destination, vector<vector<int>> &graph, vector<bool> &visited, vector<int> &path, vector<vector<int>> &allPaths) 
{
    visited[current] = true;
    path.push_back(current);

    if (current == destination) 
    {
        allPaths.push_back(path); // store a copy of the current path
    } 
    else 
    {
        for (int neighbor : graph[current]) 
        {
            if (!visited[neighbor]) 
            {
                dfsAllPaths(neighbor, destination, graph, visited, path, allPaths);
            }
        }
    }

    path.pop_back();       // backtrack
    visited[current] = false; // mark as unvisited for other paths
}

/// All Paths From Source to Target (BFS & Directed & Acyclic)

/// Space Complexity - O(P × L + V + E) 
/// Time Complexity - O(P × L) P = number of paths from source to target, L = average path length
vector<vector<int>> allPathsBFS(int source, int target, vector<vector<int>> &graph) 
{
    vector<vector<int>> result;
    queue<vector<int>> q;
    q.push({source}); // start with a path containing only the source

    while (!q.empty()) 
    {
        vector<int> path = q.front();
        q.pop();
        int lastNode = path.back();

        if (lastNode == target) 
        {
            result.push_back(path); // path completed
        } 
        else 
        {
            for (int neighbor : graph[lastNode]) 
            {
                vector<int> newPath = path; // copy current path
                newPath.push_back(neighbor); // extend path
                q.push(newPath);
            }
        }
    }

    return result;
}

/// All Paths From Source to Target (DFS & Directed & Cyclic)

/// Space Complexity - O(P × L + V + E) 
/// Time Complexity - O(P × L) P = number of paths from source to target, L = average path length
void dfsAllPaths(int current, int target, vector<vector<int>> &graph, vector<int> &path, vector<vector<int>> &allPaths, unordered_set<int> &onPath) 
{
    path.push_back(current);
    onPath.insert(current);

    if (current == target) 
    {
        allPaths.push_back(path); // store the path
    } 
    else 
    {
        for (int neighbor : graph[current]) 
        {
            if (onPath.find(neighbor) == onPath.end())  // avoid cycles in current path
            { 
                dfsAllPaths(neighbor, target, graph, path, allPaths, onPath);
            }
        }
    }

    path.pop_back();           // backtrack
    onPath.erase(current);     // unmark node for other paths
}


/// All Paths From Source to Target (BFS & Directed & Cyclic)

/// Space Complexity - O(P × L + V + E) 
/// Time Complexity - O(P × L) P = number of paths from source to target, L = average path length
vector<vector<int>> allPathsBFS(int source, int target, vector<vector<int>> &graph) 
{
    vector<vector<int>> result;
    queue<vector<int>> q;
    q.push({source}); // start with a path containing source

    while (!q.empty()) 
    {
        vector<int> path = q.front();
        q.pop();
        int lastNode = path.back();

        if (lastNode == target) 
        {
            result.push_back(path); // path completed
        } 
        else 
        {
            for (int neighbor : graph[lastNode]) 
            {
                // avoid cycles in the current path
                if (find(path.begin(), path.end(), neighbor) == path.end()) 
                {
                    vector<int> newPath = path; // copy current path
                    newPath.push_back(neighbor);
                    q.push(newPath);
                }
            }
        }
    }

    return result;
}

/// Cycle Detection (DFS & Undirected)

/// Space Complexity - O(E + V) 
/// Time Complexity - O(E + V)
bool dfsCycle(int node, int parent, vector<vector<int>> &graph, vector<bool> &visited) 
{
    visited[node] = true;

    for (int neighbor : graph[node]) 
    {
        if (!visited[neighbor]) 
        {
            if (dfsCycle(neighbor, node, graph, visited)) 
            {
                return true; // cycle detected in recursion
            }
        } 
        else if (neighbor != parent) 
        {
            // visited and not parent → cycle detected
            return true;
        }
    }

    return false;
}

bool hasCycleDFS(int n, vector<vector<int>> &graph) 
{
    vector<bool> visited(n + 1, false); // 1-indexed

    for (int i = 1; i <= n; i++) 
    {
        if (!visited[i]) 
        {
            if (dfsCycle(i, -1, graph, visited)) 
            {
                return true;
            }
        }
    }

    return false;
}

/// Cycle Detection (BFS & Undirected)

/// Space Complexity - O(E + V) 
/// Time Complexity - O(E + V)
bool isCyclicBFS(int start, vector<vector<int>> &graph, vector<bool> &visited) 
{
    queue<pair<int, int>> q; // {currentNode, parentNode}
    q.push({start, -1});
    visited[start] = true;

    while (!q.empty()) 
    {
        int node = q.front().first;
        int parent = q.front().second;
        q.pop();

        for (int neighbor : graph[node]) 
        {
            if (!visited[neighbor]) 
            {
                visited[neighbor] = true;
                q.push({neighbor, node});
            } 
            else if (neighbor != parent) 
            {
                // visited and not parent → cycle detected
                return true;
            }
        }
    }

    return false;
}

bool hasCycleBFS(int n, vector<vector<int>> &graph) 
{
    vector<bool> visited(n + 1, false); // 1-indexed graph

    for (int i = 1; i <= n; i++) 
    {
        if (!visited[i])
        {
            if (isCyclicBFS(i, graph, visited)) 
            {
                return true;
            }
        }
    }

    return false;
}

/// Cycle Detection (DFS & Directed)

/// Space Complexity - O(E + V)
/// Time Complexity - O(E + V)
bool dfsCycleDirected(int node, vector<vector<int>> &graph, vector<bool> &visited, vector<bool> &recStack) 
{
    visited[node] = true;
    recStack[node] = true;

    for (int neighbor : graph[node]) 
    {
        if (!visited[neighbor]) 
        {
            if (dfsCycleDirected(neighbor, graph, visited, recStack)) 
            {
                return true;
            }
        } 
        else if (recStack[neighbor]) 
        {
            // back edge found → cycle
            return true;
        }
    }

    recStack[node] = false; // remove node from recursion stack
    return false;
}

bool hasCycleDFSDirected(int n, vector<vector<int>> &graph) 
{
    vector<bool> visited(n + 1, false);
    vector<bool> recStack(n + 1, false);

    for (int i = 1; i <= n; i++) 
    {
        if (!visited[i]) 
        {
            if (dfsCycleDirected(i, graph, visited, recStack)) 
            {
                return true;
            }
        }
    }

    return false;
}

/// Cycle Detection (BFS & Directed)

/// Space Complexity - O(E + V) 
/// Time Complexity - O(E + V)
bool hasCycleBFSDirected(int n, vector<vector<int>> &graph) 
{
    vector<int> indegree(n + 1, 0);

    // Compute indegree for each node
    for (int u = 1; u <= n; u++) 
    {
        for (int v : graph[u]) 
        {
            indegree[v]++;
        }
    }

    queue<int> q;
    // Push nodes with indegree 0
    for (int i = 1; i <= n; i++) 
    {
        if (indegree[i] == 0) q.push(i);
    }

    int processed = 0;

    while (!q.empty()) 
    {
        int node = q.front();
        q.pop();
        processed++;

        for (int neighbor : graph[node]) 
        {
            indegree[neighbor]--;
            if (indegree[neighbor] == 0) 
            {
                q.push(neighbor);
            }
        }
    }

    // If processed nodes < n, there is a cycle
    return (processed < n);
}

/// Topological sort (Kahn's Algorithm) (BFS)

/// Space Complexity - O(E + V) (V = Number of vertices (recursive stack)) 
/// Time Complexity - O(E + V)
vector<int> kahnTopologicalSort(int n, vector<vector<int>> &graph) 
{
    vector<int> indegree(n + 1, 0);
    vector<int> topoOrder;

    // Compute indegree
    for (int u = 1; u <= n; u++) 
    {
        for (int v : graph[u]) 
        {
            indegree[v]++;
        }
    }

    queue<int> q;
    for (int i = 1; i <= n; i++) 
    {
        if (indegree[i] == 0) q.push(i);
    }

    while (!q.empty()) 
    {
        int node = q.front();
        q.pop();
        topoOrder.push_back(node);

        for (int neighbor : graph[node]) 
        {
            indegree[neighbor]--;
            if (indegree[neighbor] == 0) 
            {
                q.push(neighbor);
            }
        }
    }

    // If topoOrder size < n → graph has a cycle
    if (topoOrder.size() < n) 
    {
        cout << "Graph contains a cycle, topological sort not possible\n";
        return {};
    }

    return topoOrder;
}

/// Topological Sorting (DFS)

/// Space Complexity - O(E + V)
/// Time Complexity - O(E + V)
void dfs(int node, vector<vector<int>>& adj, vector<bool>& visited, stack<int>& st) 
{
    visited[node] = true;

    for (int neighbor : adj[node]) 
    {
        if (!visited[neighbor]) 
        {
            dfs(neighbor, adj, visited, st);
        }
    }

    st.push(node); // push after visiting all neighbors
}

vector<int> topoSort(int V, vector<vector<int>>& adj) 
{
    vector<bool> visited(V, false);
    stack<int> st;

    for (int i = 0; i < V; i++) 
    {
        if (!visited[i]) 
        {
            dfs(i, adj, visited, st);
        }
    }

    vector<int> result;
    while (!st.empty()) 
    {
        result.push_back(st.top());
        st.pop();
    }

    return result;
}

/// Alien Dictionary

/// Space Complexity - O(V) (V = Number of vertices (recursive stack)) 
/// Time Complexity - O(E + V + n * maxlen)
string alienOrder(vector<string>& words) 
{
    unordered_map<char, vector<char>> graph;
    unordered_map<char, int> indegree;

    // Initialize indegree for all characters
    for (auto& word : words) {
        for (char c : word) {
            indegree[c] = 0;
        }
    }

    // Build graph
    for (int i = 0; i < words.size() - 1; i++) {
        string w1 = words[i];
        string w2 = words[i + 1];

        // Invalid prefix case
        if (w1.size() > w2.size() && w1.substr(0, w2.size()) == w2)
            return "";

        int len = min(w1.size(), w2.size());
        for (int j = 0; j < len; j++) {
            if (w1[j] != w2[j]) {
                graph[w1[j]].push_back(w2[j]);
                indegree[w2[j]]++;
                break;
            }
        }
    }

    // Perform Topological Sort
    return topoSort(graph, indegree);
}

/// Maximum Employees to Be Invited to a Meeting

/// Space Complexity - O(n) 
/// Time Complexity - O(n)
int maximumInvitations(vector<int>& favorite) 
{
    int n = favorite.size();

    vector<int> indegree(n, 0);
    vector<int> depth(n, 1);   // longest chain length ending at node

    // Step 1: Calculate indegrees
    for (int i = 0; i < n; i++) 
    {
        indegree[favorite[i]]++;
    }

    // Step 2: Topological trimming (remove non-cycle nodes)
    queue<int> q;
    for (int i = 0; i < n; i++) 
    {
        if (indegree[i] == 0) 
        {
            q.push(i);
        }
    }

    while (!q.empty()) 
    {
        int node = q.front();
        q.pop();

        int next = favorite[node];
        depth[next] = max(depth[next], depth[node] + 1);

        if (--indegree[next] == 0) 
        {
            q.push(next);
        }
    }

    // Step 3: Process cycles
    vector<bool> visited(n, false);
    int maxCycle = 0;
    int twoCycleSum = 0;

    for (int i = 0; i < n; i++) {
        if (indegree[i] > 0 && !visited[i]) 
        {
            int curr = i;
            int cycleLen = 0;

            // Count cycle length
            while (!visited[curr]) 
            {
                visited[curr] = true;
                curr = favorite[curr];
                cycleLen++;
            }

            // Case 1: Cycle length >= 3
            if (cycleLen >= 3) 
            {
                maxCycle = max(maxCycle, cycleLen);
            }
            // Case 2: Cycle length == 2
            else if (cycleLen == 2) 
            {
                int a = i;
                int b = favorite[i];
                twoCycleSum += depth[a] + depth[b];
            }
        }
    }

    // Final answer
    return max(maxCycle, twoCycleSum);
}

/// Validate Binary Tree Nodes

/// Space Complexity - O(V) (V = Number of vertices (recursive stack)) 
/// Time Complexity - O(E + V)
bool validateBinaryTreeNodes(int n, vector<int>& leftChild, vector<int>& rightChild) 
{

    vector<int> indegree(n, 0);

    // Step 1: Calculate indegree of each node
    for (int i = 0; i < n; i++) 
    {
        if (leftChild[i] != -1) 
        {
            indegree[leftChild[i]]++;
            if (indegree[leftChild[i]] > 1)
            {
                return false;
            } 
        }
        if (rightChild[i] != -1) 
        {
            indegree[rightChild[i]]++;
            if (indegree[rightChild[i]] > 1) 
            {
                return false;
            }
        }
    }

    // Step 2: Find the root
    int root = -1;
    for (int i = 0; i < n; i++) 
    {
        if (indegree[i] == 0) 
        {
            if (root != -1) 
            {
                return false; // more than one root
            }
            root = i;
        }
    }

    if (root == -1) 
    {
        return false; // no root (cycle)
    }

    // Step 3: BFS to check connectivity and cycles
    vector<bool> visited(n, false);
    queue<int> q;
    q.push(root);
    visited[root] = true;
    int count = 0;

    while (!q.empty()) 
    {
        int node = q.front();
        q.pop();
        count++;

        if (leftChild[node] != -1) 
        {
            if (visited[leftChild[node]]) 
            {
                return false;
            }
            visited[leftChild[node]] = true;
            q.push(leftChild[node]);
        }

        if (rightChild[node] != -1) 
        {
            if (visited[rightChild[node]]) 
            {
                return false;
            }
            visited[rightChild[node]] = true;
            q.push(rightChild[node]);
        }
    }

    // Step 4: All nodes must be visited
    return count == n;
}

/// Largest Color Value in a Directed Graph

/// Space Complexity - O(n * 26)
/// Time Complexity - O(n + 26 * m)
int largestPathValue(string colors, vector<vector<int>>& edges) 
{
    int n = colors.size();

    // Build graph and indegree
    vector<vector<int>> adj(n);
    vector<int> indegree(n, 0);

    for (auto& e : edges) 
    {
        adj[e[0]].push_back(e[1]);
        indegree[e[1]]++;
    }

    // dp[u][c] = max count of color c on any path ending at u
    vector<vector<int>> dp(n, vector<int>(26, 0));

    queue<int> q;
    for (int i = 0; i < n; i++) 
    {
        if (indegree[i] == 0) 
        {
            q.push(i);
        }
    }

    int processed = 0;
    int answer = 0;

    while (!q.empty()) 
    {
        int u = q.front();
        q.pop();
        processed++;

        int colorIndex = colors[u] - 'a';
        dp[u][colorIndex]++;

        // Update global answer
        answer = max(answer, dp[u][colorIndex]);

        for (int v : adj[u]) 
        {
            for (int c = 0; c < 26; c++) 
            {
                dp[v][c] = max(dp[v][c], dp[u][c]);
            }

            indegree[v]--;
            if (indegree[v] == 0) 
            {
                q.push(v);
            }
        }
    }

    // If not all nodes processed → cycle exists
    if (processed != n) 
    {
        return -1;
    }

    return answer;
}

/// Shortest Bridge Distance Between Two Islands

/// Space Complexity - O(n^2)
/// Time Complexity - O(n^2)
int n;
vector<vector<int>> directions{{1,0},{-1,0},{0,1},{0,-1}};

void dfs(int r, int c, vector<vector<int>>& grid, queue<pair<int,int>>& q) 
{
    if (r < 0 || c < 0 || r >= n || c >= n || grid[r][c] != 1)
        return;

    grid[r][c] = -1;          // mark first island
    q.push({r, c});           // add to BFS queue

    for (auto& d : directions) 
    {
        dfs(r + d[0], c + d[1], grid, q);
    }
}

int shortestBridge(vector<vector<int>>& grid) 
{
    n = grid.size();
    queue<pair<int,int>> q;

    // Step 1: Find first island and mark it
    bool found = false;
    for (int i = 0; i < n && !found; i++) 
    {
        for (int j = 0; j < n && !found; j++) 
        {
            if (grid[i][j] == 1) 
            {
                dfs(i, j, grid, q);
                found = true;
            }
        }
    }

    // Step 2: BFS to reach second island
    int steps = 0;
    while (!q.empty()) 
    {
        int size = q.size();
        while (size--) {
            auto [r, c] = q.front();
            q.pop();

            for (auto& d : directions) 
            {
                int nr = r + d[0];
                int nc = c + d[1];

                if (nr < 0 || nc < 0 || nr >= n || nc >= n)
                    continue;

                if (grid[nr][nc] == 1)
                    return steps;   // reached second island

                if (grid[nr][nc] == 0) 
                {
                    grid[nr][nc] = -1;
                    q.push({nr, nc});
                }
            }
        }
        steps++;
    }
    return -1;
}

/// Find Minimum Diameter After Merging Two Trees

/// Space Complexity - O(E + V)
/// Time Complexity - O(E + V)
pair<int, int> bfs(int start, vector<vector<int>>& adj) 
{
    int n = adj.size();
    vector<int> dist(n, -1);
    queue<int> q;

    q.push(start);
    dist[start] = 0;

    int farNode = start;

    while (!q.empty()) 
    {
        int u = q.front();
        q.pop();

        for (int v : adj[u]) 
        {
            if (dist[v] == -1) 
            {
                dist[v] = dist[u] + 1;
                q.push(v);
                farNode = v;
            }
        }
    }

    return {farNode, dist[farNode]};
}

// Find diameter of a tree
int getDiameter(vector<vector<int>>& adj) 
{
    // First BFS
    auto [node1, _] = bfs(0, adj);
    // Second BFS
    auto [node2, diameter] = bfs(node1, adj);
    return diameter;
}

int minimumDiameterAfterMerge(vector<vector<int>>& edges1, vector<vector<int>>& edges2) 
{
    int n1 = edges1.size() + 1;
    int n2 = edges2.size() + 1;

    vector<vector<int>> adj1(n1), adj2(n2);

    // Build Tree 1
    for (auto& e : edges1) 
    {
        adj1[e[0]].push_back(e[1]);
        adj1[e[1]].push_back(e[0]);
    }

    // Build Tree 2
    for (auto& e : edges2) 
    {
        adj2[e[0]].push_back(e[1]);
        adj2[e[1]].push_back(e[0]);
    }

    int d1 = getDiameter(adj1);
    int d2 = getDiameter(adj2);

    int r1 = (d1 + 1) / 2;
    int r2 = (d2 + 1) / 2;

    return max({d1, d2, r1 + r2 + 1});
}

/// Maximum Path Quality of a Graph

/// Space Complexity - O(edges + nodes) 
/// Time Complexity - O(nodes ^ (maxTime / minTravelTime)) 
int result = 0;

void maximalPathQuality_DFS(vector<int>& values, vector<vector<pair<int,int>>>& adj, int node, int timeLeft, vector<int>& visited, int currentQuality) 
{
    // If visiting first time, add node value
    if (visited[node] == 0)
        currentQuality += values[node];

    // If back to start, update result
    if (node == 0)
        result = max(result, currentQuality);

    visited[node]++;

    // Explore neighbors
    for (auto& neighbor : adj[node]) {
        int nextNode = neighbor.first;
        int travelTime = neighbor.second;

        if (timeLeft - travelTime >= 0)
            maximalPathQuality_DFS(values, adj, nextNode, timeLeft - travelTime, visited, currentQuality);
    }

    visited[node]--;
}

int maximalPathQuality(vector<int>& values, vector<vector<int>>& edges, int maxTime) {
    int n = values.size();

    // Build adjacency list
    vector<vector<pair<int,int>>> adj(n);
    for (auto& edge : edges) {
        adj[edge[0]].push_back({edge[1], edge[2]});
        adj[edge[1]].push_back({edge[0], edge[2]});
    }

    vector<int> visited(n, 0);
    result = 0;

    maximalPathQuality_DFS(values, adj, 0, maxTime, visited, 0);

    return result;
}

/// 01 Matrix

/// Space Complexity - O(n^2)
/// Time Complexity - O(n^2 + n^2)
vector<vector<int>> updateMatrix(vector<vector<int>>& mat)
{
    int n = mat.size();
    int m = mat[0].size();

    vector<vector<int>> dist(n, vector<int>(m, 0));
    queue<pair<int,int>> q;

    for(int i=0; i<n; i++)
    {
        for(int j=0; j<m; j++)
        {
            if(mat[i][j] == 0)
            {
                q.push(make_pair(i, j));
            }
        }
    }

    while(q.size() != 0)
    {
        pair<int,int> obj = q.front();
        q.pop();

        for(int i=0; i<4; i++)
        {
            int px = obj.first + dx[i];
            int py = obj.second + dy[i];

            if(px >= 0 && px < n && py >= 0 && py < m && mat[px][py] == 1)
            {
                mat[px][py] = 0;
                dist[px][py] = dist[obj.first][obj.second] + 1;
                q.push(make_pair(px, py));
            }
        }
    }
    return dist;
}

/// Union - Find Function

/// Space Complexity - O(n) 
/// Time Complexity - O(α(n)) = inverse Ackermann function
vector<int> parent;
vector<int>& rank;

int findParent(int ver)
{
    if(parent[ver] != ver)
    {
        parent[ver] = findParent(parent[ver]);
    }
    return parent[ver];
}

bool unionSet(int x, int y)
{
    int Px = findParent(x);
    int Py = findParent(y);

    if (Px == Py)
    {
        return true;
    }
        
    // Union by rank
    if (rank[Px] > rank[Py])
    {
        par[Py] = Px;
    }
    else if (rank[Px] < rank[Py])
    {
        par[Px] = Py;
    }
    else
    {
        par[Px] = Py;
        rank[Py]++;
    }

    return false; 
}

/// Accounts Merge (DSU)

/// Space Complexity - O(n + m) 
/// Time Complexity - O(m * α(n) + mlogm) m = total emails
vector<vector<string>> accountsMerge(vector<vector<string>>& accounts)
{
    int totalAccounts = accounts.size();

    // email -> account index
    unordered_map<string, int> emailToAccount;

    // Initialize DSU
    parent.resize(totalAccounts);
    rank.resize(totalAccounts, 1);

    for (int i = 0; i < totalAccounts; i++) 
    {
        parent[i] = i;
    }

    // Step 1: Union accounts having common emails
    for (int accountIdx = 0; accountIdx < totalAccounts; accountIdx++) 
    {
        for (int emailIdx = 1; emailIdx < accounts[accountIdx].size(); emailIdx++) 
        {

            string email = accounts[accountIdx][emailIdx];

            if (emailToAccount.find(email) == emailToAccount.end()) 
            {
                emailToAccount[email] = accountIdx;
            } 
            else 
            {
                int prevAccount = emailToAccount[email];
                unionSet(accountIdx, prevAccount);
            }
        }
    }

    // Step 2: Collect emails for each parent account
    vector<unordered_set<string>> mergedEmails(totalAccounts);

    for (int accountIdx = 0; accountIdx < totalAccounts; accountIdx++) 
    {
        int rootAccount = findParent(accountIdx);

        for (int emailIdx = 1; emailIdx < accounts[accountIdx].size(); emailIdx++) 
        {
            mergedEmails[rootAccount].insert(accounts[accountIdx][emailIdx]);
        }
    }

    // Step 3: Prepare final answer
    vector<vector<string>> result;

    for (int accountIdx = 0; accountIdx < totalAccounts; accountIdx++)
    {
        if (!mergedEmails[accountIdx].empty()) 
        {

            vector<string> mergedAccount;
            mergedAccount.push_back(accounts[accountIdx][0]); // name

            for (const string& email : mergedEmails[accountIdx]) 
            {
                mergedAccount.push_back(email);
            }

            sort(mergedAccount.begin() + 1, mergedAccount.end());
            result.push_back(mergedAccount);
        }
    }

    return result;
}

/// power-grid-maintenance

/// Space Complexity - O(n + m) 
/// Time Complexity - O(m * α(n) + mlogm)
vector<int> processQueries(int n, vector<vector<int>>& connections, vector<vector<int>>& queries) 
{
    for (int i = 1; i <= n; i++) 
    {
        parent[i] = i;
        rank[i] = 1;
    }

    // Step 1: Build union-find structure
    for (auto& e : connections) 
    {
        unionSet(e[0], e[1]);
    }

    // Step 2: Build component members (using sets for easy smallest lookup)
    vector<set<int>> comp(n + 1);
    for (int i = 1; i <= n; i++) 
    {
        comp[findParent(i)].insert(i);
    }

    // Step 3: Process queries
    vector<int> res;
    for (auto& q : queries) 
    {
        int type = q[0];
        int node = q[1];
        int root = findParent(node);
        auto& members = comp[root];

        if (type == 1) 
        {
            if (members.empty()) 
            {
                res.push_back(-1);
            } 
            else if (members.count(node)) 
            {
                res.push_back(node);
            } 
            else 
            {
                res.push_back(*members.begin()); 
            }
        } 
        else 
        {
            members.erase(node);
        }
    }
    return res;
}

/// Minimize Malware Spread

/// Space Complexity - O(E) 
/// Time Complexity - O(n^2 + n * α(n))
int minMalwareSpread(vector<vector<int>>& graph, vector<int>& initial) 
{
    for(int i=0; i<graph.size(); i++)
    {
        rank[i] = 1;
        parent[i] = i;
    }

    for(int i=0; i<graph.size(); i++) 
    {
        for(int j=i+1; j<graph.size(); j++)
        {
            if(graph[i][j] == 1)
            {
                unionSet(i, j);
            }
        }
    } 

    vector<int> area(graph.size(), 0);
    for(int i=0; i<graph.size(); i++)
    {
        area[findParent(i)]++;
    }

    vector<int> malware(graph.size(), 0);
    for(int i : initial)
    {
        malware[findParent(i)]++;
    }

    int maxCount = 0;
    sort(initial.begin(), initial.end());
    int ans = initial[0];
    for(int i : initial)
    {
        if(malware[findParent(i)] == 1 && area[findParent(i)] > maxCount)
        {
            maxCount = area[findParent(i)];
            ans = i;
        }
    }
    return ans;
}

/// Minimize Malware Spread 2

/// Space Complexity - O(V) 
/// Time Complexity - O(ElogE + ElogV)
int minMalwareSpread(vector<vector<int>>& graph, vector<int>& initial) 
{
    int n = graph.size();

    parent.resize(n);
    rank.resize(n, 1);

    for (int i = 0; i < n; i++) 
        parent[i] = i;

    // Step 1: Mark infected nodes
    vector<bool> infected(n, false);
    for (int x : initial) 
        infected[x] = true;

    // Step 2: Union only CLEAN nodes
    for (int i = 0; i < n; i++) 
    {
        if (!infected[i]) 
        {
            for (int j = i + 1; j < n; j++) 
            {
                if (!infected[j] && graph[i][j] == 1) 
                    unionSet(i, j);
            }
        }
    }

    // Step 3: Find size of each clean component
    vector<int> area(n, 0);
    for (int i = 0; i < n; i++) 
    {
        if (!infected[i]) 
            area[findParent(i)]++;
    }

    // Step 4: Count how many infected nodes touch each component
    vector<int> infectedCount(n, 0);
    vector<set<int>> touch(n); // <- make touch a set from the start

    for (int u : initial) 
    {
        for (int v = 0; v < n; v++) 
        {
            if (graph[u][v] == 1 && !infected[v]) 
            {
                int p = findParent(v);
                touch[u].insert(p); // <- insert into set, duplicates automatically removed
            }
        }
    }

    // Update infectedCount for each component
    for (int u : initial) 
    {
        for (int p : touch[u]) 
            infectedCount[p]++;
    }

    // Step 5: Choose best node to remove
    int ans = -1;
    int maxSaved = -1;

    sort(initial.begin(), initial.end());

    for (int u : initial) 
    {
        int saved = 0;
        for (int p : touch[u]) 
        {
            if (infectedCount[p] == 1) 
                saved += area[p];
        }

        if (saved > maxSaved) 
        {
            maxSaved = saved;
            ans = u;
        }
    }

    // Step 6: If no one saves anything
    if (ans == -1) return initial[0];

    return ans;
}

/// Minimum Cost Walk in Weighted Graph

/// Space Complexity - O(n) 
/// Time Complexity - O(E + Qα(n))
vector<int> minimumCostWalk(int n, vector<vector<int>>& edges, vector<vector<int>>& queries) 
{
    parent.resize(n);
    rank.resize(n, 1);

    // Step 1: Initialize Union-Find
    for (int i = 0; i < n; i++) 
    {
        parent[i] = i;
    }

    // Step 2: Union all edges
    for (auto &e : edges) 
    {
        int u = e[0], v = e[1];
        unionSet(u, v);
    }

    // Step 3: Compute AND of all edges in each component
    unordered_map<int, int> compAnd; // comp ID -> AND value
    for (auto &e : edges) 
    {
        int u = e[0], v = e[1], w = e[2];
        int p = findParent(u); // representative of the component
        if (compAnd.find(p) == compAnd.end())
        {
            compAnd[p] = w;    // first edge in this component
        }
        else
        {
            compAnd[p] &= w;   // AND with existing
        }
    }

    // Step 4: Answer queries
    vector<int> ans;
    for (auto &q : queries) 
    {
        int s = q[0], t = q[1];
        int ps = findParent(s), pt = findParent(t);
        if (ps != pt) 
        {
            ans.push_back(-1);      // different components
        }
        else 
        {
            ans.push_back(compAnd[ps]);      // same component
        }
    }

    return ans;
}

/// Regions Cut By Slashes

/// Space Complexity - O(n^2)
/// Time Complexity - O(n^2 + n^2 * a(n^2))
void unionSets(int a, int b) 
{
    int parentA = find(a);
    int parentB = find(b);
    if (parentA == parentB) 
    {
        count++;
    } 
    else 
    {
        if (rank[parentA] > rank[parentB]) {
            parent[parentB] = parentA;
        } else if (rank[parentA] < rank[parentB]) {
            parent[parentA] = parentB;
        } else {
            parent[parentB] = parentA;
            rank[parentA]++;
        }
    }
}

int regionsBySlashes(vector<string>& grid) 
{
    int n = grid.size();
    int dots = n + 1;
    parent.resize(dots * dots);
    rank.resize(dots * dots, 1);
    count = 0;

    // Initialize Union-Find structure
    for (int i = 0; i < parent.size(); ++i) 
    {
        parent[i] = i;
    }

    // Connect boundaries to the top-left corner (0,0)
    for (int i = 0; i < dots; ++i) 
    {
        for (int j = 0; j < dots; ++j) 
        {
            if (i == 0 || j == 0 || i == n || j == n) 
            {
                int cell = i * dots + j;
                unionSets(0, cell);
            }
        }
    }

    // Process each cell and connect regions based on slashes
    for (int i = 0; i < n; ++i) 
    {
        for (int j = 0; j < n; ++j) 
        {
            if (grid[i][j] == '\\') 
            {
                int cell1 = i * dots + j;
                int cell2 = (i + 1) * dots + (j + 1);
                unionSets(cell1, cell2);
            } 
            else if (grid[i][j] == '/') 
            {
                int cell1 = (i + 1) * dots + j;
                int cell2 = i * dots + (j + 1);
                unionSets(cell1, cell2);
            }
        }
    }

    return count;
}

/// Maximize Spanning Tree Stability with Upgrades

/// Space Complexity - O(n)
/// Time Complexity - O(ElogM⋅α(n))
class DSU 
{
    public:
    vector<int> parent, rank;
    int components;

    DSU(int n) 
    {
        parent.resize(n);
        rank.assign(n, 0);
        iota(parent.begin(), parent.end(), 0);
        components = n;
    }

    int find(int x) 
    {
        // Path Compression
        if (parent[x] != x) 
        {
            parent[x] = find(parent[x]);
        }
        return parent[x];
    }

    bool unite(int i, int j) 
    {
        int root_i = find(i);
        int root_j = find(j);
        
        if (root_i != root_j) 
        {
            // Union by Rank
            if (rank[root_i] < rank[root_j]) 
            {
                parent[root_i] = root_j; // Attach shorter tree under taller tree
            } 
            else if (rank[root_i] > rank[root_j]) 
            {
                parent[root_j] = root_i;
            } 
            else 
            {
                // If ranks are equal, make one root the parent and increase its rank
                parent[root_j] = root_i;
                rank[root_i]++;
            }
            
            components--;
            return true;
        }
        return false;
    }
};

bool canAchieve(int n, vector<vector<int>>& edges, int k, int x) 
{
    DSU dsu(n);

    // 1. Mandatory edges must be included
    for (auto &e : edges) 
    {
        int u = e[0], v = e[1], s = e[2], must = e[3];

        if (must == 1) 
        {
            if (s < x) return false;          // mandatory edge too weak
            if (!dsu.unite(u, v)) return false; // mandatory cycle
        }
    }

    // 2. Use all free optional edges
    for (auto &e : edges) 
    {
        int u = e[0], v = e[1], s = e[2], must = e[3];

        if (must == 0 && s >= x) 
        {
            dsu.unite(u, v);
        }
    }

    // 3. Use upgradeable optional edges if needed
    int usedUpgrades = 0;

    for (auto &e : edges) 
    {
        int u = e[0], v = e[1], s = e[2], must = e[3];

        if (must == 0 && s < x && 2 * s >= x) 
        {
            if (dsu.unite(u, v)) 
            {
                usedUpgrades++;
                if (usedUpgrades > k) return false;
            }
        }
    }

    return dsu.components == 1;
}

int maxStability(int n, vector<vector<int>>& edges, int k) 
{
    // Early check: mandatory edges alone must not form a cycle
    DSU dsu(n);
    for (auto &e : edges) 
    {
        if (e[3] == 1) 
        {
            if (!dsu.unite(e[0], e[1])) return -1;
        }
    }

    int low = 1, high = 200000, ans = -1;

    while (low <= high) 
    {
        int mid = low + (high - low) / 2;

        if (canAchieve(n, edges, k, mid)) 
        {
            ans = mid;
            low = mid + 1;
        } 
        else 
        {
            high = mid - 1;
        }
    }

    return ans;
}

/// Minimize Hamming Distance After Swap Operations

/// Space Complexity - O(V) 
/// Time Complexity - O(nlogn)
int minimumHammingDistance(vector<int>& A, vector<int>& B, vector<vector<int>>& swaps)
{
    int n = A.size();

    for(int i=0; i<n; i++)
    {
        rank[i] = 1;
        parent[i] = i;
    }

    for(auto x : swaps)
    {
        unionSet(x[0], x[1]);
    }

    unordered_map<int, multiset<int>> mp;
    for(int i=0; i<n; i++)
    {
        int P = findParent(i);
        mp[P].insert(A[i]);
    }

    int count = 0;
    for(int i=0; i<n; i++)
    {
        int P = findParent(i);
        if(mp[P].find(B[i]) != mp[P].end())
        {
            auto it = mp[P].find(B[i]);
            mp[P].erase(it);
        }
        else
        {
            count++;
        }
    }
    return count;
}

/// Checking Existence of Edge Length Limited Paths

/// Space Complexity - O(n) 
/// Time Complexity - O(qlogq + nlogn + q + n) 
vector<bool> distanceLimitedPathsExist(int n, vector<vector<int>>& edgeList, vector<vector<int>>& queries)
{
    vector<int> parent(n), rank(n, 1);
    for (int i = 0; i < n; i++)
        parent[i] = i;

    // Add original index to queries
    vector<vector<int>> newQueries;
    for (int i = 0; i < queries.size(); i++)
    {
        newQueries.push_back({queries[i][0], queries[i][1], queries[i][2], i});
    }

    // Sort queries and edges by limit / weight
    sort(newQueries.begin(), newQueries.end(), [](const auto& a, const auto& b) { return a[2] < b[2]; });
    sort(edgeList.begin(), edgeList.end(), [](const auto& a, const auto& b) { return a[2] < b[2]; });

    vector<bool> res(queries.size(), false);
    int i = 0; // index for edges

    for (auto& q : newQueries)
    {
        // Add all edges with weight < limit
        while (i < edgeList.size() && edgeList[i][2] < q[2])
        {
            unionFind(edgeList[i][0], edgeList[i][1], rank, parent);
            i++;
        }

        // Check connectivity
        if (findParent(q[0], parent) == findParent(q[1], parent))
        {
            res[q[3]] = true;
        }
    }

    return res;
}

/// Number of Island 2

/// Space Complexity - O(n * m) 
/// Time Complexity - O(size(arr) * log(n * m))
vector<int> numIslands2(int m, int n, vector<vector<int>>& positions) 
{
    rows = m;
    cols = n;
    int total = m * n;

    parent.resize(total, -1);  // -1 means water
    rank.resize(total, 0);

    vector<int> result;
    int count = 0;  // number of islands

    vector<int> dir = {-1, 0, 1, 0, -1}; // for 4 directions

    for (auto &pos : positions) 
    {
        int r = pos[0];
        int c = pos[1];
        int id = r * n + c;

        if (parent[id] != -1) 
        { // already land
            result.push_back(count);
            continue;
        }

        parent[id] = id; // mark as land
        count++;         // new island

        // check 4 neighbors
        for (int k = 0; k < 4; k++) 
        {
            int nr = r + dir[k];
            int nc = c + dir[k+1];
            int nid = nr * n + nc;

            if (nr >= 0 && nr < m && nc >= 0 && nc < n && parent[nid] != -1) 
            {
                int p1 = findParent(id);
                int p2 = findParent(nid);
                if (p1 != p2) 
                {
                    unionSet(p1, p2);
                    count--; // merged islands
                }
            }
        }

        result.push_back(count);
    }

    return result;
}

/// Remove Max Number of Edges to Keep Graph Fully Traversable

/// Space Complexity - O(V) 
/// Time Complexity - O(ElogE + ElogV)
bool Compare_Type(vector<int>& obj1, vector<int>& obj2)
{
    return (obj1[0] > obj2[0]);
}

int maxNumEdgesToRemove(int n, vector<vector<int>>& edges)
{
    sort(edges.begin(), edges.end(), Compare_Type);

    int aliceCount = 1;
    int bobCount = 1;

    vector<int> alicePar(n + 1, 0);
    vector<int> bobPar(n + 1, 0);
    vector<int> aliceRank(n + 1, 0);
    vector<int> bobRank(n + 1, 0);

    for(int i=0; i<=n; i++)
    {
        alicePar[i] = i;
        bobPar[i] = i;
        aliceRank[i] = 1;
        bobRank[i] = 1;
    }

    int removedEdges = 0;

    for(auto vec : edges)
    {
        int type = vec[0];
        int U = vec[1];
        int V = vec[2];
        if(type == 3)
        {
            bool temp1 = uniodFind(U, V);
            bool temp2 = uniodFind(U, V);
            if(temp1 == false)
            {
                aliceCount++;
            }
            if(temp2 == false)
            {
                bobCount++;
            }
            if(temp1 == true && temp2 == true)
            {
                removedEdges++;
            }
        }
        else if(type == 2)
        {
            bool temp = uniodFind(U, V);
            if(temp == false)
            {
                bobCount++;
            }
            else
            {
                removedEdges++;
            }
        }
        else
        {
            bool temp = uniodFind(U, V);
            if(temp == false)
            {
                aliceCount++;
            }
            else
            {
                removedEdges++;
            }
        }
    }
    if(aliceCount == n && bobCount == n)
    {
        return removedEdges;
    }
    return -1;
}

/// Redundant Connection II

/// Space Complexity - O(V) 
/// Time Complexity - O(E + V)
vector<int> findRedundantDirectedConnection(vector<vector<int>>& edges) 
{
    int n = edges.size();
    vector<int> indegree(n + 1, -1);

    int edge1 = -1;   // later edge if node has 2 parents
    int edge2 = -1;   // earlier edge if node has 2 parents

    // Step 1: Check if any node has 2 parents
    for (int i = 0; i < n; i++) 
    {
        int u = edges[i][0];
        int v = edges[i][1];

        if (indegree[v] == -1) 
        {
            indegree[v] = i;
        } 
        else 
        {
            edge1 = i;               // second edge
            edge2 = indegree[v];     // first edge
            break;
        }
    }

    for (int i = 0; i < n; i++) {

        if (i == edge1) continue;  // skip second parent edge temporarily

        int u = edges[i][0];
        int v = edges[i][1];

        if (unionSet(u, v)) 
        {
            // Case 2: Only cycle
            if (edge1 == -1) return edges[i];

            // Case 3: Cycle + 2 parents
            return edges[edge2];
        }
    }

    // Case 1: Only 2 parents, no cycle
    return edges[edge1];
}


/// Circle Of Strings

/// Space Complexity - O(V) (V = Number of vertices (recursive stack)) 
/// Time Complexity - O(E + V)
void dfs(int u, vector<vector<int>> &adj, vector<bool> &visited) 
{
    visited[u] = true;
    for (int v : adj[u]) 
    {
        if (!visited[v]) 
        {
            dfs(v, adj, visited);
        }
    }
}

bool canFormCircle(vector<string>& words) 
{
    vector<int> in(26, 0), out(26, 0);
    vector<vector<int>> adj(26); // adjacency list for connectivity
    vector<bool> present(26, false); // marks chars that appear

    // Build graph
    for (auto &word : words) 
    {
        int u = word.front() - 'a';
        int v = word.back() - 'a';
        out[u]++;
        in[v]++;
        adj[u].push_back(v);
        present[u] = present[v] = true;
    }

    // Check in-degree == out-degree for all chars
    for (int i = 0; i < 26; i++) 
    {
        if (in[i] != out[i]) return false;
    }

    // Find first vertex with edges
    int start = -1;
    for (int i = 0; i < 26; i++) 
    {
        if (out[i] > 0) 
        {
            start = i;
            break;
        }
    }
    if (start == -1) return true; // no edges, trivially true

    // DFS to check connectivity
    vector<bool> visited(26, false);
    dfs(start, adj, visited);

    // Check all chars with edges are visited
    for (int i = 0; i < 26; i++) 
    {
        if (present[i] && !visited[i]) return false;
    }

    return true;
}

/// Eular Circuit / Eular Graph / Semi - Eulerian Graph

/// Space Complexity - O(V) 
/// Time Complexity - O(E + V)
void dfs(int v, vector<vector<int>>& adj, vector<bool>& vis) 
{
    vis[v] = true;
    for (int u : adj[v]) 
    {
        if (!vis[u])
        {
            dfs(u, adj, vis);
        }
    }
}

string checkEuler(vector<vector<int>>& adj) 
{
    int V = adj.size();
    vector<bool> vis(V, false);

    // Find a vertex with non-zero degree
    int start = -1;
    for (int i = 0; i < V; i++) 
    {
        if (!adj[i].empty()) 
        {
            start = i;
            break;
        }
    }

    // No edges → Eulerian
    if (start == -1)
    {
        return "Eulerian Circuit";
    }

    // Check connectivity
    dfs(start, adj, vis);
    for (int i = 0; i < V; i++) 
    {
        if (!vis[i] && !adj[i].empty())
        {
            return "Eulerian Circuit";
        }
    }

    // Count odd degree vertices
    int odd = 0;
    for (int i = 0; i < V; i++) 
    {
        if (adj[i].size() % 2 != 0)
        {
            odd++;
        }
    }

    if (odd == 0)
    {
        return "Eulerian Circuit";
    }
    else if (odd == 2)
    {
        return "Semi-Eulerian";
    }
    else
    {
        return "Not Eulerian";
    }
}

/// Valid Arrangement of Pairs 

/// Space Complexity - O(V) (V = Number of vertices (recursive stack)) 
/// Time Complexity - O(E + V)
unordered_map<int, vector<int>> adj;
unordered_map<int, int> degree;
vector<int> path;

void dfs(int node) 
{
    while (!adj[node].empty()) 
    {
        int next = adj[node].back();
        adj[node].pop_back();   // remove edge
        dfs(next);
    }
    path.push_back(node);  // post-order push
}

vector<vector<int>> validArrangement(vector<vector<int>>& pairs) 
{
    // Step 1: Build graph and degree map
    for (auto& pair : pairs) 
    {
        adj[pair[0]].push_back(pair[1]);
        degree[pair[0]]++;   // outdegree++
        degree[pair[1]]--;   // indegree--
    }

    // Step 2: Find starting node
    int startNode = pairs[0][0];
    for (auto& [node, diff] : degree) 
    {
        if (diff == 1)  // out - in = 1
        {     
            startNode = node;
            break;
        }
    }

    // Step 3: Run DFS (Hierholzer)
    dfs(startNode);

    // Step 4: Reverse because we built in postorder
    reverse(path.begin(), path.end());

    // Step 5: Convert node path → edge pairs
    vector<vector<int>> result;
    for (int i = 0; i < path.size() - 1; i++) 
    {
        result.push_back({path[i], path[i + 1]});
    }

    return result;
}

/// Strongly Connected Components (Kosaraju's Algorithm)

/// Space Complexity - O(V) (V = Number of vertices (recursive stack)) 
/// Time Complexity - O(E + V)

// Step 1: DFS to store finish order
void dfs1(int node, vector<int>& visited, vector<vector<int>>& graph, stack<int>& st) 
{
    visited[node] = 1;

    for (int neigh : graph[node]) 
    {
        if (!visited[neigh]) 
        {
            dfs1(neigh, visited, graph, st);
        }
    }

    // push after visiting all neighbors
    st.push(node);
}

// Step 2: DFS on reversed graph to get one SCC
void dfs2(int node, vector<int>& visited, vector<vector<int>>& revGraph) 
{
    visited[node] = 1;

    for (int neigh : revGraph[node]) 
    {
        if (!visited[neigh]) 
        {
            dfs2(neigh, visited, revGraph);
        }
    }
}

int kosaraju(int V, vector<vector<int>>& adj)
{
    stack<int> st;
    vector<int> visited(V, 0);

    // 1️⃣ First DFS (finish time order)
    for (int i = 0; i < V; i++) 
    {
        if (!visited[i]) {
            dfs1(i, visited, adj, st);
        }
    }

    // 2️⃣ Reverse the graph
    vector<vector<int>> revGraph(V);
    for (int u = 0; u < V; u++) 
    {
        for (int v : adj[u]) {
            revGraph[v].push_back(u);
        }
    }

    // 3️⃣ DFS in stack order on reversed graph
    fill(visited.begin(), visited.end(), 0);
    int sccCount = 0;

    while (!st.empty()) 
    {
        int node = st.top();
        st.pop();

        if (!visited[node]) 
        {
            dfs2(node, visited, revGraph);
            sccCount++;
        }
    }

    return sccCount;
}

/// Strongly Connected Components (Tarjan's Algorithm)

/// Space Complexity - O(V) (V = Number of vertices (recursive stack)) 
/// Time Complexity - O(E + V)
vector<vector<int>> sccs;

vector<int> disc; // Discovery time of Node U
vector<int> low;  // Smallest discovery time reachable from u
vector<bool> inStack;

stack<int> st;
    
int timer = 0;

void dfs(int u, vector<vector<int>>& graph) 
{
    disc[u] = low[u] = timer++;
    st.push(u);
    inStack[u] = true;

    for (int v : graph[u]) 
    {
        if (disc[v] == -1) 
        {
            dfs(v, graph);
            low[u] = min(low[u], low[v]);
        }
        else if (inStack[v]) 
        {
            low[u] = min(low[u], disc[v]);
        }
    }

    // Head of SCC
    if (low[u] == disc[u]) 
    {
        vector<int> scc;
        while (true) 
        {
            int node = st.top();
            st.pop();
            inStack[node] = false;
            scc.push_back(node);
            if (node == u) break;
        }
        sccs.push_back(scc);
    }
}

vector<vector<int>> tarjans(int n, vector<vector<int>>& graph)
{
    disc.assign(n, -1);
    low.resize(n);
    inStack.assign(n, false);

    for (int i = 0; i < n; i++) 
    {
        if (disc[i] == -1)
        {
            dfs(i, graph);
        }
    }
    return sccs;
}

/// Articulate Points

/// Space Complexity - O(V) (V = Number of vertices (recursive stack)) 
/// Time Complexity - O(E + V)
vector<int> disc, low;
vector<bool> visited, isArticulation;
int timer = 0;

void dfs(int u, int parent, vector<vector<int>>& graph) 
{
    visited[u] = true;
    disc[u] = low[u] = ++timer;
    int children = 0;

    for (int v : graph[u]) 
    {
        if (v == parent) continue;

            if (!visited[v]) 
            {
                children++;
                dfs(v, u, graph);

                // Update low value
                low[u] = min(low[u], low[v]);

                // Articulation condition (non-root)
                if (parent != -1 && low[v] >= disc[u]) 
                {
                    isArticulation[u] = true;
                }
            }
            else 
            {
                // Back edge
                low[u] = min(low[u], disc[v]);
            }
    }

    // Articulation condition (root)
    if (parent == -1 && children > 1) 
    {
        isArticulation[u] = true;
    }
}

vector<int> articulationPoints(int n, vector<vector<int>>& edges) 
{
    vector<vector<int>> graph(n);
    for (auto& e : edges) 
    {
        graph[e[0]].push_back(e[1]);
        graph[e[1]].push_back(e[0]);
    }

    disc.assign(n, -1);
    low.assign(n, -1);
    visited.assign(n, false);
    isArticulation.assign(n, false);

    for (int i = 0; i < n; i++) 
    {
        if (!visited[i]) 
        {
            dfs(i, -1, graph);
        }
    }

    vector<int> result;
    for (int i = 0; i < n; i++) 
    {
        if (isArticulation[i])
        {
            result.push_back(i);
        }
    }

    return result;
}

/// Kruskal's Algorithm

/// Space Complexity - O(V + V + E) 
/// Time Complexity - O(ElogE + E * a(V))
bool Compare_Weights(vector<int>& obj1, vector<int>& obj2)
{
    return (obj1[2] < obj2[2]);
}

int Kruskal_Algo(int V, int E, vector<vector<int>>& arr)
{
    for (int i=0; i<V; i++)
    {
        parent[i] = i;
        rank[i] = 1;
    }
    sort(arr.begin(), arr.end(), Compare_Weights);

    int cost = 0;
    for(int i=0; i<arr.size(); i++)
    {
        if(unionSet(arr[i][0], arr[i][1]) == false)
        {
            cost += arr[i][2];
        }
    }
    return cost;
}

/// Find Critical and Pseudo-Critical Edges in Minimum Spanning Tree

/// Space Complexity - O(n) 
/// Time Complexity - O(ElogE + n^2 * alpha) 
int buildMST(int n, vector<vector<int>>& edges, int skip, int force) 
{
    parent.resize(n);
    rank.assign(n, 0);

    for (int i=0; i<n; i++)
    {
        parent[i] = i;
    }

    int cost = 0;
    int edgesUsed = 0;

    // Force include edge
    if (force != -1) 
    {
        auto &e = edges[force];
        if (unionSet(e[0], e[1]) == false) 
        {
            cost += e[2];
            edgesUsed++;
        }
    }

    sort(arr.begin(), arr.end(), Compare_Weights);

    int cost = 0;
    for(int i=0; i<arr.size(); i++)
    {
        if(i == skip) continue;

        if(unionSet(arr[i][0], arr[i][1]) == false)
        {
            usedEdges++;
            cost += arr[i][2];
        }
    }

    if (edgesUsed != n - 1)
    {
        return INT_MAX;
    }
    return cost;
}

vector<vector<int>> findCriticalAndPseudoCriticalEdges(int n, vector<vector<int>>& edges) 
{
    int originalWeight = buildMST(n, edges, -1, -1);

    vector<int> critical, pseudo;

    for (int i = 0; i < edges.size(); i++) {

        // Check Critical
        if (buildMST(n, edges, i, -1) > originalWeight) 
        {
            critical.push_back(edges[i][3]);
        }
        else 
        {
            // Check Pseudo-Critical
            if (buildMST(n, edges, -1, i) == originalWeight) 
            {
                pseudo.push_back(edges[i][3]);
            }
        }
    }

    return {critical, pseudo};
}

/// Print All Hamiltonian Path
/// Hamiltonian Cycle means end vertex and start vertex have a direct edge

/// Space Complexity - O(N!) 
/// Time Complexity - O(N!)
void dfs(int curr, vector<vector<int>> &graph, vector<bool> &visited, vector<int> &path, int V) 
{
    // If path includes all vertices → print
    if (path.size() == V) 
    {
        for (int x : path)
        cout << x << " ";
        cout << endl;
        return;
    }

    for (int nbr : graph[curr]) 
    {
        if (!visited[nbr]) 
        {
            visited[nbr] = true;
            path.push_back(nbr);

            dfs(nbr, graph, visited, path, V);

            // backtrack
            path.pop_back();
            visited[nbr] = false;
        }
    }
}

/// Graph Is Bipartite Or Not (BFS)

/// Space Complexity - O(V)
/// Time Complexity - O(E + V)
bool bfs(int src, vector<vector<int>>& graph, vector<int>& color) 
{
    queue<int> q;
    q.push(src);
    color[src] = 0;

    while (!q.empty()) 
    {
        int node = q.front();
        q.pop();

        for (int nbr : graph[node]) 
        {
            if (color[nbr] == -1) 
            {
                color[nbr] = 1 - color[node];
                q.push(nbr);
            }
            else if (color[nbr] == color[node]) 
            {
                return false; // conflict
            }
        }
    }
    return true;
}

bool isBipartite(vector<vector<int>>& graph) 
{
    int n = graph.size();
    vector<int> color(n, -1); // -1 = uncolored

    for (int i = 0; i < n; i++) 
    {
        if (color[i] == -1) 
        {
            if (!bfs(i, graph, color))
            {
                return false;
            }
        }
    }
    return true;
}

/// Graph Is Bipartite Or Not (DFS)

/// Space Complexity - O(V)
/// Time Complexity - O(E + V)
bool isBipartite(vector<vector<int>>& graph) 
{
    int n = graph.size();
    vector<int> color(n, -1); // -1 = uncolored

    for (int i = 0; i < n; i++) 
    {
        if (color[i] == -1) 
        {
            if (!dfs(i, 0, graph, color))
            {
                return false;
            }
        }
    }
    return true;
}

bool dfs(int node, int currColor, vector<vector<int>>& graph, vector<int>& color) 
{
    color[node] = currColor;

    for (int nbr : graph[node]) 
    {
        if (color[nbr] == -1) 
        {
            if (!dfs(nbr, 1 - currColor, graph, color))
            {
                return false;
            }
        }
        else if (color[nbr] == currColor) 
        {
            return false; // conflict
        }
    }
    return true;
}

/// Divide Nodes Into The Maximum Number Of Groups

/// Space Complexity - O(n * m) 
/// Time Complexity - O(n(n + m))
vector<vector<int>> adj;
vector<int> color;

bool isBipartiteBFS(int src, vector<int>& component) 
{
    queue<int> q;
    q.push(src);
    color[src] = 0;
    component.push_back(src);

    while (!q.empty()) {
        int u = q.front();
        q.pop();

        for (int v : adj[u]) {
            if (color[v] == -1) 
            {
                color[v] = color[u] ^ 1;
                q.push(v);
                component.push_back(v);
            } 
            else if (color[v] == color[u]) 
            {
                return false; // odd cycle
            }
        }
    }
    return true;
}

int bfsDepth(int start, int n) 
{
    queue<int> q;
    vector<int> dist(n + 1, -1);

    q.push(start);
    dist[start] = 1;
    int depth = 1;

    while (!q.empty()) 
    {
        int u = q.front();
        q.pop();

        for (int v : adj[u]) 
        {
            if (dist[v] == -1) 
            {
                dist[v] = dist[u] + 1;
                depth = max(depth, dist[v]);
                q.push(v);
            }
        }
    }
    return depth;
}

int magnificentSets(int n, vector<vector<int>>& edges) 
{
    adj.assign(n + 1, {});
    color.assign(n + 1, -1);

    for (auto& e : edges) 
    {
        adj[e[0]].push_back(e[1]);
        adj[e[1]].push_back(e[0]);
    }

    int answer = 0;

    for (int i = 1; i <= n; i++) 
    {
        if (color[i] == -1) 
        {
            vector<int> component;

            if (!isBipartiteBFS(i, component)) 
            {
                return -1;
            }

            int maxDepth = 0;
            for (int node : component) 
            {
                maxDepth = max(maxDepth, bfsDepth(node, n));
            }

            answer += maxDepth;
        }
    }
    return answer;
}

/// Clone a Graph

/// Space Complexity - O(V)
/// Time Complexity - O(E + V)
class Node 
{
    public:
    int val;
    vector<Node*> neighbors;

    Node(int _val) 
    {
        val = _val;
    }
};

Node* dfs(Node* node, unordered_map<Node*, Node*>& visited) 
{
    // If already cloned, return it
    if (visited.count(node))
    {
        return visited[node];
    }

    // Create clone
    Node* clone = new Node(node->val);
    visited[node] = clone;

    // Clone neighbors
    for (Node* nei : node->neighbors) 
    {
        clone->neighbors.push_back(dfs(nei, visited));
    }

    return clone;
}

Node* cloneGraph(Node* node) 
{
    if (node == NULL) return NULL;

    unordered_map<Node*, Node*> visited;
    return dfs(node, visited);
}

/// Print all nodes which are the endpoint of the diameter of a tree

/// Space Complexity - O(V)
/// Time Complexity - O(E + V)
void bfs(int start, vector<vector<int>>& adj, vector<int>& dist)
{
    int n = adj.size();
    dist.assign(n, -1);

    queue<int> q;
    q.push(start);
    dist[start] = 0;

    while (!q.empty())
    {
        int node = q.front();
        q.pop();

        for (int nei : adj[node])
        {
            if (dist[nei] == -1)
            {
                dist[nei] = dist[node] + 1;
                q.push(nei);
            }
        }
    }
}

vector<int> getDiameterEndpoints(vector<vector<int>>& adj)
{
    int n = adj.size();
    vector<int> dist;

    // 1️⃣ BFS from any node (0)
    bfs(0, adj, dist);

    int A = 0;
    for (int i = 0; i < n; i++)
    {
        if (dist[i] > dist[A])
        {
            A = i;
        }
    }

    // 2️⃣ BFS from farthest node A
    bfs(A, adj, dist);

    int diameter = *max_element(dist.begin(), dist.end());

    // 3️⃣ Collect all endpoints
    vector<int> endpoints;
    for (int i = 0; i < n; i++)
    {
        if (dist[i] == diameter)
        {
            endpoints.push_back(i);
        }
    }

    return endpoints;
}

/// Reconstruct Itinerary

/// Space Complexity - O(V)
/// Time Complexity - O(E + V)
void Find_Itinerary_Helper(string curr_dest, unordered_map<string, multiset<string>>& adj, vector<string>& res)
{
    while(adj[curr_dest].size() != 0)
    {
        auto it = adj[curr_dest].begin();
        string nxt_dest = *it;
        adj[curr_dest].erase(it);
        Find_Itinerary_Helper(nxt_dest, adj, res);
    }
    res.push_back(curr_dest);
}

vector<string> findItinerary(vector<vector<string>>& tickets)
{
    vector<string> res;
    unordered_map<string, multiset<string>> adj;

    for(int i=0; i<tickets.size(); i++)
    {
        string u = tickets[i][0];
        string v = tickets[i][1];
        adj[u].insert(v);
    }

    Find_Itinerary_Helper("JFK", adj, res);
    reverse(res.begin(), res.end());
    return res;
}

/// Bus Routes

/// Space Complexity - O(S) S = Total Stops
/// Time Complexity - O(totalBuses * MaxStops * totalBuses)
int numBusesToDestination(vector<vector<int>>& routes, int source, int target) 
{

    if (source == target) return 0;

    unordered_map<int, vector<int>> stopToBuses;
    int n = routes.size();

    // Build stop → buses mapping
    for (int i = 0; i < n; i++) 
    {
        for (int stop : routes[i]) 
        {
            stopToBuses[stop].push_back(i);
        }
    }

    queue<int> q; // buses
    vector<bool> visitedBus(n, false);
    unordered_set<int> visitedStop;

    // Start with buses that include source
    for (int bus : stopToBuses[source]) 
    {
        q.push(bus);
        visitedBus[bus] = true;
    }

    int busesTaken = 1;

    // BFS
    while (!q.empty()) 
    {
        int size = q.size();
        while (size--) 
        {
            int bus = q.front();
            q.pop();

            // Visit all stops of this bus
            for (int stop : routes[bus]) 
            {

                if (stop == target) 
                {
                    return busesTaken;
                }

                if (visitedStop.count(stop)) continue;
                visitedStop.insert(stop);

                // From this stop, take other buses
                for (int nextBus : stopToBuses[stop]) 
                {
                    if (!visitedBus[nextBus]) 
                    {
                        visitedBus[nextBus] = true;
                        q.push(nextBus);
                    }
                }
            }
        }
        busesTaken++;
    }

    return -1;
}

/// Shortest Path Visiting All Nodes

/// Space Complexity - O(n × 2ⁿ) 
/// Time Complexity - O(n × 2ⁿ)
int shortestPathLength(vector<vector<int>>& graph) 
{
    int n = graph.size();
    int allVisited = (1 << n) - 1;

    queue<pair<int,int>> q;
    vector<vector<bool>> visited(n, vector<bool>(1 << n, false));

    // Multi-source BFS
    for (int i = 0; i < n; i++) 
    {
        int mask = 1 << i;
        q.push({i, mask});
        visited[i][mask] = true;
    }

    int steps = 0;

    while (!q.empty()) 
    {
        int sz = q.size();

        while (sz--) 
        {
            auto [node, mask] = q.front();
            q.pop();

            if (mask == allVisited)
            {
                return steps;
            }
            for (int next : graph[node]) 
            {
                int newMask = mask | (1 << next);
                if (!visited[next][newMask]) 
                {
                    visited[next][newMask] = true;
                    q.push({next, newMask});
                }
            }
        }
        steps++;
    }

    return 0;
}

/// Shortest Path with Alternating Colors

/// Space Complexity - O(V + E)
/// Time Complexity - O(V + E)
vector<int> shortestAlternatingPaths(int n, vector<vector<int>>& redEdges, vector<vector<int>>& blueEdges) 
{
    vector<vector<int>> redAdj(n), blueAdj(n);

    for (auto &e : redEdges)
    {
        redAdj[e[0]].push_back(e[1]);
    }

    for (auto &e : blueEdges) 
    {
        blueAdj[e[0]].push_back(e[1]);
    }
        

    // dist[node][color]
    vector<vector<int>> dist(n, vector<int>(2, INT_MAX));
    queue<pair<int,int>> q;

    // Start from node 0 with both colors
    dist[0][0] = dist[0][1] = 0;
    q.push({0, 0}); // last edge was red
    q.push({0, 1}); // last edge was blue

    while (!q.empty()) 
    {
        auto [u, color] = q.front();
        q.pop();

        if (color == 0) 
        { // last was red → take blue
            for (int v : blueAdj[u]) 
            {
                if (dist[v][1] == INT_MAX) 
                {
                    dist[v][1] = dist[u][0] + 1;
                    q.push({v, 1});
                }
            }
        } 
        else 
        { // last was blue → take red
            for (int v : redAdj[u]) 
            {
                if (dist[v][0] == INT_MAX) 
                {
                    dist[v][0] = dist[u][1] + 1;
                    q.push({v, 0});
                }
            }
            
        }
    }

    vector<int> ans(n);
    for (int i = 0; i < n; i++) 
    {
        int best = min(dist[i][0], dist[i][1]);
        ans[i] = (best == INT_MAX ? -1 : best);
    }

    return ans;
}

/// Sliding Puzzle

/// Space Complexity - O(6!) 
/// Time Complexity - O(n^2 + 6!)
int slidingPuzzle(vector<vector<int>>& board) 
{

    string start = "";
    for (auto& row : board) 
    {
        for (int x : row) 
        {
            start += char(x + '0');
        }
    }

    string target = "123450";

    // Neighbors for each index in 2x3 grid
    vector<vector<int>> moves = {
        {1, 3},        // 0
        {0, 2, 4},     // 1
        {1, 5},        // 2
        {0, 4},        // 3
        {1, 3, 5},     // 4
        {2, 4}         // 5
    };

    queue<string> q;
    unordered_set<string> visited;

    q.push(start);
    visited.insert(start);

    int steps = 0;

    while (!q.empty()) 
    {
        int size = q.size();
        while (size--) 
        {
            string curr = q.front();
            q.pop();

            if (curr == target) return steps;

            int zeroPos = curr.find('0');

            for (int next : moves[zeroPos]) 
            {
                string nextState = curr;
                swap(nextState[zeroPos], nextState[next]);

                if (!visited.count(nextState)) 
                {
                    visited.insert(nextState);
                    q.push(nextState);
                }
            }
        }
        steps++;
    }

    return -1;
}

/// Coloring A Border

/// Space Complexity - O(n^2)  
/// Time Complexity - O(n^2)
void Get_Connected_Components(vector<vector<int>>& grid, vector<vector<bool>>& visit, int i, int j, int val, int color, vector<vector<int>>& res)
{
    visit[i][j] = true;
    int count = 0;

    for(int k=0; k<4; k++)
    {
        int n_i = i + dx[k];
        int n_j = j + dy[k];
        if(n_i >= 0 && n_j >= 0 && n_i < grid.size() && n_j < grid[0].size() && grid[n_i][n_j] == val)
        {
            count++;
            if(visit[n_i][n_j] == false)
            {
                Get_Connected_Components(grid, visit, n_i, n_j, val, color, res);
            }
        }
    }
    if(count < 4)
    {
        res[i][j] = color;
    }
}

vector<vector<int>> colorBorder(vector<vector<int>>& grid, int row, int col, int color)
{
    vector<vector<bool>> visit(grid.size(), vector<bool>(grid[0].size(), false));
    vector<vector<int>> res = grid;
    Get_Connected_Components(grid, visit, row, col, grid[row][col], color, res);
    return res;
}

/// Time Needed to Inform All Employees

/// Space Complexity - O(V + E)
/// Time Complexity - O(E + V)
int dfs(int manager, vector<vector<int>>& tree, vector<int>& informTime) 
{
    int maxTime = 0;

    for (int emp : tree[manager]) 
    {
        maxTime = max(maxTime, dfs(emp, tree, informTime));
    }

    return informTime[manager] + maxTime;
}

int numOfMinutes(int n, int headID, vector<int>& manager, vector<int>& informTime) 
{
    vector<vector<int>> tree(n);

    // Build tree
    for (int i = 0; i < n; i++) 
    {
        if (manager[i] != -1) 
        {
            tree[manager[i]].push_back(i);
        }
    }

    return dfs(headID, tree, informTime);
}

/// Maximum Number of K Divisible Components 

/// Space Complexity - O(V) (V = Number of vertices (recursive stack)) 
/// Time Complexity - O(E + V)
int components = 0;

long long maxKDivisibleComponentsHelper(int U, unordered_map<int, vector<int>>& adj, vector<int>& values, int k, unordered_set<int>& visited) 
{
    if(visited.find(U) != visited.end())
    {
        return 0;
    }
    visited.insert(U);
    long long sum = values[U];
    
    for(int V : adj[U])
    {
        sum += maxKDivisibleComponentsHelper(V, adj, values, k, visited);
    }
    if(sum % k == 0)
    {
        components++;
        return 0;
    }
    return sum;
}

int maxKDivisibleComponents(int n, vector<vector<int>>& edges, vector<int>& values, int k) 
{
    unordered_map<int, vector<int>> adj;
    for(auto edge : edges)
    {
        int U = edge[0];
        int V = edge[1];
        adj[U].push_back(V);
        adj[V].push_back(U);
    }

    unordered_set<int> visited;

    maxKDivisibleComponentsHelper(0, adj, values, k, visited);
    return components;
}

/// Prims Algorithm

/// Space Complexity - O(E + V) 
/// Time Complexity - O(E log V)
int primMST(int n, vector<vector<pair<int,int>>>& adj) 
{
    vector<bool> inMST(n, false);
    priority_queue<pair<int,int>, vector<pair<int,int>>, greater<pair<int,int>>> pq;

    int mstCost = 0;

    // {weight, node}
    pq.push({0, 0});   // start from node 0

    while (!pq.empty()) 
    {
        auto [wt, u] = pq.top();
        pq.pop();

        if (inMST[u]) continue;

        inMST[u] = true;
        mstCost += wt;

        for (auto [v, w] : adj[u]) 
        {
            if (!inMST[v]) 
            {
                pq.push({w, v});
            }
        }
    }

    return mstCost;
}

/// Dijkstra Algorithm
/// Get minimum distance of every node from source node
/// Only applicable for positive weights

/// Space Complexity - O(E + V)
/// Time Complexity - O(E log V)
vector<int> dijkstra(int n, vector<vector<pair<int,int>>>& adj, int src) 
{

    vector<int> dist(n, INT_MAX);
    vector<bool> visited(n, false);

    priority_queue<pair<int,int>, vector<pair<int,int>>, greater<pair<int,int>>> pq;

    dist[src] = 0;
    pq.push({0, src}); // {distance, node}

    while (!pq.empty()) 
    {
        auto [d, u] = pq.top();
        pq.pop();

        // If already finalized, skip
        if (visited[u]) continue;

        visited[u] = true;

        for (auto [v, w] : adj[u]) 
        {
            if (!visited[v] && dist[u] + w < dist[v]) 
            {
                dist[v] = dist[u] + w;
                pq.push({dist[v], v});
            }
        }
    }

    return dist;
}

/// Optimize Water Distribution

/// Space Complexity - O(n) 
/// Time Complexity - O(nlogn)
int minCostToSupplyWater(int n, vector<int>& wells, vector<vector<int>>& pipes) 
{

    // Adjacency list (0 = virtual node)
    vector<vector<pair<int,int>>> adj(n + 1);

    // Add well edges: 0 -> i
    for (int i = 1; i <= n; i++) {
        adj[0].push_back({i, wells[i - 1]});
        adj[i].push_back({0, wells[i - 1]});
    }

    // Add pipe edges
    for (auto& p : pipes) {
        int u = p[0], v = p[1], w = p[2];
        adj[u].push_back({v, w});
        adj[v].push_back({u, w});
    }

    return minimumSpanningTree(n, adj);
}

/// Find Minimum Time to Reach Last Room I

/// Space Complexity - O(n * m)
/// Time Complexity - O((n * m)log(n * m)))
int minTimeToReach(vector<vector<int>>& moveTime) 
{
    int n = moveTime.size();
    int m = moveTime[0].size();

    vector<vector<long long>> dist(n, vector<long long>(m, LLONG_MAX));
    priority_queue<tuple<long long, int, int>, vector<tuple<long long, int, int>>, greater<>> pq;

    // start at (0, 0)
    dist[0][0] = 0;
    pq.push({0, 0, 0});

    int dr[4] = {1, -1, 0, 0};
    int dc[4] = {0, 0, 1, -1};

    while (!pq.empty()) 
    {
        auto [time, r, c] = pq.top();
        pq.pop();

        // stale state
        if (time > dist[r][c]) continue;

        // reached destination
        if (r == n - 1 && c == m - 1) 
        {
            return time;
        }

        for (int i = 0; i < 4; i++) 
        {
            int nr = r + dr[i];
            int nc = c + dc[i];

            if (nr < 0 || nc < 0 || nr >= n || nc >= m) continue;

            long long nextTime = max(time + 1LL, (long long)moveTime[nr][nc]);

            if (nextTime < dist[nr][nc]) 
            {
                dist[nr][nc] = nextTime;
                pq.push({nextTime, nr, nc});
            }
        }
    }

    return -1; // unreachable (not expected for valid inputs)
}

/// Number of Ways to Arrive at Destination

/// Space Complexity - O(V)
/// Time Complexity - O(ElogV)
int countPaths(int n, vector<vector<int>>& roads)
{
    const long long INF = 1e18;
    const int MOD = 1e9 + 7;

    vector<vector<pair<int,int>>> graph(n);
    for (auto &r : roads) 
    {
        graph[r[0]].push_back({r[1], r[2]});
        graph[r[1]].push_back({r[0], r[2]});
    }

    vector<long long> dist(n, INF);
    vector<int> ways(n, 0);

    priority_queue<pair<long long, int>, vector<pair<long long, int>>, greater<>> pq;

    dist[0] = 0;
    ways[0] = 1;
    pq.push({0, 0});

    while (!pq.empty()) 
    {
        auto [time, u] = pq.top();
        pq.pop();

        if (time > dist[u]) continue;

        for (auto [v, w] : graph[u]) 
        {
            long long newTime = time + w;

            // Case 1: strictly shorter path found
            if (newTime < dist[v]) 
            {
                dist[v] = newTime;
                ways[v] = ways[u];
                pq.push({newTime, v});
            }
            // Case 2: another shortest path found
            else if (newTime == dist[v]) 
            {
                ways[v] = (ways[v] + ways[u]) % MOD;
            }
        }
    }

    return ways[n - 1];
}

/// Path With Minimum Effort

/// Space Complexity - O(n * m)
/// Time Complexity - O((n * m)log(n * m))
int minimumEffortPath(vector<vector<int>>& heights) 
{
    int rows = heights.size();
    int cols = heights[0].size();

    // Distance matrix: min effort to reach each cell
    vector<vector<int>> dist(rows, vector<int>(cols, INT_MAX));

    // Min-heap: {effort, row, col}
    priority_queue<vector<int>, vector<vector<int>>, greater<vector<int>>> pq;

    // Start from (0,0)
    dist[0][0] = 0;
    pq.push({0, 0, 0});

    // Directions: up, down, left, right
    int dirs[4][2] = {{1,0}, {-1,0}, {0,1}, {0,-1}};

    while (!pq.empty()) 
    {
        auto curr = pq.top();
        pq.pop();

        int effort = curr[0];
        int r = curr[1];
        int c = curr[2];

        // If destination reached
        if (r == rows - 1 && c == cols - 1) 
        {
            return effort;
        }

        // Skip outdated entries
        if (effort > dist[r][c]) 
        {
            continue;
        }

        for (auto& d : dirs) 
        {
            int nr = r + d[0];
            int nc = c + d[1];

            if (nr < 0 || nc < 0 || nr >= rows || nc >= cols) 
            {
                continue;
            }

            int newEffort = max(effort, abs(heights[r][c] - heights[nr][nc]));

            if (newEffort < dist[nr][nc]) 
            {
                dist[nr][nc] = newEffort;
                pq.push({newEffort, nr, nc});
            }
        }
    }

    return 0;
}

/// Reorder Routes to Make All Paths Lead to the City Zero

/// Space Complexity - O(V)
/// Time Complexity - O(V + E)
int minReorder(int n, vector<vector<int>>& edges)
{
    vector<int> adj[n];
    vector<int> back_adj[n];

    for(int i=0; i<edges.size(); i++)
    {
        int u = edges[i][0];
        int v = edges[i][1];

        adj[u].push_back(v);
        back_adj[v].push_back(u);
    }

    vector<bool> visited(n, false);
    visited[0] = true;

    queue<int> q;
    q.push(0);
    int count = 0;

    while(q.size() != 0)
    {
        int node = q.front();
        q.pop();

        for(auto x : adj[node])
        {
            if(visited[x] == false)
            {
                q.push(x);
                visited[x] = true;
                count++;
            }
        }

        for(auto x : back_adj[node])
        {
            if(visited[x] == false)
            {
                q.push(x);
                visited[x] = true;
            }
        }
    }
    return count;
}

/// Minimum edges to reverse to make path from a source to a destination

/// Space Complexity - O(V)
/// Time Complexity - O(ElogE)
int minEdgesToReverse(int n, vector<vector<int>>& edges, int src, int dst) 
{
    vector<vector<pair<int,int>>> adj(n);

    // Build graph
    for (auto& e : edges) 
    {
        int u = e[0];
        int v = e[1];

        adj[u].push_back({v, 0}); // original direction
        adj[v].push_back({u, 1}); // reversed edge
    }

    vector<int> dist(n, INT_MAX);
    priority_queue<pair<int,int>, vector<pair<int,int>>, greater<pair<int,int>>> pq;

    dist[src] = 0;
    pq.push({0, src});

    while (!pq.empty()) 
    {
        auto [cost, u] = pq.top();
        pq.pop();

        if (u == dst) return cost;

        if (cost > dist[u]) continue;

        for (auto [v, w] : adj[u]) 
        {
            if (dist[v] > cost + w) 
            {
                dist[v] = cost + w;
                pq.push({dist[v], v});
            }
        }
    }

    return -1; // destination not reachable
}

/// Swim in Rising Water

/// Space Complexity - O(n * n)
/// Time Complexity - O(n^2 * log(n^2))
int swimInWater(vector<vector<int>>& grid) 
{
    int n = grid.size();

    // minTime[x][y] = minimum max-height needed to reach (x,y)
    vector<vector<int>> minTime(n, vector<int>(n, INT_MAX));

    // {current max height, x, y}
    priority_queue<tuple<int,int,int>, vector<tuple<int,int,int>>, greater<>> pq;

    minTime[0][0] = grid[0][0];
    pq.push({grid[0][0], 0, 0});

    int dirs[4][2] = {{1,0}, {-1,0}, {0,1}, {0,-1}};

    while (!pq.empty()) 
    {
        auto [time, x, y] = pq.top();
        pq.pop();

        // Destination reached
        if (x == n - 1 && y == n - 1)
        {
            return time;
        }

        if (time > minTime[x][y]) continue;

        for (auto& d : dirs) 
        {
            int nx = x + d[0];
            int ny = y + d[1];

            if (nx < 0 || ny < 0 || nx >= n || ny >= n) continue;

            int newTime = max(time, grid[nx][ny]);

            if (newTime < minTime[nx][ny]) 
            {
                minTime[nx][ny] = newTime;
                pq.push({newTime, nx, ny});
            }
        }
    }

    return -1; // should never happen
}

/// Path with Maximum Probability

/// Space Complexity - O(V * E)
/// Time Complexity - O(ElogE)
double maxProbability(int n, vector<vector<int>>& edges, vector<double>& succProb, int start, int end) 
{
    vector<vector<pair<int,double>>> adj(n);

    // Build graph
    for (int i = 0; i < edges.size(); i++) 
    {
        int u = edges[i][0];
        int v = edges[i][1];
        double p = succProb[i];

        adj[u].push_back({v, p});
        adj[v].push_back({u, p});
    }

    vector<double> prob(n, 0.0);
    prob[start] = 1.0;

    // max-heap {probability, node}
    priority_queue<pair<double,int>> pq;
    pq.push({1.0, start});

    while (!pq.empty()) 
    {
        auto [currProb, u] = pq.top();
        pq.pop();

        if (u == end) return currProb;

        if (currProb < prob[u]) continue;

        for (auto& [v, p] : adj[u]) 
        {
            double newProb = currProb * p;

            if (newProb > prob[v]) {
                prob[v] = newProb;
                pq.push({newProb, v});
            }
        }
    }

    return 0.0;
}

/// Network Delay Time

/// Space Complexity - O(V)
/// Time Complexity - O(ElogE)
int networkDelayTime(vector<vector<int>>& times, int n, int k) 
{
    vector<vector<pair<int,int>>> adj(n + 1);

    // Build graph
    for (auto& t : times) 
    {
        adj[t[0]].push_back({t[1], t[2]});
    }

    vector<int> dist(n + 1, INT_MAX);
    dist[k] = 0;

    priority_queue<pair<int,int>, vector<pair<int,int>>, greater<pair<int,int>>> pq;

    pq.push({0, k});

    while (!pq.empty()) 
    {
        auto [time, u] = pq.top();
        pq.pop();

        if (time > dist[u]) continue;

        for (auto& [v, w] : adj[u]) 
        {
            if (dist[v] > time + w) 
            {
                dist[v] = time + w;
                pq.push({dist[v], v});
            }
        }
    }

    int ans = 0;
    for (int i = 1; i <= n; i++) 
    {
        if (dist[i] == INT_MAX) return -1;
        ans = max(ans, dist[i]);
    }

    return ans;
}

/// Cheapest Flights Within K Stops

/// Space Complexity - O(V * K)
/// Time Complexity - O(E log (V * K))
int findCheapestPrice(int n, vector<vector<int>>& flights, int src, int dst, int K) 
{

    vector<vector<pair<int,int>>> adj(n);
    for (auto &f : flights) 
    {
        adj[f[0]].push_back({f[1], f[2]});
    }

    // dist[node][stops] = min cost to reach node with stops
    vector<vector<int>> dist(n, vector<int>(K + 2, INT_MAX));
    dist[src][0] = 0;

    priority_queue<vector<int>, vector<vector<int>>, greater<vector<int>>> pq;
    pq.push({0, src, 0}); // cost, node, stops

    while (!pq.empty()) 
    {
        auto curr = pq.top(); pq.pop();
        int cost = curr[0];
        int node = curr[1];
        int stops = curr[2];

        if (node == dst) 
        {
            return cost;
        }

        if (stops > K) continue;

        for (auto &edge : adj[node]) 
        {
            int next = edge.first;
            int price = edge.second;

            if (cost + price < dist[next][stops + 1]) 
            {
                dist[next][stops + 1] = cost + price;
                pq.push({cost + price, next, stops + 1});
            }
        }
    }

    return -1;
}

/// Minimum Cost To Reach Destination In Time

/// Space Complexity - O(n * maxCost)
/// Time Complexity - O(E * log(n * maxCost))
int minCost(int maxTime, vector<vector<int>>& edges, vector<int>& passingFees) 
{

    int n = passingFees.size();
    vector<vector<pair<int,int>>> adj(n);

    for (auto &e : edges) 
    {
        adj[e[0]].push_back({e[1], e[2]});
        adj[e[1]].push_back({e[0], e[2]});
    }

    // dist[node][time] = min cost to reach node at exact time
    vector<vector<int>> dist(n, vector<int>(maxTime + 1, INT_MAX));

    // min-heap: cost, node, time
    priority_queue<vector<int>, vector<vector<int>>, greater<vector<int>>> pq;

    dist[0][0] = passingFees[0];
    pq.push({passingFees[0], 0, 0});

    while (!pq.empty()) 
    {
        auto cur = pq.top(); pq.pop();
        int cost = cur[0];
        int node = cur[1];
        int time = cur[2];

        if (node == n - 1) return cost;

        if (cost > dist[node][time]) continue;

        for (auto &edge : adj[node]) 
        {
            int next = edge.first;
            int t = edge.second;

            if (time + t > maxTime) continue;

            int newCost = cost + passingFees[next];
            int newTime = time + t;

            if (newCost < dist[next][newTime]) 
            {
                dist[next][newTime] = newCost;
                pq.push({newCost, next, newTime});
            }
        }
    }

    return -1;
}

/// Shortest Path with K obstacles

/// Space Complexity - O(m * n * k)
/// Time Complexity - O(m * n * k * log(m*n*k))
int shortestPath(vector<vector<int>>& grid, int k)
{
    int m = grid.size(), n = grid[0].size();

    // dist[x][y][used] = min steps
    vector<vector<vector<int>>> dist(m, vector<vector<int>>(n, vector<int>(k + 1, INT_MAX)));

    // min-heap: steps, x, y, used
    priority_queue<vector<int>, vector<vector<int>>, greater<vector<int>>> pq;

    dist[0][0][0] = 0;
    pq.push({0, 0, 0, 0});

    int dirs[4][2] = {{1,0},{-1,0},{0,1},{0,-1}};

    while (!pq.empty()) 
    {
        auto cur = pq.top();
        pq.pop();

        int steps = cur[0];
        int x = cur[1];
        int y = cur[2];
        int used = cur[3];

        // Destination reached
        if (x == m - 1 && y == n - 1)
        {
            return steps;
        }

        // Skip outdated states
        if (steps > dist[x][y][used])
            continue;

        for (auto &d : dirs) 
        {
            int nx = x + d[0];
            int ny = y + d[1];

            if (nx < 0 || ny < 0 || nx >= m || ny >= n)
            {
                continue;
            }

            int newUsed = used + grid[nx][ny];
            if (newUsed > k) continue;

            if (dist[nx][ny][newUsed] > steps + 1) 
            {
                dist[nx][ny][newUsed] = steps + 1;
                pq.push({steps + 1, nx, ny, newUsed});
            }
        }
    }

    return -1;
}

/// Find All People With Secret

/// Space Complexity - O(m + n)
/// Time Complexity - O((n + m) log n)

/// Modified Dijkstra Solution
vector<int> findAllPeople(int n, vector<vector<int>>& meetings, int firstPerson) 
{
    vector<vector<pair<int,int>>> adj(n);

    // Build graph
    for (auto &m : meetings) 
    {
        int u = m[0], v = m[1], t = m[2];
        adj[u].push_back({v, t});
        adj[v].push_back({u, t});
    }

    // time[i] = earliest time person i learns secret
    vector<int> time(n, INT_MAX);
    time[0] = 0;
    time[firstPerson] = 0;

    // Min-heap: {time, person}
    priority_queue<pair<int,int>, vector<pair<int,int>>, greater<>> pq;
    pq.push({0, 0});
    pq.push({0, firstPerson});

    while (!pq.empty()) 
    {
        auto [curTime, u] = pq.top();
        pq.pop();

        // Skip outdated entries
        if (curTime > time[u]) continue;

        for (auto &[v, meetTime] : adj[u]) 
        {
            // Can u pass secret at this meeting?
            if (curTime <= meetTime && meetTime < time[v]) 
            {
                time[v] = meetTime;
                pq.push({meetTime, v});
            }
        }
    }

    // Collect all people who know the secret
    vector<int> ans;
    for (int i = 0; i < n; i++) 
    {
        if (time[i] != INT_MAX)
        {
            ans.push_back(i);
        }
    }

    return ans;
}

/// The Time When the Network Becomes Idle

/// Space Complexity - O(edges + nodes) 
/// Time Complexity - O((edges + nodes)log(nodes)) 
int networkBecomesIdle(vector<vector<int>>& edges, vector<int>& patience) 
{
    int n = patience.size();

    // Build adjacency list
    vector<vector<int>> adj(n);
    for (auto &e : edges) 
    {
        adj[e[0]].push_back(e[1]);
        adj[e[1]].push_back(e[0]);
    }

    // Distance from node 0 (Dijkstra / BFS works since unweighted)
    vector<int> dist(n, INT_MAX);
    dist[0] = 0;

    priority_queue<pair<int,int>, vector<pair<int,int>>, greater<pair<int,int>>> pq;
    pq.push({0, 0}); // {distance, node}

    while (!pq.empty()) 
    {
        auto [d, u] = pq.top(); pq.pop();

        if (d > dist[u]) continue; // already found shorter path

        for (int v : adj[u]) 
        {
            if (dist[v] > dist[u] + 1) 
            {
                dist[v] = dist[u] + 1;
                pq.push({dist[v], v});
            }
        }
    }

    int ans = 0;
    for (int i = 1; i < n; i++) 
    {
        int round_trip = 2 * dist[i];
        int last_send = ((round_trip - 1) / patience[i]) * patience[i];
        int time_idle_for_i = last_send + round_trip;
        ans = max(ans, time_idle_for_i);
    }

    return ans + 1; // +1 because network becomes idle after last message returns
}

/// Modify Graph Edge Weights

/// Space Complexity - O(V) 
/// Time Complexity - O(ElogE)
int dijkstra(int start, int end, int n, vector<vector<pair<int, int>>>& graph) 
{
    vector<int> dist(n, INT_MAX);
    dist[start] = 0;
    priority_queue<pair<int, int>, vector<pair<int, int>>, greater<>> pq;
    pq.push({0, start});

    while (!pq.empty()) 
    {
        auto [d, u] = pq.top();
        pq.pop();
        
        if (d > dist[u]) continue;
        if (u == end) break;
        
        for (auto [v, w] : graph[u])
        {
            if (dist[u] + w < dist[v]) 
            {
                dist[v] = dist[u] + w;
                pq.push({dist[v], v});
            }
        }
    }
    return dist[end];
}

vector<vector<int>> modifiedGraphEdges(int n, vector<vector<int>>& edges, int source, int destination, int target) 
{
    const int MAX_VALUE = 2e9;

    vector<vector<pair<int, int>>> adj(n);
        
    for(auto& edge : edges) 
    {
        if(edge[2] != -1) 
        {
            adj[edge[0]].push_back({edge[1], edge[2]});
            adj[edge[1]].push_back({edge[0], edge[2]});
        }
    }

    int shortestDist = getShortestDistance(source, destination, n, adj);

    if (shortestDist < target) 
    {
        return {}; 
    }

    bool matchedTarget = (shortestDist == target);

    for(auto& edge : edges)
    {
        if(edge[2] == -1) 
        {
            edge[2] = (matchedTarget == true) ? MAX_VALUE : 1; 

            vector<vector<pair<int, int>>> newAdj(n);
            for (auto& e : edges) 
            {
                if (e[2] != -1) 
                {
                    newAdj[e[0]].push_back({e[1], e[2]});
                    newAdj[e[1]].push_back({e[0], e[2]});
                }
            }

            if(matchedTarget != true) 
            {
                int newShortestDist = getShortestDistance(n, newAdj, source, destination);

                if(newShortestDist <= target) 
                {
                    matchedTarget = true;
                    edge[2] += (target - newShortestDist);
                }
            }   
        }
    }

    if(matchedTarget == false) 
    {
        return {};
    }
    return edges;    
}

/// Bell Man Ford Algorithm (can handle negative weight edges)

/// Space Complexity - O(V)
/// Time Complexity - O(V * E)
vector<int> bellmanFord(int V, vector<vector<pair<int,int>>> &adj, int src) 
{
    const int INF = 1e9;
    vector<int> dist(V, INF);
    dist[src] = 0;

    // Relax all edges V-1 times
    for (int i = 1; i <= V - 1; i++) 
    {
        for (int u = 0; u < V; u++) 
        {
            if (dist[u] == INF) continue;
            for (auto &edge : adj[u]) 
            {
                int v = edge.first;
                int wt = edge.second;
                if (dist[u] + wt < dist[v]) 
                {
                    dist[v] = dist[u] + wt;
                }
            }
        }
    }

    // Check for negative weight cycle
    for (int u = 0; u < V; u++) {

        if (dist[u] == INF) continue;
        for (auto &edge : adj[u]) 
        {
            int v = edge.first;
            int wt = edge.second;
            if (dist[u] + wt < dist[v]) 
            {
                // Convention: return {-1} if negative cycle exists
                return {-1};
            }
        }
    }

    return dist;
}

/// Floyd Warshall Algorithm (Minimum distance between every pair of vertices)

/// Space Complexity - O(n^2)
/// Time Complexity - O(n^3)
void floydWarshall(vector<vector<int>> &dist, int V) 
{
    const int INF = 1e9;

    // Using each vertex as an intermediate
    for (int k = 0; k < V; k++) 
    {
        for (int i = 0; i < V; i++) 
        {
            for (int j = 0; j < V; j++) 
            {
                if (dist[i][k] == INF || dist[k][j] == INF)
                {
                    continue;
                }
                dist[i][j] = min(dist[i][j], dist[i][k] + dist[k][j]);
            }
        }
    }
}

/// Minimum Cost to Convert String I

/// Space Complexity - O(n^2)
/// Time Complexity - O(n^3)
long long minimumCost(string source, string target, vector<char>& original, vector<char>& changed, vector<int>& cost) 
{
    const long long INF = 1e18;
    const int ALPHABET_SIZE = 26;

    // Distance matrix: dist[i][j] = minimum cost to convert char i -> char j
    vector<vector<long long>> dist(ALPHABET_SIZE, vector<long long>(ALPHABET_SIZE, INF));

    // Cost to convert a character to itself is zero
    for (int i = 0; i < ALPHABET_SIZE; ++i) 
    {
        dist[i][i] = 0;
    }

    // Initialize direct conversion costs
    for (int i = 0; i < original.size(); ++i) 
    {
        int from = original[i] - 'a';
        int to   = changed[i] - 'a';
        dist[from][to] = min(dist[from][to], (long long) cost[i]);
    }

    // Floyd–Warshall to compute all-pairs shortest paths
    for (int via = 0; via < ALPHABET_SIZE; ++via) 
    {
        for (int from = 0; from < ALPHABET_SIZE; ++from) 
        {
            if (dist[from][via] == INF) continue;
            for (int to = 0; to < ALPHABET_SIZE; ++to) 
            {
                if (dist[via][to] == INF) continue;
                dist[from][to] = min(dist[from][to], dist[from][via] + dist[via][to]);
            }
        }
    }

    // Calculate total minimum cost
    long long totalCost = 0;

    for (int i = 0; i < source.size(); ++i) 
    {
        int from = source[i] - 'a';
        int to   = target[i] - 'a';

        if (from == to) continue;

        if (dist[from][to] == INF) 
        {
            // Conversion is impossible
            return -1;
        }

        totalCost += dist[from][to];
    }

    return totalCost;
}

/// Course Schedule IV

/// Space Complexity - O(n)
/// Time Complexity - O(n^3)
vector<bool> checkIfPrerequisite(int n, vector<vector<int>>& prerequisites, vector<vector<int>>& queries) 
{

    vector<vector<bool>> reach(n, vector<bool>(n, false));

    // Direct prerequisites
    for (auto& p : prerequisites) 
    {
        reach[p[0]][p[1]] = true;
    }

    // Floyd–Warshall for transitive closure
    for (int k = 0; k < n; k++) 
    {
        for (int i = 0; i < n; i++) 
        {
            if (!reach[i][k]) continue; // optimization
            for (int j = 0; j < n; j++) 
            {
                if (reach[k][j]) 
                {
                    reach[i][j] = true;
                }
            }
        }
    }

    // Answer queries
    vector<bool> ans;
    for (auto& q : queries) 
    {
        ans.push_back(reach[q[0]][q[1]]);
    }

    return ans;
}

/// Evaluate Division

/// Space Complexity - O(V + graphSpace)
/// Time Complexity - O(Q * (E + V))
vector<double> calcEquation(vector<vector<string>>& equations, vector<double>& values, vector<vector<string>>& queries) 
{

    unordered_map<string, int> id;
    int idx = 0;

    // Assign ids
    for (auto& eq : equations) 
    {
        if (!id.count(eq[0])) id[eq[0]] = idx++;
        if (!id.count(eq[1])) id[eq[1]] = idx++;
    }

    int n = idx;
    vector<vector<double>> dp(n, vector<double>(n, -1.0));

    // Init self
    for (int i = 0; i < n; i++)
    {
        dp[i][i] = 1.0;
    }

    // Direct equations
    for (int i = 0; i < equations.size(); i++) 
    {
        int u = id[equations[i][0]];
        int v = id[equations[i][1]];
        dp[u][v] = values[i];
        dp[v][u] = 1.0 / values[i];
    }

    // Floyd–Warshall
    for (int k = 0; k < n; k++) 
    {
        for (int i = 0; i < n; i++) 
        {
            if (dp[i][k] < 0) continue;
            for (int j = 0; j < n; j++) 
            {
                if (dp[k][j] < 0) continue;
                dp[i][j] = dp[i][k] * dp[k][j];
            }
        }
    }

    // Answer queries
    vector<double> ans;
    for (auto& q : queries) 
    {
        if (!id.count(q[0]) || !id.count(q[1])) 
        {
            ans.push_back(-1.0);
        } 
        else 
        {
            ans.push_back(dp[id[q[0]]][id[q[1]]]);
        }
    }

    return ans;
}

/// Find the City With the Smallest Number of Neighbors at a Threshold Distance

/// Space Complexity - O(n^2)
/// Time Complexity - O(n^3)
int findTheCity(int n, vector<vector<int>>& edges, int dist)
{
    vector<vector<int>> adj(n, vector<int>(n, INT_MAX));

    for(auto it : edges)
    {
        int u = it[0];
        int v = it[1];
        adj[u][v] = it[2];
        adj[v][u] = it[2];
    }

    for(int i = 0; i<n; i++)
    {
        adj[i][i] = 0;
    }

    for(int k=0; k<n; k++)
    {
        for(int i=0; i<n; i++)
        {
            for(int j=0; j<n; j++)
            {
                if(i == k || j == k || adj[i][k] == INT_MAX || adj[k][j] == INT_MAX)
                {
                    continue;
                }
                else
                {
                    adj[i][j] = min(adj[i][j], adj[i][k] + adj[k][j]);
                }
            }
        }
    }

    int city = -1;
    int min_cities = n;
    for(int i=0; i<n; i++)
    {
        int count = 0;
        for(int j=0; j<n; j++)
        {
            if(adj[i][j] <= dist)
            {
                count++;
            }
        }
        if(count <= min_cities)
        {
            min_cities = count;
            city = i;
        }
    }
    return city;
}

/// Minimum Cost Tree From Leaf Values

/// Space Complexity - O(n * n) 
/// Time Complexity - O(n) 

/// DP solution
pair<int, int> computeMinSum(const vector<int>& arr, int start, int end, vector<vector<pair<int,int>>>& memo) 
{
    // Base case: single leaf node, no non-leaf sum, max leaf = arr[start]
    if (start == end) 
    {
        return {0, arr[start]};
    }

    // If already computed, return the stored value
    if (memo[start][end].first != -1) 
    {
        return memo[start][end];
    }

    int minSum = INT_MAX;
    int maxLeafValue = 0;

    // Try splitting the array at every possible point
    for (int split = start; split < end; ++split) 
    {
        // Compute left and right subtrees recursively
        pair<int,int> left = computeMinSum(arr, start, split, memo);
        pair<int,int> right = computeMinSum(arr, split + 1, end, memo);

        // Current non-leaf sum = left sum + right sum + product of max leaves
        int currentSum = left.first + right.first + (left.second * right.second);
        int currentMaxLeaf = max(left.second, right.second);

        // Update minimum sum if current split gives a smaller sum
        if (currentSum < minSum) 
        {
            minSum = currentSum;
            maxLeafValue = currentMaxLeaf;
        }
    }

    // Memoize the result for this subarray
    return memo[start][end] = {minSum, maxLeafValue};
}

/// Stack Solution
int mctFromLeafValues(vector<int>& arr) 
{
    int result = 0;
    stack<int> st;
    st.push(INT_MAX); // sentinel so stack is never empty

    for (int a : arr) 
    {
        // While current element is >= top of stack
        while (st.top() <= a) 
        {
            int mid = st.top();  // The smaller element in middle
            st.pop();
            // Merge mid with the smaller of its neighbors
            result += mid * min(st.top(), a);
        }
        st.push(a);
    }

    // Merge remaining elements from right to left
    int first = st.top(); st.pop();
    while (st.size() > 1) 
    { // leave sentinel
        result += first * st.top();
        first = st.top();
        st.pop();
    }

    return result;
}

/// Water Connection Problem

/// Space Complexity - O(V)
/// Time Complexity - O(V + E)
void Get_Connected_Houses(int V, vector<pair<int,int>> adj[], vector<bool>& visit, int& endNode, int& minWt)
{
    visit[V] = true;
    for(auto it : adj[V])
    {
        if(visit[it.first] == false)
        {
            minWt = min(minWt, it.second);
            endNode = it.first;
            Get_Connected_Houses(it.first, adj, visit, endNode, minWt);
        }
    }
}

vector<vector<int>> solve(int n, int p, vector<int> a, vector<int> b, vector<int> d)
{
    vector<pair<int,int>> adj[n + 1];
    vector<int> indegree(n + 1, 0);

    for(int i=0; i<p; i++)
    {
        int u = a[i];
        int v = b[i];
        int wt = d[i];
        adj[u].push_back({v, wt});
        indegree[v]++;
    }

    vector<vector<int>> ans;
    vector<bool> visit(n + 1, false);

    for(int i=1; i<=n; i++)
    {
        int endNode = -1;
        int minWt = INT_MAX;
        if(visit[i] == false && indegree[i] == 0 && adj[i].size() > 0)
        {
            Get_Connected_Houses(i, adj, visit, endNode, minWt);
            ans.push_back({i, endNode, minWt});
        }
    }

    return ans;
}

/// Minimum Time to Collect All Apples in a Tree

/// Space Complexity - O(V)
/// Time Complexity - O(E + V)
int dist = 0;
bool Get_Minimum_Time_Collect_Apples(int V, vector<vector<int>>& adj, vector<bool>& hasApple, int par)
{
    bool flag = false;
    for(auto x : adj[V])
    {
        if(x != par)
        {
            if(Get_Minimum_Time_Collect_Apples(x, adj, hasApple, V) == true)
            {
                dist += 2;
                flag = true;
            }
        }
    }
    if(hasApple[V] == true || flag == true)
    {
        return true;
    }
    return false;
}

int minTime(int n, vector<vector<int>>& edges, vector<bool>& hasApple)
{
    vector<vector<int>> adj(n + 1);
    for(int i=0; i<edges.size(); i++)
    {
        int u = edges[i][0];
        int v = edges[i][1];
        adj[u].push_back(v);
        adj[v].push_back(u);
    }
    Get_Minimum_Time_Collect_Apples(0, adj, hasApple, 0);
    return dist;
}

/// Maximal Network Rank

/// Space Complexity - O(V + 2 * E)
/// Time Complexity - O(V^2)
int maximalNetworkRank(int n, vector<vector<int>>& roads) 
{
    vector<int> degree(n, 0);
    vector<vector<bool>> connected(n, vector<bool>(n, false));

    // Build degree and adjacency info
    for (auto& r : roads) 
    {
        int u = r[0], v = r[1];
        degree[u]++;
        degree[v]++;
        connected[u][v] = true;
        connected[v][u] = true;
    }

    int ans = 0;

    // Check all pairs
    for (int i = 0; i < n; i++) 
    {
        for (int j = i + 1; j < n; j++) 
        {
            int rank = degree[i] + degree[j];
            if (connected[i][j]) rank--;
            ans = max(ans, rank);
        }
    }

    return ans;
}

/// Restore the Array From Adjacent Pairs

/// Space Complexity - O(V)
/// Time Complexity - O(E + V)
void Get_All_Nodes(int V, unordered_map<int,vector<int>>& mp, unordered_set<int>& st, vector<int>& res)
{
    res.push_back(V);
    st.insert(V);
    for(auto& x : mp[V])
    {
        if(st.find(x) == st.end())
        {
            Get_All_Nodes(x, mp, st, res);
        }
    }
}

vector<int> restoreArray(vector<vector<int>>& adj_pairs)
{
	unordered_map<int,vector<int>> mp;
	for(auto& x : adj_pairs)
    {
		mp[x[0]].push_back(x[1]);
		mp[x[1]].push_back(x[0]);
	}

	vector<int> res;

	for(auto& x : mp)
    {
        unordered_set<int> st;
		if(x.second.size() == 1)
        {
            Get_All_Nodes(x.first, mp, st, res);
            break;
		}
	}
	return res;
}

/// Detonate the Maximum Bombs

/// Space Complexity - O(V + E)
/// Time Complexity - O(V^2 + V + E)
vector<vector<int>> graph;
vector<bool> visited;

void dfs(int u) 
{
    visited[u] = true;
    for (int v : graph[u]) 
    {
        if (!visited[v]) 
        {
            dfs(v);
        }
    }
}

int maximumDetonation(vector<vector<int>>& bombs) 
{
    int n = bombs.size();
    graph.assign(n, {});

    // Build directed graph
    for (int i = 0; i < n; i++) 
    {
        long long x1 = bombs[i][0];
        long long y1 = bombs[i][1];
        long long r1 = bombs[i][2];

        for (int j = 0; j < n; j++) 
        {
            if (i == j) continue;

            long long x2 = bombs[j][0];
            long long y2 = bombs[j][1];

            long long dx = x1 - x2;
            long long dy = y1 - y2;

            // Compare squared distance
            if (dx * dx + dy * dy <= r1 * r1) 
            {
                graph[i].push_back(j);
            }
        }
    }

    int ans = 0;

    // Try each bomb as starting point
    for (int i = 0; i < n; i++) 
    {
        visited.assign(n, false);
        dfs(i);

        int count = 0;
        for (bool b : visited)
            if (b) count++;

        ans = max(ans, count);
    }

    return ans;
}

/// Find Closest Node to Given Two Nodes

/// Space Complexity - O(V)
/// Time Complexity - O(V + E)
vector<int> getDist(int start, vector<int>& edges) 
{
    int n = edges.size();
    vector<int> dist(n, -1);

    int curr = start;
    int d = 0;

    while (curr != -1 && dist[curr] == -1) 
    {
        dist[curr] = d++;
        curr = edges[curr];
    }

    return dist;
}

int closestMeetingNode(vector<int>& edges, int node1, int node2) 
{
    vector<int> dist1 = getDist(node1, edges);
    vector<int> dist2 = getDist(node2, edges);

    int ans = -1;
    int minMaxDist = INT_MAX;

    for (int i = 0; i < edges.size(); i++) 
    {
        if (dist1[i] != -1 && dist2[i] != -1) 
        {
            int currMax = max(dist1[i], dist2[i]);
            if (currMax < minMaxDist) 
            {
                minMaxDist = currMax;
                ans = i;
            }
        }
    }

    return ans;
}

/// Longest Cycle in a Graph

/// Space Complexity - O(V)
/// Time Complexity - O(V)
int dfs(int node, vector<vector<int>>& adj, vector<bool>& visited, vector<int>& dist) 
{
    visited[node] = true;
    int tempAns = -1;
    for (int nbr : adj[node]) 
    {
        if (!visited[nbr]) 
        {
            dist[nbr] = dist[node] + 1;
            tempAns = max(tempAns, dfs(nbr, adj, visited, dist));
        } 
        else if (dist[nbr] != -1) 
        {
            tempAns = max(tempAns, dist[node] - dist[nbr] + 1);
        }
    }
    dist[node] = -1;
    return tempAns;
}

int longestCycle(vector<vector<int>>& adj) 
{
    int V = adj.size();
    vector<bool> visited(V, false);
    vector<int> dist(V, -1);

    int ans = -1;

    for (int i = 0; i < V; i++) 
    {
        if (!visited[i]) 
        {
            dist[i] = 0;
            ans = max(ans, dfs(i, adj, visited, dist));
        }
    }
    return ans;
}

/// Largest Sum Cycle

/// Space Complexity - O(V)
/// Time Complexity - O(V)
long long res = -1;

void Get_Maximum_Cycle(int V, vector<int>& Edge, vector<bool>& visited, vector<bool>& order)
{
    if(V != -1)
    {
        if(visited[V] == false)
        {
            visited[V] = true;
            order[V] = true;
            Get_Maximum_Cycle(Edge[V], Edge, visited, order);
        }
        else if(order[V] == true)
        {
            int curr_ver = V;
            long long temp_sum = 0;
            do
            {
                temp_sum += curr_ver;
                curr_ver = Edge[curr_ver];
            }
            while(curr_ver != V);
            res = max(res, temp_sum);
        }
        order[V] = false;
    }
}

long long largestSumCycle(int N, vector<int> Edge)
{
    vector<bool> visited(N, false);
    vector<bool> order(N, false);

    for(int i=0; i<N; i++)
    {
        if(visited[i] == false)
        {
            Get_Maximum_Cycle(i, Edge, visited, order);
        }
    }
    return res;
}

/// Minimum Score After Removals on a Tree

/// Space Complexity - O(n^2) 
/// Time Complexity - O(n^2) 
void minimumScoreDFS(int node, int parent, vector<int>& nums, vector<vector<int>>& graph, vector<int>& subtreeXor, vector<unordered_set<int>>& descendants) 
{
    subtreeXor[node] = nums[node];
    descendants[node].insert(node);

    for (int neighbor : graph[node]) 
    {
        if (neighbor != parent) 
        {
            minimumScoreDFS(neighbor, node, nums, graph, subtreeXor, descendants);
            subtreeXor[node] ^= subtreeXor[neighbor];

            // Merge descendant sets
            descendants[node].insert(descendants[neighbor].begin(), descendants[neighbor].end());
        }
    }
}

int minimumScore(vector<int>& nums, vector<vector<int>>& edges) 
{
    int n = nums.size();

    vector<vector<int>> graph(n);
    vector<int> subtreeXor(n, 0);
    vector<unordered_set<int>> descendants(n);

    // Build graph
    for (auto& edge : edges) 
    {
        graph[edge[0]].push_back(edge[1]);
        graph[edge[1]].push_back(edge[0]);
    }

    // DFS from root (0)
    minimumScoreDFS(0, -1, nums, graph, subtreeXor, descendants);

    int totalXor = subtreeXor[0];
    int minScore = INT_MAX;

    // Try removing two edges (i, j)
    for (int i = 1; i < n; i++) 
    {
        for (int j = i + 1; j < n; j++) 
        {
            int xorI = subtreeXor[i];
            int xorJ = subtreeXor[j];

            int val1, val2, val3;

            if (descendants[i].count(j)) 
            {
                // j is inside subtree of i
                val1 = xorJ;
                val2 = xorI ^ xorJ;
                val3 = totalXor ^ xorI;
            }
            else if (descendants[j].count(i)) 
            {
                // i is inside subtree of j
                val1 = xorI;
                val2 = xorJ ^ xorI;
                val3 = totalXor ^ xorJ;
            }
            else 
            {
                // independent subtrees
                val1 = xorI;
                val2 = xorJ;
                val3 = totalXor ^ xorI ^ xorJ;
            }

            int mx = max({val1, val2, val3});
            int mn = min({val1, val2, val3});
            minScore = min(minScore, mx - mn);
        }
    }

    return minScore;
}

/// Minimize the Total Price of the Trips

/// Space Complexity - O(n) 
/// Time Complexity - O(n)
bool totalNodesInTripPathOccured(int U, int V, int parent, vector<int>& count, vector<int> tree[]) 
{
    if (U == V) 
    {
        count[U]++;
        return true;
    }
        
    for (int node : tree[U]) 
    {
        if (node != parent)
        {
            if (totalNodesInTripPathOccured(node, V, U, count, tree)) 
            {
                count[U]++;
                return true;
            }
        }
    }

    return false;
}

pair<long long, long long> minimumTotalPrice_DP(int U, int parent, vector<int>& count, vector<int>& price, vector<int> tree[]) 
{
    long long notHalved = (long long)count[U] * price[U];         
    long long halved = (long long)count[U] * price[U] / 2;        

    for (int node : tree[U]) 
    {
        if (node != parent)
        {
            auto [childNotHalved, childHalved] = minimumTotalPrice_DP(node, U, count, price, tree);
            notHalved += min(childNotHalved, childHalved);            
            halved += childNotHalved;                               
        }
    }
    return {notHalved, halved};
}

int minimumTotalPrice(int n, vector<vector<int>>& edges, vector<int>& price, vector<vector<int>>& trips) 
{
    vector<int> tree[n];
    vector<int> count(n, 0);

    for(auto& e : edges) 
    {
        tree[e[0]].push_back(e[1]);
        tree[e[1]].push_back(e[0]);
    }

    for (auto& trip : trips) 
    {
        totalNodesInTripPathOccured(trip[0], trip[1], -1, count, tree);
    }

    auto [costIfNotHalved, costIfHalved] = minimumTotalPrice_DP(0, -1, count, price, tree);
    return min(costIfNotHalved, costIfHalved);
}

/// Maximum Candies You Can Get from Boxes

/// Space Complexity - O(n) 
/// Time Complexity - O(n)
int maxCandiesDFS(int box, vector<int>& status, vector<int>& candies, vector<vector<int>>& keys, vector<vector<int>>& containedBoxes, 
    unordered_set<int>& visited, unordered_set<int>& foundBoxes) 
{
    // Already processed this box
    if (visited.count(box)) 
    {
        return 0;
    }

    // Box is closed, remember it and stop
    if (status[box] == 0) 
    {
        foundBoxes.insert(box);
        return 0;
    }

    visited.insert(box);
    int candiesCollected = candies[box];

    // Open contained boxes
    for (int innerBox : containedBoxes[box]) 
    {
        candiesCollected += maxCandiesDFS(innerBox, status, candies, keys, containedBoxes, visited, foundBoxes);
    }

    // Use keys found in this box
    for (int boxKey : keys[box]) 
    {
        status[boxKey] = 1;  // unlock the box

        // If we already found this box earlier, process it now
        if (foundBoxes.count(boxKey)) 
        {
            candiesCollected += maxCandiesDFS(boxKey, status, candies, keys, containedBoxes, visited, foundBoxes);
        }
    }

    return candiesCollected;
}

/// Maximum Score After Applying Operations on a Tree

/// Space Complexity - O(n)
/// Time Complexity - O(n)
long long dfs(int u, int p, vector<int>& nodeValues, vector<vector<int>>& adjacencyList) 
{
    long long sumKeep = 0;
    bool isLeaf = true;
    for (int v : adjacencyList[u]) 
    {
        if (v == p) continue;
        isLeaf = false;
        sumKeep += dfs(v, u, nodeValues, adjacencyList);
    }
    if (isLeaf) return nodeValues[u];
    return min<long long>(nodeValues[u], sumKeep);
}

long long maximumScoreAfterOperations(vector<vector<int>>& edges, vector<int>& nodeValues) 
{
    int numNodes = nodeValues.size();
    vector<vector<int>> adjacencyList(numNodes);

    for (const auto& edge : edges) {
        int u = edge[0], v = edge[1];
        adjacencyList[u].push_back(v);
        adjacencyList[v].push_back(u);
    }

    long long totalValueSum = 0;
    for (int value : nodeValues) 
    {
        totalValueSum += value;
    }

    long long subtractedValue = dfs(0, -1, nodeValues, adjacencyList);
    return totalValueSum - subtractedValue;
}

/// Find the Maximum Sum of Node Values

/// Space Complexity - O(1)
/// Time Complexity - O(n)
long long maximumValueSum(vector<int>& nums, int k, vector<vector<int>>& edges) 
{
    long long totalSum = 0;
    int xorCount = 0;
    long long minLoss = LLONG_MAX;

    for (int num : nums) 
    {
        int xorValue = num ^ k;

        if (xorValue > num) 
        {
            xorCount++;
            totalSum += xorValue;
        } 
        else 
        {
            totalSum += num;
        }

        minLoss = min(minLoss, (long long)abs(num - xorValue));
    }

    if (xorCount % 2 == 0)
        return totalSum;

    return totalSum - minLoss;
}


/// Maximize the Number of Target Nodes After Connecting Trees I

/// Space Complexity - O(nodes1 + edges1 + nodes2 + edges2) 
/// Time Complexity - O(nodes1 + nodes2)
vector<vector<int>> buildList(const vector<vector<int>>& edges) 
{
    vector<vector<int>> adj(edges.size() + 1);
    for (auto &e : edges) 
    {
        adj[e[0]].push_back(e[1]);
        adj[e[1]].push_back(e[0]);
    }
    return adj;
}

int maxTargetNodes_DFS(vector<vector<int>>& adj, int U, int k, vector<bool>& visited) 
{
    if (k < 0 || visited[U]) return 0;

    visited[U] = true;
    int count = 1;

    for (int V : adj[U])
    {
        count += maxTargetNodes_DFS(adj, V, k - 1, visited);
    }

    return count;
}

vector<int> maxTargetNodes(vector<vector<int>>& edges1, vector<vector<int>>& edges2, int k) 
{
    vector<vector<int>> adj1 = buildList(edges1);
    vector<vector<int>> adj2 = buildList(edges2);

    int n = adj1.size();  // Number of nodes in tree1
    int m = adj2.size();  // Number of nodes in tree2

    vector<int> res(n);
    int maxiB = 0;

    for(int i = 0; i < m; i++)
    {
        vector<bool> visitedB(m, false);
        maxiB = max(maxiB, maxTargetNodes_DFS(adj2, i, k - 1, visitedB));
    }

    for(int i = 0; i < n; i++)
    {
        vector<bool> visitedA(n, false);
        res[i] = maxTargetNodes_DFS(adj1, i, k, visitedA) + maxiB;
    }

    return res;
}

/// Most Profitable Path in a Tree

/// Space Complexity - O(n) 
/// Time Complexity - O(n)
vector<vector<int>> adj;
vector<int> bobTime;
int ans = INT_MIN;

// Step 1: DFS for Bob
bool dfsBob(int node, int parent, int time) 
{
    bobTime[node] = time;
    if (node == 0) return true;

    for (int nei : adj[node]) 
    {
        if (nei == parent) continue;
        if (dfsBob(nei, node, time + 1))
        {
            return true;
        }
    }

    bobTime[node] = -1; // not on Bob's path
    return false;
}

void dfsAlice(int node, int parent, int time, int profit, vector<int>& amount) 
{
    // Decide profit at this node
    if (bobTime[node] == -1 || time < bobTime[node])
    {
        profit += amount[node];
    }
    else if (time == bobTime[node])
    {
        profit += amount[node] / 2;
    }

    bool isLeaf = true;
    for (int nei : adj[node]) 
    {
        if (nei != parent) 
        {
            isLeaf = false;
            break;
        }
    }

    if (isLeaf) 
    {
        ans = max(ans, profit);
        return;
    }
}

int mostProfitablePath(vector<vector<int>>& edges, int bob, vector<int>& amount) 
{
    int n = amount.size();
    adj.resize(n);
    bobTime.assign(n, -1);

    // Build tree
    for (auto &e : edges) {
        adj[e[0]].push_back(e[1]);
        adj[e[1]].push_back(e[0]);
    }

    // Run both DFS
    dfsBob(bob, -1, 0);
    dfsAlice(0, -1, 0, 0, amount);

    return ans;
}

/// Two Jugs Problem

/// Space Complexity - O(jug1 * jug2) 
/// Time Complexity - O(jug1 * jug2)
bool canMeasureWater(int jug1, int jug2, int target) 
{

    if (jug1 + jug2 < target)
    {
        return false;
    }
        
    queue<pair<int, int>> q;
    q.push({0, 0}); 

    set<pair<int, int>> st;
    st.insert({0, 0}); 

    while (!q.empty())
    {
        int J1 = q.front().first;
        int J2 = q.front().second;
        q.pop();

        if(J1 + J2 == target || J1 == target || J2 == target)
        {
            return true;
        }
        
        // **1. Empty jug1 into jug2**
        int J1new = J1 - min(J1, jug2 - J2);
        int J2new = J2 + min(J1, jug2 - J2);
        if (st.find({J1new, J2new}) == st.end())
        {
            st.insert({J1new, J2new});
            q.push({J1new, J2new});
        }

        // **2. Empty jug2 into jug1**
        J1new = J1 + min(jug1 - J1, J2);
        J2new = J2 - min(jug1 - J1, J2);
        if (st.find({J1new, J2new}) == st.end())
        {
            st.insert({J1new, J2new});
            q.push({J1new, J2new});
        }

        // **3. Fill jug1 completely**
        J1new = jug1;
        J2new = J2;
        if (st.find({J1new, J2new}) == st.end())
        {
            st.insert({J1new, J2new});
            q.push({J1new, J2new});
        }

        // **4. Fill jug2 completely**
        J1new = J1;
        J2new = jug2;
        if (st.find({J1new, J2new}) == st.end())
        {
            st.insert({J1new, J2new});
            q.push({J1new, J2new});
        }

        // **5. Empty jug1**
        J1new = 0;
        J2new = J2;
        if (st.find({J1new, J2new}) == st.end())
        {
            st.insert({J1new, J2new});
            q.push({J1new, J2new});
        }

        // **6. Empty jug2**
        J1new = J1;
        J2new = 0;
        if (st.find({J1new, J2new}) == st.end())
        {
            st.insert({J1new, J2new});
            q.push({J1new, J2new});
        }
    }        

    return false;
}

/// Count Pairs of Connectable Servers in a Weighted Tree Network

/// Space Complexity - O(nodes + nodes + (nodes + 2 * edges))
/// Time Complexity - O(nodes * nodes)
int getAllNodesCanBeConnectedToServer(int rootNode, int parentNode, int currDistance, vector<vector<pair<int, int>>>& graph, int& signalSpeed)
{
    int countOfNodes = (currDistance % signalSpeed) ? 0 : 1;      
    
    for(auto x : graph[rootNode])
    {   
        int nextNode = x.first;
        int dist = x.second;        
        if(nextNode != parentNode)
        {
            countOfNodes += getAllNodesCanBeConnectedToServer(nextNode, rootNode, currDistance + dist, graph, signalSpeed);
        }
    }
    return countOfNodes;
}
    
vector<long long> countPairsOfConnectableServers(vector<vector<int>>& edges, int signalSpeed) 
{
    int n = edges.size() + 1;

    vector<vector<pair<int,int>>> adj(n);
    for (auto &e : edges)
     {
        int u = e[0], v = e[1], w = e[2];
        adj[u].push_back({v, w});
        adj[v].push_back({u, w});
    }

    vector<long long> answer(n, 0);

    // Each node acts as the center
    for (int i = 0; i < n; i++) 
    {
        long long countTillNow = 0;

        // DFS on each subtree
        for (auto &[neighbor, weight] : adj[i]) 
        {
            int currentCount = getAllNodesCanBeConnectedToServer(neighbor, i, weight, adj, signalSpeed);
            answer[i] += countTillNow * currentCount;
            countTillNow += currentCount;
        }
    }

    return answer;
}

/// Word Ladder 2 (BFS)

/// Space Complexity - O(n)
/// Time Complexity - O(n * word.length * 26)
vector<vector<string>> findSequences(string beginWord, string endWord, vector<string>& wordList) 
{
    unordered_set<string> dict(wordList.begin(), wordList.end());
    vector<vector<string>> ans;

    queue<vector<string>> q;
    q.push({beginWord});

    unordered_set<string> usedThisLevel;
    int level = 1;
    int shortestLevel = INT_MAX;

    while (!q.empty()) 
    {
        vector<string> path = q.front();
        q.pop();

        // If we moved to next level
        if (path.size() > level) 
        {
            for (auto &w : usedThisLevel)
            {
                dict.erase(w);
            }
            usedThisLevel.clear();
            level = path.size();

            if (level > shortestLevel) break;
        }

        string word = path.back();

        // Found endWord
        if (word == endWord) 
        {
            shortestLevel = level;
            ans.push_back(path);
            continue;
        }

        for (int i = 0; i < word.size(); i++) 
        {
            string temp = word;
            for (char c = 'a'; c <= 'z'; c++) 
            {
                temp[i] = c;
                if (dict.count(temp)) 
                {
                    path.push_back(temp);
                    q.push(path);
                    usedThisLevel.insert(temp);
                    path.pop_back();
                }
            }
        }
    }

    return ans;
}

/// Word Ladder 2 (BFS + DFS)

/// Space Complexity - O(V)
/// Time Complexity - O(ElogE)
vector<vector<string>> ans;

void Get_Path(string beginword, string endword, unordered_map<string, unordered_set<string>>& adj, vector<string>& path)
{
    path.push_back(beginword);
    if(beginword == endword)
    {
        ans.push_back(path);
    }
    else
    {
        for(auto x : adj[beginword])
        {
            Get_Path(x, endword, adj, path);
        }
    }
    path.pop_back();
}

vector<vector<string>> findSequences(string beginword, string endword, vector<string>& wordList)
{
    unordered_map<string, unordered_set<string>> adj;
    unordered_set<string> dict(wordList.begin(),wordList.end());
    unordered_map<string, int> visited;

    queue<string> q;
    q.push(beginword);
    visited[beginword] = 0;

    while(q.size() != 0)
    {
        string word = q.front();
        q.pop();
        for(int i=0; i<word.size(); i++)
        {
            string temp = word;
            for(char x='a'; x<='z'; x++)
            {
                temp[i] = x;
                if(dict.find(temp) != dict.end())
                {
                    if(visited.find(temp) == visited.end())
                    {
                        visited[temp] = visited[word] + 1;
                        q.push(temp);
                        adj[word].insert(temp);
                    }
                    else if(visited[temp] == visited[word] + 1)
                    {
                        adj[word].insert(temp);
                    }
                }
            }
        }
    }

    vector<string> path;
    Get_Path(beginword, endword, adj, path);
    return ans;
}

/// Sum of Distances in Tree

/// Space Complexity - O(V)
/// Time Complexity - O(E + V)
void Get_Subtree(int V, int par, vector<vector<int>>& adj, vector<int>& Subtree_Nodes, vector<int>& Dist)
{
    for(auto x : adj[V])
    {
        if(x != par)
        {
            Get_Subtree(x, V, adj, Subtree_Nodes, Dist);
            Subtree_Nodes[V] += Subtree_Nodes[x];
            Dist[V] += Dist[x] + Subtree_Nodes[x];
        }
    }
    Subtree_Nodes[V]++;
}

void Get_Distance(int N, int V, int par,  vector<vector<int>>& adj, vector<int>& Subtree_Nodes, vector<int>& Dist)
{
    for(auto x : adj[V])
    {
        if(x != par)
        {
            Dist[x] = Dist[V] - Subtree_Nodes[x] + (N - Subtree_Nodes[x]);
            Get_Distance(N, x, V, adj, Subtree_Nodes, Dist);
        }
    }
}

vector<int> sumOfDistancesInTree(int n, vector<vector<int>>& edges) 
{
    vector<vector<int>> adj(n);

    vector<int> Subtree_Nodes(n, 0);
    vector<int> Dist(n, 0);

    for(auto x : edges)
    {
        int U = x[0];
        int V = x[1];
        adj[U].push_back(V);
        adj[V].push_back(U);
    }
    Get_Subtree(0, -1, adj, Subtree_Nodes, Dist);  
    Get_Distance(n, 0, -1, adj, Subtree_Nodes, Dist);
    return Dist;
}

/// Find Subtree Sizes After Changes

/// Space Complexity - O(V + E)
/// Time Complexity - O(V + E)
int n;
vector<vector<int>> tree;
vector<vector<int>> newTree;
vector<int> newParent;
vector<int> answer;
vector<int> lastSeen; // size 26 for characters
    
void dfsFixParent(int node, string &s) 
{
    int charIndex = s[node] - 'a';
    
    // Save previous ancestor for this character
    int previous = lastSeen[charIndex];
    
    // If there exists a closest ancestor with same character
    if (previous != -1) 
    {
        newParent[node] = previous;
    }
    
    // Update last seen
    lastSeen[charIndex] = node;
    
    // Visit children
    for (int child : tree[node])
    {
        dfsFixParent(child, s);
    }
    
    // Backtrack (restore previous ancestor)
    lastSeen[charIndex] = previous;
}
    
int dfsSubtreeSize(int node) 
{
    int size = 1;
    
    for (int child : newTree[node]) 
    {
        size += dfsSubtreeSize(child);
    }
    
    answer[node] = size;
    return size;
}
    
vector<int> findSubtreeSizes(vector<int>& parent, string s) 
{
    n = parent.size();
    
    tree.resize(n);
    newTree.resize(n);
    newParent = parent;
    answer.resize(n);
    lastSeen.assign(26, -1);
    
    // Build original tree
    for (int i = 1; i < n; i++) 
    {
        tree[parent[i]].push_back(i);
    }
    
    // Step 1: Fix parents using DFS
    dfsFixParent(0, s);
    
    // Step 2: Build new tree
    for (int i = 1; i < n; i++) 
    {
        newTree[newParent[i]].push_back(i);
    }
    
    // Step 3: Compute subtree sizes
    dfsSubtreeSize(0);
    
    return answer;
}

/// Minimum Height Tree

/// Space Complexity - O(n)
/// Time Complexity - O(n)
vector<int> findMinHeightTrees(int n, vector<vector<int>>& edges)
{
    vector<unordered_set<int>> adj(n);

    for(int i=0; i<edges.size(); i++)
    {
        adj[edges[i][0]].insert(edges[i][1]);
        adj[edges[i][1]].insert(edges[i][0]);
    }

    vector<int> leaf;
    for(int i=0; i<n; i++)
    {
        if(adj[i].size() == 1)
        {
            leaf.push_back(i);
        }
    }
    if(leaf.size() == 0)
    {
        leaf.push_back(0);
        return leaf;
    }
    int rem_nodes = n;
    while(rem_nodes > 2)
    {
        rem_nodes -= leaf.size();
        vector<int> temp;
        for(int node : leaf)
        {
            for(int x : adj[node])
            {
                adj[x].erase(node);
                if(adj[x].size() == 1)
                {
                    temp.push_back(x);
                }
            }
        }
        leaf = temp;
    }
    return leaf;
}

/// Maximum Star Sum of a Graph

/// Space Complexity - O(n)
/// Time Complexity - O(n * k)
int maxStarSum(vector<int>& vals, vector<vector<int>>& edges, int k) 
{

    int n = vals.size();
    vector<vector<int>>degree(n);

    for(int i = 0; i < edges.size(); i++)
    {
        int u = edges[i][0];
        int v = edges[i][1];

        degree[u].push_back(v);
        degree[v].push_back(u);

    }

    int maxi = INT_MIN;
    
    for(int i = 0 ; i < n ; i++)
    {
        priority_queue<int> pq;
        int sum = vals[i];
        int cnt = 0;

        for(int j = 0; j < degree[i].size(); j++)
        {
            if(vals[degree[i][j]] > 0) pq.push(vals[degree[i][j]]);
        }
        
        while(!pq.empty() && cnt < k)
        {
            sum += pq.top();
            pq.pop();
            cnt++;
        }
        maxi = max(maxi,sum);
    }
    return maxi;
}