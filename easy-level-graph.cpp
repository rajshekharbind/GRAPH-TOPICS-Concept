// 🌐 1. What is a Graph (Mathematical View)

// A graph is defined as:
// G=(V,E)
// V = set of vertices (nodes)
// E = set of edges (connections)
// Types:

// Undirected Graph:(u,v)=(v,u)
// Directed Graph: (u,v) ≠ (v,u)

// 📊 2. Graph Representation ⭐
// (A) Adjacency Matrix: A 2D array where A[i][j] = 1 if there is an edge from vertex i to vertex j, otherwise 0.
// (B) Adjacency List: An array of lists where each index represents a vertex and contains a list of adjacent vertices.
// (C) Edge List: A list of all edges in the graph, where each edge is represented as a pair of vertices.
// Example: Graph with 4 vertices and edges (0,1), (0,2), (1,2), (2,3)
// Adjacency Matrix:
//     0 1 2 3
// 0 [0 1 1 0]
// 1 [1 0 1 0]
// 2 [1 1 0 1]
// 3 [0 0 1 0]
// Adjacency List:
// 0: 1, 2
// 1: 0, 2
// 2: 0, 1, 3
// 3: 2
// Edge List:
// (0,1), (0,2), (1,2), (2,3)




#include<bits/stdc++.h>
using namespace std;
int main(){
    int n;
    cin>>n;
    vector<vector<int>>adj(n,vector<int>(n,0));
    int edges;
    cin>>edges;
    for(int i=0;i<edges;i++){
        int u,v;
        cin>>u>>v;
        adj[u][v]=1;
        adj[v][u]=1; // For undirected graph
    }
    // Print the adjacency matrix
    for(int i=0;i<n;i++){
        for(int j=0;j<n;j++){
            cout<<adj[i][j]<<" ";// Print 1 if there is an edge, otherwise 0
        }
        cout<<endl;
    }
    return 0;
}






// (B) Adjacency List ⭐ (Most Important)
// Mathematically:
// Adj(u)={v∣(u,v)∈E}

//input:
// 4 4
// 0 1
// 0 2
// 1 2
// 2 3
//output:
// 0: 1 2
// 1: 0 2
// 2: 0 1 3
// 3: 2




#include<bits/stdc++.h>
using namespace std;
int main(){
    int n,m;
    cin>>n>>m;
    vector<vector<int>>adj(n);
    for(int i=0;i<m;i++){
        int u,v;
        cin>>u>>v;
        adj[u].push_back(v);
        adj[v].push_back(u); // For undirected graph
        
    }
    // Print the adjacency list
    for(int i=0;i<n;i++){
        cout<<i<<": ";
        for(int j=0;j<adj[i].size();j++){
            cout<<adj[i][j]<<" ";// Print adjacent vertices
        }
        cout<<endl;
    }
    return 0;
}



// (C) Edge List
// Mathematically:
// E={(u,v)∣u,v∈V}
// input:
// 4 4
// 0 1
// 0 2
// 1 2
// 2 3
// output:
// (0,1)
// (0,2)
// (1,2)
// (2,3)


#include<bits/stdc++.h>
using namespace std;
int main(){
    int n,m;
    cin>>n>>m;
    vector<pair<int,int>>edges;
    for(int i=0;i<m;i++){
        int u,v;
        cin>>u>>v;
        edges.push_back({u,v}); // For undirected graph, you can also add (v,u) if needed
    }
    // Print the edge list
    for(int i=0;i<edges.size();i++){
        cout<<"("<<edges[i].first<<","<<edges[i].second<<")"<<endl;// Print each edge
    }
    return 0;
}




// 🌐 3. Graph Terminology
// (A) Degree of a vertex: The number of edges connected to a vertex. In directed graphs, we have in-degree and out-degree.
// (B) Path: A sequence of vertices where each adjacent pair is connected by an edge
// (C) Cycle: A path that starts and ends at the same vertex without repeating any edges or vertices (except the starting/ending vertex).
// (D) Connected Graph: A graph where there is a path between every pair of vertices
// (E) Tree: A connected graph with no cycles. A tree with n vertices has exactly n-1 edges.
// (F) Bipartite Graph: A graph whose vertices can be divided into two disjoint sets such that every edge connects a vertex from one set to a vertex from the other set.
// (G) Complete Graph: A graph where there is an edge between every pair of vertices. A complete graph with n vertices has n(n-1)/2 edges.
// (H) Weighted Graph: A graph where each edge has an associated weight or cost.
// (I) Directed Acyclic Graph (DAG): A directed graph with no cycles, often used to represent dependencies.
// (J) Subgraph: A graph formed from a subset of the vertices and edges of another graph.
// (K) Isomorphic Graphs: Two graphs that contain the same number of graph vertices connected in the same way.
// (L) Planar Graph: A graph that can be drawn on a plane without any edges crossing.
// (M) Multigraph: A graph that can have multiple edges (parallel edges) between the same pair of vertices.
// (N) Self-loop: An edge that connects a vertex to itself.
// (O) Degree of a vertex: The number of edges connected to a vertex. In directed graphs, we have in-degree and out-degree.
// (P) Connected Graph: A graph where there is a path between every pair of vertices.
// (Q) Tree: A connected graph with no cycles. A tree with n vertices has exactly





// 🔢 3. Degree of Node
// Undirected:
// deg(v)=number of edges connected to v
// Directed:
// in-degree(v),out-degree(v)
// Example: Graph with 4 vertices and edges (0,1), (0,2), (1,2), (2,3)
//mathematically:
// deg(v)=|Adj(v)|

// input:
// 4 4
// 0 1
// 0 2
// 1 2
// 2 3
// output:
// Degree of vertex 0: 2
// Degree of vertex 1: 2
// Degree of vertex 2: 3
// Degree of vertex 3: 1






#include<bits/stdc++.h>
using namespace std;
int main(){
    int n,m;
    cin>>n>>m;
     vector<vector<int>>adj(n);
     for(int i=0;i<m;i++){
        int u,v;
        cin>>u>>v;
        adj[u].push_back(v);
        adj[v].push_back(u);
     }
     for(int i=0;i<n;i++){
        cout<<"Degree of vertex "<<i<<": "<<adj[i].size()<<endl;
     }
     return 0;
}




// 🌊 4. BFS (Breadth First Search) ⭐⭐⭐
// Mathematical Idea:
// Level-wise traversal
// Distance concept:
// dist[v]=dist[u]+1
// Algorithm:
// Use Queue
// Visit neighbors level by level
// Example: Graph with 4 vertices and edges (0,1), (0,2), (1,2), (2,3)
// BFS starting from vertex 0:
// Level 0: 0
// Level 1: 1, 2
// Level 2: 3
//Distance from vertex 0:
// dist[0]=0
// dist[1]=1
// dist[2]=1
// dist[3]=2
// input:
// 4 4
// 0 1
// 0 2
// 1 2
// 2 3
// output:
// BFS starting from vertex 0:
// Level 0: 0
// Level 1: 1, 2
// Level 2: 3
// Distance from vertex 0:
// dist[0]=0
// dist[1]=1
// dist[2]=1
// dist[3]=2



#include<bits/stdc++.h>
using namespace std;
void bfs(int start,vector<vector<int>>&adj){
    int n=adj.size();
    vector<bool>visited(n,false);
    vector<int>dist(n,-1);
    queue<int>q;
    visited[start]=true;
    dist[start]=0;
    q.push(start);
    while(!q.empty()){
        int u=q.front();
        q.pop();
        cout<<u<<" ";// Print the current vertex
        for(int v:adj[u]){
            if(!visited[v]){
                visited[v]=true;
                dist[v]=dist[u]+1;
                q.push(v);
            }

        }

    }
    cout<<endl;
    // Print distances from the start vertex
    for(int i=0;i<n;i++){
        cout<<"dist["<<i<<"]="<<dist[i]<<endl;
    }


}
int main(){
    int n,m;
    cin>>n>>m;
    vector<vector<int>>adj(n);
    for(int i=0;i<m;i++){
        int u,v;
        cin>>u>>v;
        adj[u].push_back(v);
        adj[v].push_back(u); // For undirected graph
    }
    int start;
    cin>>start;
    bfs(start, adj);
    cout<<"Distance from vertex "<<start<<":"<<endl;
   
    return 0;
}






//2.nd method of bfs

#include <bits/stdc++.h>
using namespace std;

/* ====================== BFS FUNCTION ====================== */
void bfs(int start, const vector<vector<int>> &adj) {
    int n = adj.size();

    vector<bool> visited(n, false);
    vector<int> dist(n, -1);
    queue<int> q;

    // Initialize
    visited[start] = true;
    dist[start] = 0;
    q.push(start);

    cout << "BFS Traversal: ";

    // BFS Loop
    while (!q.empty()) {
        int u = q.front();
        q.pop();

        cout << u << " ";

        for (int v : adj[u]) {
            if (!visited[v]) {
                visited[v] = true;
                dist[v] = dist[u] + 1;
                q.push(v);
            }
        }
    }

    cout << "\n\nDistances from source node " << start << ":\n";
    for (int i = 0; i < n; i++) {
        cout << "dist[" << i << "] = " << dist[i] << endl;
    }
}

/* ====================== MAIN FUNCTION ====================== */
int main() {
    int n, m;
    cin >> n >> m;

    vector<vector<int>> adj(n);

    // Input edges
    for (int i = 0; i < m; i++) {
        int u, v;
        cin >> u >> v;

        adj[u].push_back(v);
        adj[v].push_back(u); // Undirected graph
    }

    int start;
    cin >> start;

    bfs(start, adj);

    return 0;
}





// 🌲 5. DFS (Depth First Search) ⭐⭐⭐
// Mathematical Idea:
// Go deep first (recursion / stack)
// Recursive Definition:
// DFS(u)=
// v∈Adj(u)⋃ DFS(v) if v is not visited
// Algorithm:
// Use Stack or Recursion
// Visit neighbors depth-wise
// Example: Graph with 4 vertices and edges (0,1), (0,2), (1,2), (2,3)
// DFS starting from vertex 0:
// 0 → 1 → 2 → 3
// input:
// 4 4
// 0 1
// 0 2
// 1 2
// 2 3
// output:
// DFS starting from vertex 0:
// 0 1 2 3



#include<bits/stdc++.h>
using namespace std;
void dfs(int u,vector<vector<int>>&adj,vector<bool>&visited){
    visited[u]= true;
    cout<<u<<" ";// Print the current vertex
    for(int neighbor:adj[u]){
        if(!visited[neighbor]){
            dfs(neighbor,adj,visited);
        }
    }
}
int main(){
    int n,m;
    cin>>n>>m;
    vector<vector<int>>adj(n);
    for(int i=0;i<m;i++){
        int u,v;
        cin>>u>>v;
        adj[u].push_back(v);
        adj[v].push_back(u); // For undirected graph
    }
    int start;
    cin>>start;
    vector<bool>visited(n,false);
    cout<<"DFS starting from vector "<<start<<" "<<endl;
    dfs(start,adj,visited);
    return 0;
}





// 🔁 6. Traversal (Connected Components)
// Mathematical Idea:

// Partition graph into components
//G=(V,E) can be partitioned into C1,C2,...,Ck
// where each Ci is a connected component
// Algorithm:
// Use BFS or DFS to explore each component
// Example: Graph with 6 vertices and edges (0,1), (0,2), (3,4)
// Connected Components:
// Component 1: 0, 1, 2
// Component 2: 3, 4
// component 3: 5
// input:
// 6 3
// 0 1
// 0 2
// 3 4
// output:
// Connected Components:
// Component 1: 0 1 2 



#include<bits/stdc++.h>
using namespace std;
void dfs(int node,vector<vector<int>>&adj,vector<bool>&visited,vector<int>&component){
    visited[node]=true;
    component.push_back(node);// Add current node to the component
    for(int neighbor:adj[node]){
        if(!visited[neighbor]){
            dfs(neighbor,adj,visited,component);
        }
    }
}
void findConnectedComponents(vector<vector<int>>&adj){
    int n=adj.size();
    vector<bool>visited(n,false);
    vector<vector<int>>component;
    for(int i=0;i<n;i++){
        if(!visited[i]){
            vector<int>currentComponent;
            dfs(i,adj,visited,currentComponent);
            component.push_back(currentComponent);
        }
    }
    // Print connected components
    cout<<"Connected Components:"<<endl;
    for(int i=0;i<component.size();i++){
        cout<<"Component "<<i+1<<" :";
        for(int node:component[i]){
            cout<<node<<" ";// Print nodes in the current component
        }
        cout << endl;
    }

}
int main(){
    int n,m;
    cin>>n>>m;
    vector<vector<int>>adj(n);
    for(int i=0;i<m;i++){
        int u,v;
        cin>>u>>v;
        adj[u].push_back(v);
        adj[v].push_back(u);

    }
    findConnectedComponents(adj);
    return 0;
}








// 🔢 7. Count Nodes & Edges
// Nodes = |V|

// Edges: Undirected:

// |E|=1/2∑deg(v) for v∈V
// Directed:
// |E|=∑out-deg(v) for v∈V
// Example: Graph with 4 vertices and edges (0,1), (0,2), (1,2), (2,3)
// Nodes: 4
// Edges: 4
// input:




#include<bits/stdc++.h>
using namespace std;
int main(){
    int n,m;
    cin>>n>>m;
    vector<vector<int>>adj(n);
    for(int i=0;i<m;i++){
        int u,v;
        cin>>u>>v;
        adj[u].push_back(v);
        adj[v].push_back(u);

    }
    // Count nodes
    int nodeCount=adj.size();
    // Count edges
    int edgeCount=0;
    for(int i=0;i<n;i++){
        edgeCount+=adj[i].size();
    }
    edgeCount/=2; // Each edge is counted twice in an undirected graph
    cout<<"Nodes: "<<nodeCount<<endl;
    cout<<"Edges: "<<edgeCount<<endl;
    return 0;
}





// 🔗 8. Check if Graph is Connected
// Idea:

// Only 1 component
// Algorithm:
// Use BFS or DFS from any vertex
// Count reachable vertices
// If count == |V|, graph is connected
// Example: Graph with 4 vertices and edges (0,1), (0,2), (1,2), (2,3)
// Graph is connected
// input:
// 4 4


#include<bits/stdc++.h>
using namespace std;

void dfs(int node,vector<vector<int>>&adj,vector<bool>&visited,int& count){
    visited[node]=true;
    count++;
    for(int neighbor:adj[node]){
        if(!visited[neighbor]){
            dfs(neighbor,adj,visited,count);
        }
    }
}
int main(){
    int n,m;
    cin>>n>>m;
    vector<vector<int>>adj(n);
    for(int i=0;i<m;i++){
        int u,v;
        cin>>u>>v;
        adj[u].push_back(v);
        adj[v].push_back(u);
    }
    // Check if graph is connected
    vector<bool>visited(n,false);
    int cnt=0;
    dfs(0,adj,visited,cnt);
    if(cnt==0){
        cout<<"Graph is empty."<<endl;
    }
    else if(cnt==n){
        cout<<"Graph is connected."<<endl;
    }
    else{
        cout<<"Graph is not connected."<<endl;
    }
    return 0;
}





// 🔢 9. Number of Connected Components ⭐⭐
// C++:
// Idea:
// Count components using DFS/BFS
// Algorithm:
// Use a visited array
// For each unvisited vertex, perform DFS/BFS and increment component count
// Example: Graph with 6 vertices and edges (0,1), (0,2), (3,4)
// Number of Connected Components: 3
// input:
// 6 3
// 0 1
// 0 2
// 3 4
// output:
// Number of Connected Components: 3




#include<bits/stdc++.h>
using namespace std;
void dfs(int node ,vector<vector<int>>& adj,vector<bool>&visited){
    visited[node]=true;
    for(int neighbor:adj[node]){
        if(!visited[neighbor]){
            dfs(neighbor,adj,visited);
        }
    }
}
int main(){
    int n,m;
    cin>>n>>m;
    vector<vector<int>>adj(n);
    for(int i=0;i<m;i++){
        int u,v;
        cin>>u>>v;
        adj[u].push_back(v);
        adj[v].push_back(u);
    }
    // Count connected components
    vector<bool>visited(n,false);
    int componentCount=0;
    for(int i=0;i<n;i++){
        if(!visited[i]){
            dfs(i,adj,visited);
            componentCount++;
        }
    }
    cout<<"Number of Connected Components: "<<componentCount<<endl;
    return 0;
}



// 🟦 10. Flood Fill (Grid Problem) ⭐⭐
// Mathematical Model:

// Grid = Graph
// Each cell = Node
// Edges = 4 directions (up, down, left, right)
// Idea:
//dfs(x+1,y),dfs(x-1,y),dfs(x,y+1),dfs(x,y-1) for valid neighbors
// Constraints:
// 1. Stay within grid bounds
// 2. Only fill cells with the original color
// 3. Avoid cycles (use visited array)
// Example: 3x3 grid with colors and flood fill starting at (0,0) changing color to 2
// Algorithm:
// Use DFS/BFS to fill connected cells with new color
// Example: 3x3 grid with colors and flood fill starting at (0,0) changing color to 2
// Grid before flood fill:
// 1 1 0
// 1 0 0
// 0 0 1
// Grid after flood fill:
// 2 2 0
// 2 0 0
// 0 0 1
// input:
// 3 3
// 1 1 0
// 1 0 0
// 0 0 1
// 0 0 2
// output:
// Grid after flood fill:
// 2 2 0
// 2 0 0
// 0 0 1



#include<bits/stdc++.h>
using namespace std;
void dfs(int x,int y,vector<vector<int>>&grid,vector<vector<bool>>&visited,int originalColor,int newColor){
    int n=grid.size();
    int m=grid[0].size();
    // Check bounds and color
    if(x<0 || x>=n || y<0 ||y>=m|| visited[x][y] || grid[x][y]!=originalColor){
        return;
    }
    visited[x][y]=true;
    grid[x][y]=newColor;// Fill current cell
    // Explore neighbors
    dfs(x+1,y,grid,visited,originalColor,newColor);
    dfs(x-1,y,grid,visited,originalColor,newColor);
    dfs(x,y+1,grid,visited,originalColor,newColor);
    dfs(x,y-1,grid,visited,originalColor,newColor);
}
int main(){
    int n,m;
    cin>>n>>m;
    vector<vector<int>>grid(n,vector<int>(m));
for(int i=0;i<n;i++){
    for(int j=0;j<m;j++){
        cin>>grid[i][j];
    }
}
int x,y,newColor;
cin>>x>>y>>newColor;
int originalColor=grid[x][y];
vector<vector<bool>>visited(n,vector<bool>(m,false));
dfs(x,y,grid,visited,originalColor,newColor);
// Print the grid after flood fill
cout<<"Grid after flood fill:"<<endl;
for(int i=0;i<n;i++){
    for(int j=0;j<m;j++){
        cout<<grid[i][j]<<" ";// Print the color of each cell
    }
    cout<<endl;
}
return 0;

}





// 🏝️ 11. Number of Islands ⭐⭐⭐
// Mathematical Idea:
// Count connected components in grid
// Each island = 1 component
// Algorithm:
// Use DFS/BFS to explore land cells (1s)
// Mark visited cells to avoid counting the same island multiple times
// Example: 3x3 grid with land and water
// Grid:
// 1 1 0
// 1 0 0
// 0 0 1
// Number of Islands: 2
// idea:
// For each unvisited land cell, perform DFS/BFS and mark all connected land cells as visited. Increment island count for each DFS/BFS call.




#include<bits/stdc++.h>
using namespace std;
void dfs(int x,int y,vector<vector<int>>&grid,vector<vector<bool>>&visited){
    int n=grid.size();
    int m=grid[0].size();
    // Check bounds and land
    if(x<0|| x>=n|| y<0|| y>=m||visited[x][y]|| grid[x][y]==0){
        return;
    }
    visited[x][y]=true;// Mark current cell as visited
    // Explore neighbors
    dfs(x+1,y,grid,visited);
    dfs(x-1,y,grid,visited);
    dfs(x,y+1,grid,visited);
    dfs(x,y-1,grid,visited);
}
int main(){
    int n,m;
    cin>>n>>m;
    vector<vector<int>>grid(n,vector<int>(m));
    for(int i=0;i<n;i++){
        for(int j=0;j<m;j++){
            cin>>grid[i][j];
        }

    }
    vector<vector<bool>>visited(n,vector<bool>(m,false));
    int islandCount=0;
    for(int i=0;i<n;i++){
        for(int j=0;j<m;j++){
            if(grid[i][j]==1 && !visited[i][j]){
                dfs(i,j,grid,visited);
                islandCount++;// Increment island count for each DFS call

            }
        }

    }
    cout<<"Number of Islands: "<<islandCount<<endl;
    return 0;
}




// 🔄 12. Detect Cycle (Undirected Graph)
// Mathematical Idea:

// Cycle exists if:
// There is a back edge (visited neighbor that is not the parent)
//

// visited neighbor != parent
// Algorithm:
// Use DFS
// Check for back edges (visited neighbor that is not the parent)
// Example: Graph with 4 vertices and edges (0,1), (1,2), (2,0), (2,3)
// Graph contains a cycle (0 → 1 → 2 → 0)
// input:
// 4 4
// 0 1
// 1 2
// 2 0
// 2 3
// output:
// Graph contains a cycle (0 → 1 → 2 → 0)



#include<bits/stdc++.h>
using namespace std;
bool dfs(int node ,int parent,vector<vector<int>>&adj,vector<bool>&visited){
    visited[node]= true;
    for(int neighbor:adj[node]){
        if(!visited[neighbor]){
            if(dfs(neighbor,node,adj,visited)){
                return true;// Cycle detected in the recursive call
            }
        }
        else if(neighbor!=parent){
            return true;// Cycle detected
        }
    }
    return false;
}
int main(){
    int n,m;
    cin>>n>>m;
    vector<vector<int>>adj(n);
    for(int i=0;i<m;i++){
        int u,v;
        cin>>u>>v;
        adj[u].push_back(v);
        adj[v].push_back(u);
    }
    vector<bool>visited(n,false);
    bool hasCycle=false;
    for(int i=0;i<n;i++){
        if(!visited[i]){
            if(dfs(i,-1,adj,visited)){
                hasCycle=true;
                break;// No need to check further if a cycle is found
            }
        }

    }
    if(hasCycle){
        cout<<"Graph contains a cycle."<<endl;
    }
    else{
        cout<<"Graph does not contain a cycle."<<endl;
    }
    return 0;
}




// 🔍 2. INSERT in BST
// 🧠 Mathematical Idea
// Insertion is equivalent to finding the correct position in an ordered set.
// We recursively apply:
// x<v⇒go left,x>v⇒go right
// Algorithm:
// If tree is empty, insert new node
// If x < current node value, go left
// If x > current node value, go right
// Example: Insert 5 into BST with values 3, 7, 2, 4
// BST before insertion:
//     3
//    / \
//   2   7
//    \
//     4
// BST after insertion:
//     3
//    / \
//   2   7
//    /
//   4
//    /
//   5
// input:
// 5
// 3 7 2 4



