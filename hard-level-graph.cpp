// 🌐 1. Floyd–Warshall Algorithm ⭐⭐⭐
// 📐 Mathematical Idea
// The Floyd–Warshall algorithm is a dynamic programming algorithm used to find the shortest paths in a weighted graph with positive or negative edge weights (but with no negative cycles). It works by iteratively updating a distance matrix that represents the shortest path between every pair of vertices in the graph.
// The algorithm can be described as follows:
// 1. Initialize a distance matrix `dist` where `dist[i][j]` is the weight of the edge from vertex `i` to vertex `j` if it exists, or infinity if it does not. Set `dist[i][i]` to 0 for all vertices `i`.
// 2. For each vertex `k` in the graph, update the distance matrix as follows:
//    For each pair of vertices `i` and `j`, update `dist[i][j]` to be the minimum of its current value and the sum of `dist[i][k]` and `dist[k][j]`. This step checks if the path from `i` to `j` through `k` is shorter than the previously known shortest path from `i` to `j`.
// 3. After processing all vertices, the distance matrix will contain the shortest path lengths between all pairs of vertices.

// All-pairs shortest path:
// dist[i][j]=min(dist[i][j], dist[i][k]+dist[k][j])

// 👉 Try every node k as intermediate
// 🧑‍💻 Code Implementation


#include<bits/stdc++.h>
using namespace std;
void floydWarshall(vector<vector<int>>& graph){
    int V=graph.size();

      // Step 1: Copy graph into dist
    vector<vector<int>> dist = graph;

    // Step 2: Distance to self = 0
    for(int i = 0; i < V; i++) {
        dist[i][i] = 0;
    }
    for(int k=0;k<V;k++){
        for(int i=0;i<V;i++){
            for(int j=0;j<V;j++){
                if(graph[i][k]!=INT_MAX && graph[k][j]!=INT_MAX){
                    dist[i][j]=min(dist[i][j],dist[i][k]+dist[k][j]);
                }
            }
        }
    }
        // Copy the updated distances back to the original graph
        // Step 4: Copy result back to graph
    graph = dist;
}
int main(){
    int V=4;
    vector<vector<int>>graph(V,vector<int>(V,INT_MAX));
    graph[0][1]=3;
    graph[1][2]=1;
    graph[2][3]=4;
    graph[3][0]=2;
    floydWarshall(graph);
    cout<<"Shortest path from 0 to 2: "<<graph[0][2]<<endl;
    return 0;
}




//2nd methods

// 🧠 Steps
// Initialize matrix
// Loop k → i → j
// Relax distances
// Copy back to original graph
// All-pairs shortest path:
// dist[i][j]=min(dist[i][j], dist[i][k]+dist[k][j])



#include<bits/stdc++.h>
using namespace std;

void floydWarshall(vector<vector<int>>& graph) {
    int V = graph.size();

    // Step 1: Copy graph into dist
    vector<vector<int>> dist = graph;

    // Step 2: Distance to self = 0
    for(int i = 0; i < V; i++) {
        dist[i][i] = 0;
    }

    // Step 3: Apply Floyd-Warshall
    for(int k = 0; k < V; k++) {
        for(int i = 0; i < V; i++) {
            for(int j = 0; j < V; j++) {
                if(dist[i][k] != INT_MAX && dist[k][j] != INT_MAX) {
                    dist[i][j] = min(dist[i][j], dist[i][k] + dist[k][j]);
                }
            }
        }
    }

    // Step 4: Copy result back to graph
    graph = dist;
}

int main() {
    int V = 4;

    vector<vector<int>> graph(V, vector<int>(V, INT_MAX));

    // Input edges
    graph[0][1] = 3;
    graph[1][2] = 1;
    graph[2][3] = 4;
    graph[3][0] = 2;

    floydWarshall(graph);

    cout << "Shortest path from 0 to 2: " << graph[0][2] << endl;

    return 0;
}





// 🌳 2. Minimum Spanning Tree (MST) ⭐⭐⭐
// 📐 Idea

// Find subset of edges:

// Minimize total weight, connect all nodes, no cycle
//logic: sort edges by weight, add to MST if it doesn't form a cycle
// algorithm: Kruskal's or Prim's



// 🧑‍💻 Code Implementation

// 🔗 a. Kruskal’s Algorithm
// 🧠 Steps
// Sort edges
// Pick smallest edge
// Avoid cycle (using DSU)
// Repeat until MST has V-1 edges
//logic: sort edges by weight, add to MST if it doesn't form a cycle
//math: MST has V-1 edges, total weight is minimized


#include<bits/stdc++.h>
using namespace std;
struct dsu{
    vector<int>parent,rank;
    dsu(int n){
        parent.resize(n);
        rank.resize(n,1);
        for(int i=0;i<n;i++){
            parent[i]=i;
        } 
    }
    int find(int x){
        if(parent[x]==x){
            return x;
        }
        return parent[x]=find(parent[x]);
    }
    void unite(int a,int b){
        a=find(a);
        b=find(b);
        if(a!=b){
            if(rank[a]<rank[b]){
                swap(a,b);
            }
            parent[b]=a;
            if(rank[a]==rank[b]){
                rank[a]++;
            }
        }
    }
};
int kruskal(int v,vector<tuple<int,int,int>>& edges){
    // step 1: sort edges by weight
    sort(edges.begin(), edges.end());
    //step 2: initialize DSU
    dsu d(v);
    int mst_weight=0;
    for(auto& edge: edges){
        int w=get<0>(edge);
        int u=get<1>(edge);
        int v=get<2>(edge);
        if(d.find(u)!=d.find(v)){
            d.unite(u,v);
            mst_weight+=w;
        }
    }
    return mst_weight;
}
int main(){
    int V=4;
    vector<tuple<int,int,int>>edges;
    edges.push_back({3,0,1});
    edges.push_back({1,1,2});
    edges.push_back({4,2,3});
    cout<<kruskal(V,edges)<<endl;// Output: 8 (edges 0-1, 1-2, 2-3)
    return 0;
}






// 🌲 4. b. Prim’s Algorithm
// 📐 Idea

// Grow MST from one node using min-heap
//logic: start from any node, add smallest edge to MST, repeat until all nodes are included
//math: MST has V-1 edges, total weight is minimized




#include<bits/stdc++.h>
using namespace std;
int prim(int v,vector<vector<pair<int,int>>>&graph){
    vector<bool>visited(v,false);
    priority_queue<pair<int,int>,vector<pair<int,int>>,greater<pair<int,int>>>pq;
    pq.push({0,0});//{weight,node}
    int mst_weight=0;
    while(!pq.empty()){
        pair<int,int> p = pq.top();
        pq.pop();
        int w = p.first;
        int u = p.second;
        if(visited[u]) continue;
        visited[u] = true;
        mst_weight +=w;
        for(auto& edge: graph[u]){
            int v = edge.first;
            int weight = edge.second;
            if(!visited[v]){
                pq.push({weight,v});
            }
        }
    }
    return mst_weight;
}
int main(){
    int V=4;
    vector<vector<pair<int,int>>>graph(V);
    graph[0].push_back({1,3});//{node,weight}
    graph[1].push_back({0,3});
    graph[1].push_back({2,1});
    graph[2].push_back({1,1});
    graph[2].push_back({3,4});
    graph[3].push_back({2,4});
    graph[3].push_back({0,2});
    cout<<prim(V,graph)<<endl;// Output: 8 (edges 0-1, 1-2, 2-3)
    return 0;
}




// 🔗 5. DSU (Union-Find) ⭐⭐⭐
// 📐 Idea
// DSU (Disjoint Set Union) is a data structure that keeps track of a partition of a set into disjoint subsets. It supports two main operations: find and union. The find operation returns the representative (or parent) of the set that an element belongs to, while the union operation merges two sets together.
// Set partition: partition elements into disjoint sets
// Operations: find (representative), union (merge sets)
// find(x)=representative of set
// union(a,b)=merge sets containing a and b
// logic: use path compression for find and union by rank/size for union to optimize operations
// math: DSU can be used to detect cycles in a graph, find connected components, and is essential in Kruskal's algorithm for MST
// 🧑‍💻 Code Implementation





#include<bits/stdc++.h>
using namespace std;
struct dsu{
    vector<int>parent,rank;
    dsu(int n){
        parent.resize(n);
        rank.resize(n,1);
        for(int i=0;i<n;i++){
            parent[i]=i;
        } 
    }
    int find(int x){
        if(parent[x]==x){
            return x;
        }
        return parent[x]=find(parent[x]);
    }
    void unite(int a,int b){
        a=find(a);
        b=find(b);
        if(a!=b){
            if(rank[a]<rank[b]){
                swap(a,b);
            }
            parent[b]=a;
            if(rank[a]==rank[b]){
                rank[a]++;
            }
        }
    }
};
int main(){
    int V=5;
    dsu d(V);
    d.unite(0,1);
    d.unite(1,2);
    d.unite(3,4);
    cout<<d.find(0)<<endl; // Output: 0 (representative of set {0,1,2})
    cout<<d.find(3)<<endl; // Output: 3 (representative of set {3,4})
    cout<<d.find(4)<<endl; // Output: 3 (representative of set {3,4})
    return 0;
}





// 🔁 6. Strongly Connected Components (Kosaraju) ⭐⭐⭐
// 📐 Idea
// 𝑢 ↔ 𝑣
//  reachable both ways
// u↔v reachable both ways
// 🧠 Steps
// DFS → stack
// Reverse graph
// DFS in stack order
// logic: perform DFS to fill stack with finish times, reverse graph, perform DFS again using stack order to find strongly connected components
// math: strongly connected components are maximal subgraphs where every vertex is reachable from every other vertex
// 🧑‍💻 Code Implementation





#include<bits/stdc++.h>
using namespace std;
void dfs1(int u, vector<vector<int>>& graph, vector<bool>& visited, stack<int>& st){
    visited[u]=true;
    for(int v: graph[u]){
        if(!visited[v]){
            dfs1(v,graph,visited,st);
        }
    }
    st.push(u);
}
void dfs2(int u,vector<vector<int>>& rev_graph,vector<bool>& visited,vector<int>& component){
    visited[u]=true;
    component.push_back(u);
    for(int v: rev_graph[u]){
        if(!visited[v]){
            dfs2(v,rev_graph,visited,component);
        }
    }  
}
vector<vector<int>> kosaraju(int V, vector<vector<int>>& graph){
    vector<bool> visited(V,false);
    stack<int> st;
    // Step 1: DFS to fill stack
    for(int i=0;i<V;i++){
        if(!visited[i]){
            dfs1(i,graph,visited,st);
        }
    }
    // Step 2: Reverse graph
    vector<vector<int>> rev_graph(V);
    for(int u=0;u<V;u++){
        for(int v: graph[u]){
            rev_graph[v].push_back(u);
        }
    }
    // Step 3: DFS in stack order
    fill(visited.begin(), visited.end(), false);
    vector<vector<int>> sccs;
    while(!st.empty()){
        int u=st.top();
        st.pop();
        if(!visited[u]){
            vector<int> component;
            dfs2(u,rev_graph,visited,component);
            sccs.push_back(component);
        }
    }
    return sccs;
}
int main(){
    int V=5;
    vector<vector<int>> graph(V);
    graph[0].push_back(1);
    graph[1].push_back(2);
    graph[2].push_back(0);
    graph[1].push_back(3);
    graph[3].push_back(4);
    vector<vector<int>> sccs = kosaraju(V,graph);
    cout<<"Strongly Connected Components:"<<endl;
    for(auto& component: sccs){
        for(int node: component){
            cout<<node<<" ";
        }
        cout<<endl;
    }
    return 0;
}






// 🔥 7. Tarjan’s Algorithm (Strongly Connected Components)
// 📐 1. Mathematical Idea
// We define two arrays:
// 🔹 Discovery Time
// disc[u]=time when node u is first visited
// 🔹 Low Value
// low[u]=min(disc[u], disc[v], low[v])

// 👉 Meaning:

// The earliest reachable ancestor from node u
// 🧠 Core Insight

// 👉 A node u is head of SCC if:
// low[u]=disc[u]

// 👉 Then all nodes on stack till u form one SCC

// 🧩 2. Key Components
// Concept->	Meaning
// disc[u]->	discovery time
// low[u]->	lowest reachable node
// stack->	current DFS path
// inStack[u]->	whether node is in stack

// 🔁 3. Algorithm Steps
// Step 1:

// Initialize:

// disc[u] = -1 (unvisited)
// low[u] = -1
// Step 2:

// DFS traversal

// Step 3:

// For each neighbor v:
// Case 1: Not visited
// low[u]=min(low[u],low[v])
// Case 2: Already in stack

// low[u]=min(low[u],disc[v])
// Step 4: Identify SCC
// If:
// low[u]=disc[u]

// 👉 Pop stack until u → one SCC





#include<bits/stdc++.h>
using namespace std;
void tarjan(int u,vector<vector<int>>&graph,vector<int>& disc,vector<int>&low,stack<int>&st,vector<bool>& inStack,vector<vector<int>>& sccs,int& time){
     disc[u]=low[u]=time++;
        st.push(u);
        inStack[u]=true;
        for(int v:graph[u]){
            if(disc[v]==-1){
                tarjan(v,graph,disc,low,st,inStack,sccs,time);
                low[u]=min(low[u],low[v]);
            }
            else if(inStack[v]){
                low[u]=min(low[u],disc[v]);
            }
        }
        if(low[u]==disc[u]){
            vector<int>component;
            while(true){
                int node=st.top();
                st.pop();
                inStack[node]=false;
                component.push_back(node);
                if(node==u ) break;
            }
            sccs.push_back(component);
            
        }
}
vector<vector<int>>findSCCs(int V,vector<vector<int>>&graph){
    vector<int> disc(V,-1),low(V,-1);
    stack<int> st;
    vector<bool> inStack(V,false);
    vector<vector<int>> sccs;
    int time=0;
    for(int i=0;i<V;i++){
        if(disc[i]==-1){
            tarjan(i,graph,disc,low,st,inStack,sccs,time);
        }
    }
    return sccs;
}
int main(){
    int V=5;
    vector<vector<int>> graph(V);
    graph[0].push_back(1);
    graph[1].push_back(2);
    graph[2].push_back(0);
    graph[1].push_back(3);
    graph[3].push_back(4);
    vector<vector<int>> sccs=findSCCs(V,graph);
    cout<<"Strongly Connected Components:"<<endl;// Output: SCCs are {0,1,2} and {3} and {4}
    for(auto& component: sccs){
        for(int node: component){
            cout<<node<<" ";// Output: 0 2 1 (order may vary) for first SCC, 3 for second, 4 for third
        }
        cout<<endl;
    }
    return 0;
}





// 🌉 8. Bridges in Graph (Critical Edges)
// 📐 1. Mathematical Definition
// An edge 
// (u,v) is a bridge if removing it increases the number of connected components.

// 🔑 Key Condition
// low[v]>disc[u]
// 👉 Then edge 
// (u,v) is a bridge

// 🧠 2. Meaning of Terms
// 🔹 Discovery Time
// disc[u]=time when node u is visited
// 🔹 Low Value
// low[u]=min(earliest reachable node from u)
// 🔥 3. Core Intuition

// 👉 If:
// low[v]>disc[u]

// Means:

// Node v (and its subtree) cannot go back to u or any ancestor
// So removing edge (u,v) disconnects graph
// 🧩 4. DFS Logic

// For each edge 
// (u,v):

// Case 1: Tree Edge
// u → v (not visited)
// low[u]=min(low[u],low[v])
// Case 2: Back Edge
// u → v (visited & not parent)

// low[u]=min(low[u],disc[v])
// 🎯 Bridge Check

// After DFS of v:

// if(low[v] > disc[u])
//     // (u,v) is bridge




#include<bits/stdc++.h>
using namespace std;

void dfs(int u, int parent,
         const vector<vector<int>>& graph,
         vector<int>& disc,
         vector<int>& low,
         int& timer,
         vector<pair<int,int>>& bridges) {

    disc[u] = low[u] = timer++;

    for(int v : graph[u]) {

        // Skip parent edge
        if(v == parent) continue;

        // Case 1: Tree edge
        if(disc[v] == -1) {
            dfs(v, u, graph, disc, low, timer, bridges);

            low[u] = min(low[u], low[v]);

            // Bridge condition
            if(low[v] > disc[u]) {
                bridges.push_back({u, v});
            }
        }
        // Case 2: Back edge
        else {
            low[u] = min(low[u], disc[v]);
        }
    }
}

vector<pair<int,int>> findBridges(int V, const vector<vector<int>>& graph) {
    vector<int> disc(V, -1), low(V, -1);
    vector<pair<int,int>> bridges;
    int timer = 0;

    for(int i = 0; i < V; i++) {
        if(disc[i] == -1) {
            dfs(i, -1, graph, disc, low, timer, bridges);
        }
    }

    return bridges;
}

int main() {
    int V = 5;

    vector<vector<int>> graph(V);

    // Undirected graph
    graph[0].push_back(1);
    graph[1].push_back(0);

    graph[1].push_back(2);
    graph[2].push_back(1);

    graph[2].push_back(0);
    graph[0].push_back(2); // cycle (0,1,2)

    graph[1].push_back(3);
    graph[3].push_back(1); // bridge

    graph[3].push_back(4);
    graph[4].push_back(3); // bridge

    vector<pair<int,int>> bridges = findBridges(V, graph);

    cout << "Bridges in graph:\n";
    for(auto edge : bridges) {
        cout << edge.first << " - " << edge.second << endl;
    }

    return 0;
}










// 🔴 9. Articulation Points (Cut Vertices)

// 📐 1. Mathematical Definition
// A node u is an articulation point if removing it increases the number of connected components.
// 🔑 Key Condition
// low[v]≥disc[u]
// 👉 Then node u is an articulation point (for child v)


// 🧠 2. Important Exception (ROOT)
// 👉 Root node is articulation point only if:
// it has ≥2 children in DFS


// 🔍 3. Meaning of Variables
// 🔹 Discovery Time
// disc[u]=time when u is visited
// 🔹 Low Value

// low[u]=min(earliest reachable node from u)
// 🔥 4. Core Intuition

// 👉 If:
// low[v]≥disc[u]

// Means:

// Subtree of v cannot reach ancestor of u
// So removing u disconnects that subtree
// 👉 For root:

// 🧩 5. DFS Logic

// For edge 
// u→v:

// Case 1: Tree Edge
// v not visited
// low[u]=min(low[u],low[v])
// Case 2: Back Edge
// v already visited (not parent)
// low[u]=min(low[u],disc[v])
// 🎯 Articulation Conditions
// ✔️ Case 1: Non-root node
// if(low[v] >= disc[u])
//     u is articulation point
// ✔️ Case 2: Root node
// if(children > 1)
//     u is articulation point





#include<bits/stdc++.h>
using namespace std;
void dfs(int u,int parent,vector<vector<int>>&graph,vector<int>&disc,vector<int>&low,int& timer,vector<bool>& ap){
    disc[u]=low[u]=timer++;
    int children=0;
    for(int v:graph[u]){
        if(v==parent) continue;
        if(disc[v]==-1){
            dfs(v,u,graph,disc,low,timer,ap);
            low[u]=min(low[u],low[v]);
            if(low[v]>=disc[u] && parent!=-1){
                ap[u]=true;
            }
            children++;
        }
        else{
            low[u]=min(low[u],disc[v]);          
        }

    }
    if(parent==-1 && children>1){
        ap[u]=true;
    }  
}
vector<int>findarticulationPoints(int v,vector<vector<int>>&graph){
   vector<int>disc(v,-1),low(v,-1);
   vector<bool>ap(v,false);
   int timer=0;
   for(int i=0;i<v;i++){
         if(disc[i]==-1){
            dfs(i,-1,graph,disc,low,timer,ap);
         }
   }
   vector<int>articulationPoints;
   for(int i=0;i<v;i++){
         if(ap[i]){
            articulationPoints.push_back(i);
         }
   }
   return articulationPoints;
}
int main(){
    int V=5;
    vector<vector<int>> graph(V);
    graph[0].push_back(1);
    graph[1].push_back(0);
    graph[1].push_back(2);
    graph[2].push_back(1);
    graph[2].push_back(0);
    graph[0].push_back(2); // cycle (0,1,2)
    graph[1].push_back(3);
    graph[3].push_back(1); // articulation point
    graph[3].push_back(4);
    graph[4].push_back(3); // articulation point
    vector<int> articulationPoints=findarticulationPoints(V,graph);
    cout<<"Articulation Points in graph:\n";
    for(int ap: articulationPoints){
        cout<<ap<<endl;// Output: 1 and 3 are articulation points
    }
    return 0;
}






// 🔥 Relation Summary
// Topic->	Condition
// SCC	->low[u] == disc[u]
// Bridge	->low[v] > disc[u]
// Articulation	->low[v] ≥ disc[u]








// ⚡ 10. Shortest Path in DAG
// 📐 1. Mathematical Idea

// For every edge 
// (u,v) with weight 𝑤

// dist[v]=min(dist[v], dist[u]+w)
// 👉 Same relaxation idea as Dijkstra
// BUT order matters → we use Topological Order

// 🧠 2. Why DAG Makes It Easy
// 👉 In DAG (Directed Acyclic Graph):
// No cycles ❌
// So we can process nodes in linear order
// u→v⇒u comes before v
// 🔥 3. Core Strategy

// 👉 Topological Sort + Relaxation

// 🧩 4. Step-by-Step Algorithm
// Step 1: Topological Sort

// Order nodes such that:
// u→v⇒u before v
// Step 2: Initialize Distance
// dist[source] = 0  
// others = ∞
// Step 3: Relax in Topo Order

// For each node u in topo order:
// ∀(u,v):dist[v]=min(dist[v],dist[u]+weight)
// 🔥 5. Why It Works

// 👉 Because:

// When processing node u
// All shortest paths to u are already computed
// ⚡ 6. Complexity
// O(V+E)

// 👉 Faster than Dijkstra (no heap needed!)
// 🧑‍💻 Code Implementation
//🧠 Deep Insight

// Why better than Dijkstra?
// Algorithm	Works on	Complexity
// Dijkstra	General graph	O(E log V)
// DAG shortest path	Only DAG	O(V + E)






#include<bits/stdc++.h>
using namespace std;
void topologicalSort(int u, vector<vector<pair<int,int>>>& graph, vector<bool>& visited, stack<int>& st) {
    visited[u] = true;
    for(auto& edge : graph[u]) {
        int v = edge.first;
        if(!visited[v]) {
            topologicalSort(v, graph, visited, st);
        }
    }
    st.push(u);
}
vector<int> shortestPathDAG(int V, vector<vector<pair<int,int>>>& graph, int source) {
    vector<bool> visited(V, false);
    stack<int> st;

    // Step 1: Topological Sort
    for(int i = 0; i < V; i++) {
        if(!visited[i]) {
            topologicalSort(i, graph, visited, st);
        }
    }

    // Step 2: Initialize distances
    vector<int> dist(V, INT_MAX);
    dist[source] = 0;

    // Step 3: Relax edges in topological order
    while(!st.empty()) {
        int u = st.top();
        st.pop();

        if(dist[u] != INT_MAX) {
            for(auto& edge : graph[u]) {
                int v = edge.first;
                int weight = edge.second;
                dist[v] = min(dist[v], dist[u] + weight);
            }
        }
    }

    return dist;
}
int main() {
    int V = 6;
    vector<vector<pair<int,int>>> graph(V);

    // Directed edges with weights
    graph[0].push_back({1, 5});
    graph[0].push_back({2, 3});
    graph[1].push_back({3, 6});
    graph[1].push_back({2, 2});
    graph[2].push_back({4, 4});
    graph[2].push_back({5, 2});
    graph[2].push_back({3, 7});
    graph[3].push_back({4, -1});
    graph[4].push_back({5, -2});

    int source = 1;
    vector<int> distances = shortestPathDAG(V, graph, source);

    cout << "Shortest distances from source " << source << ":\n";
    for(int i = 0; i < V; i++) {
        if(distances[i] == INT_MAX) {
            cout << "Node " << i << ": Unreachable\n";
        } else {
            cout << "Node " << i << ": " << distances[i] << endl;
        }
    }

    return 0;
}





// ⚡ 11. 0-1 BFS
// 📐 1. Mathematical Idea

// We still use the same shortest path relaxation:
// dist[v]=min(dist[v], dist[u]+w)

// 👉 But constraint is:
// w∈{0,1}
// 🧠 2. Key Insight

// 👉 Since weights are only 0 or 1, we don’t need a priority queue (heap)

// Instead:

// Weight 0 → process immediately
// Weight 1 → process later

// 👉 That’s why we use a deque

// 🔥 3. Core Logic
// Weight	Action
// 0	push_front()
// 1	push_back()
// 🧩 4. Why It Works

// 👉 Deque maintains order like priority queue:

// Front → smallest distance
// Back → larger distance
 

// So we simulate Dijkstra in O(V+E)
// ⚡ 5. Algorithm Steps
// Step 1: Initialize
// dist[source] = 0
// others = ∞
// Step 2: Use deque
// deque<int> dq;
// dq.push_front(source);
// Step 3: Process

// For each node u:

// for each edge (u → v, weight w):
// Case 1: Weight = 0
// if(dist[u] + 0 < dist[v]) {
//     dist[v] = dist[u];
//     dq.push_front(v);
// }
// Case 2: Weight = 1
// if(dist[u] + 1 < dist[v]) {
//     dist[v] = dist[u] + 1;
//     dq.push_back(v);
// }
// ⚡ 6. Complexity
// O(V+E)

// 👉 Same as BFS — very fast 🚀


#include<bits/stdc++.h>
using namespace std;
vector<int> zeroOneBFS(int V, int src, vector<vector<pair<int,int>>>& adj) {
    vector<int> dist(V, INT_MAX);
    deque<int> dq;
    dist[src] = 0;
    dq.push_front(src);
    while(!dq.empty()) {
        int u = dq.front();
        dq.pop_front();
        for(auto edge : adj[u]) {
            int v = edge.first;
            int w = edge.second;

            if(dist[u] + w < dist[v]) {
                dist[v] = dist[u] + w;

                if(w == 0)
                    dq.push_front(v);
                else
                    dq.push_back(v);
            }
        }
    }
    return dist;
}
int main() {
    int V = 5;
    vector<vector<pair<int,int>>> adj(V);
    // Graph edges (u → v, weight)
    adj[0].push_back({1, 0});
    adj[0].push_back({2, 1});
    adj[1].push_back({2, 0});
    adj[1].push_back({3, 1});
    adj[2].push_back({3, 0});
    adj[3].push_back({4, 1});

    int source = 0;

    vector<int> dist = zeroOneBFS(V, source, adj);

    cout << "Shortest distances from source:\n";
    for(int i = 0; i < V; i++) {
        cout << i << " : " << dist[i] << endl;
    }
    return 0;
}





// 📡 12. Network Delay Time (Dijkstra Application)
// 📐 Mathematical Idea

// We want:Time=v∈V max dist[source→v]
// 👉 If any node is unreachable → answer = -1

// 🧠 Intuition
// Each edge = travel time
// Signal starts from node k
// We compute shortest time to all nodes
// Answer = maximum distance

// 🔥 Algorithm (Dijkstra)
// Step 1:
// Build adjacency list
// Step 2:
// Use min-heap to find shortest paths from source k
// Step 3:
// Relax edges
// Step 4:
// Take maximum distance
// Step 5:
// If max distance = ∞ → return -1
// else return max distance




#include<bits/stdc++.h>
using namespace std;

int networkDelayTime(vector<vector<int>>& times, int n, int k) {

    vector<vector<pair<int,int>>> adj(n+1);

    for(auto &t : times) {
        int u = t[0], v = t[1], w = t[2];
        adj[u].push_back({v, w});
    }

    vector<int> dist(n+1, INT_MAX);
    priority_queue<pair<int,int>, vector<pair<int,int>>, greater<>> pq;

    dist[k] = 0;
    pq.push({0, k});

    while(!pq.empty()) {
        pair<int,int> p = pq.top();
        pq.pop();
        int d = p.first;
        int u = p.second;

        if(d > dist[u]) continue;

        for(auto edge : adj[u]) {
            int v = edge.first;
            int w = edge.second;
            if(dist[u] + w < dist[v]) {
                dist[v] = dist[u] + w;
                pq.push({dist[v], v});
            }
        }
    }

    int ans = 0;
    for(int i = 1; i <= n; i++) {
        if(dist[i] == INT_MAX) return -1;
        ans = max(ans, dist[i]);
    }

    return ans;
}

int main() {
    vector<vector<int>> times = {
        {2,1,1}, {2,3,1}, {3,4,1}
    };

    int n = 4, k = 2;

    cout << "Network Delay Time: "
         << networkDelayTime(times, n, k) << endl;

    return 0;
}





// ✈️ 13. Reconstruct Itinerary (Eulerian Path + DFS)
// 📐 Mathematical Idea

// We want a path that:
// Uses all edges exactly once
// Starts from "JFK"
// 👉 This is an Eulerian Path in Directed Graph
// 🧠 Key Insight
// 👉 Use Hierholzer’s Algorithm
// DFS + backtracking
// 🔥 Algorithm Steps
// Step 1: Build graph
// Step 2: Sort adjacency lists (lexicographical order)
// Step 3: DFS from "JFK"
// For each neighbor:
// Remove edge (u,v)
// Recur on v
// Add u to itinerary
// Step 4: Reverse itinerary (built in reverse order)
// 🔥 Strategy
// Step 1:
// Build graph
// 👉 Use min-heap / sorted structure for lexicographically smallest path
// Step 2:
// DFS
// 👉 Always go to smallest next airport
// Step 3:
// Post-order insertion
// 👉 Add node after exploring all edges




#include<bits/stdc++.h>
using namespace std;
void dfs(string u,unordered_map<string, priority_queue<string, vector<string>, greater<string>>>& adj,vector<string>& result) {
auto &pq = adj[u];
    while(!pq.empty()) {
        string v = pq.top();
        pq.pop();
        dfs(v, adj, result);
    }
    result.push_back(u); // post-order
}
vector<string> findItinerary(vector<vector<string>>& tickets) {
    unordered_map<string,priority_queue<string, vector<string>, greater<string>>> adj;

    // Build graph
    for(auto &t : tickets) {
        adj[t[0]].push(t[1]);
    }
    vector<string> result;
    dfs("JFK", adj, result);
    reverse(result.begin(), result.end());
    return result;
}
int main() {
    vector<vector<string>> tickets = {
        {"JFK","SFO"},
        {"JFK","ATL"},
        {"SFO","ATL"},
        {"ATL","JFK"},
        {"ATL","SFO"}
    };
    vector<string> itinerary = findItinerary(tickets);
    cout << "Itinerary:\n";
    for(string s : itinerary) {
        cout << s << " ";
    }
    return 0;
}




