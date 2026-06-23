// ============================================================
// FraudGraph.cpp
// Graph implementation for transaction network & fraud detection
//
// DSA Concept: Directed Graph using Adjacency List
// - Each customer is a vertex
// - Each transaction creates a directed edge (sender -> receiver)
// - Supports Transaction Network Analysis (BFS), Fraud Chain
//   Investigation (DFS), and Cycle Detection
//
// Fraud Detection Rule:
//   Cycle in transaction graph = potential circular money
//   transfer = possible fraud/money laundering
//
// Time Complexities:
//   Add Edge:        O(1) amortized
//   Remove Edge:     O(E) where E = edges for that vertex
//   BFS Traversal:   O(V + E)
//   DFS Traversal:   O(V + E)
//   Cycle Detection: O(V + E)
// ============================================================

#pragma once

#include <iostream>
#include <unordered_map>
#include <vector>
#include <queue>    // For BFS
#include <set>

using namespace std;

// ============================================================
// FraudGraph Class
// Represents the transaction network as a directed graph
//
// Adjacency List:
//   unordered_map<int, vector<int>>
//   Key = Customer ID, Value = List of receivers
//
// Example:
//   101 pays 102: adjList[101] = {102}
//   102 pays 103: adjList[102] = {103}
//   103 pays 101: adjList[103] = {101}  <- Creates a CYCLE!
// ============================================================
class FraudGraph {
private:
    unordered_map<int, vector<int>> adjList;

    // --------------------------------------------------------
    // Private Helper: DFS for cycle detection
    //
    // Uses three-color algorithm:
    //   0 = WHITE (unvisited)
    //   1 = GRAY  (in current DFS path / recursion stack)
    //   2 = BLACK (fully processed)
    //
    // Cycle exists if we visit a GRAY node (back edge found)
    // --------------------------------------------------------
    bool hasCycleDFS(int node, unordered_map<int, int>& color) {
        color[node] = 1;  // Mark GRAY

        for (int neighbor : adjList[node]) {
            if (color.find(neighbor) != color.end() && color[neighbor] == 1) {
                return true;  // Back edge -> cycle!
            }
            if (color.find(neighbor) == color.end() || color[neighbor] == 0) {
                if (adjList.find(neighbor) != adjList.end()) {
                    if (hasCycleDFS(neighbor, color)) {
                        return true;
                    }
                }
            }
        }

        color[node] = 2;  // Mark BLACK
        return false;
    }

    // Private Helper: DFS traversal utility for Fraud Chain Investigation
    void dfsHelper(int node, set<int>& visited) {
        visited.insert(node);
        cout << "  -> Customer " << node << endl;

        if (adjList.find(node) != adjList.end()) {
            for (int neighbor : adjList[node]) {
                if (visited.find(neighbor) == visited.end()) {
                    dfsHelper(neighbor, visited);
                }
            }
        }
    }

public:
    FraudGraph() {}

    // Add a directed edge from sender to receiver
    void addEdge(int sender, int receiver) {
        adjList[sender].push_back(receiver);
        // Ensure receiver exists in graph even with no outgoing edges
        if (adjList.find(receiver) == adjList.end()) {
            adjList[receiver] = vector<int>();
        }
    }

    // Remove a directed edge (used during rollback)
    void removeEdge(int sender, int receiver) {
        if (adjList.find(sender) == adjList.end()) return;

        vector<int>& edges = adjList[sender];
        for (int i = 0; i < (int)edges.size(); i++) {
            if (edges[i] == receiver) {
                edges.erase(edges.begin() + i);
                break;
            }
        }
    }

    // --------------------------------------------------------
    // Transaction Network Analysis (Breadth-First Search)
    //
    // Algorithm:
    //   1. Start from given node, add to queue
    //   2. While queue not empty:
    //      a. Dequeue front node
    //      b. Process it
    //      c. Enqueue all unvisited neighbors
    //   3. Visits nodes level by level
    //
    // Time Complexity: O(V + E)
    // --------------------------------------------------------
    void bfsTraversal(int startNode) {
        if (adjList.find(startNode) == adjList.end()) {
            cout << "  [!] Customer " << startNode
                 << " has no transaction history in graph." << endl;
            return;
        }

        cout << "\n  ============ TRANSACTION NETWORK ANALYSIS (BFS) ============" << endl;
        cout << "  Starting from Customer: " << startNode << endl;
        cout << "  ------------------------------------------------------------" << endl;

        set<int> visited;
        queue<int> bfsQueue;

        visited.insert(startNode);
        bfsQueue.push(startNode);
        int level = 0;

        while (!bfsQueue.empty()) {
            int levelSize = bfsQueue.size();
            cout << "  Level " << level << ": ";

            for (int i = 0; i < levelSize; i++) {
                int current = bfsQueue.front();
                bfsQueue.pop();
                cout << current << " ";

                if (adjList.find(current) != adjList.end()) {
                    for (int neighbor : adjList[current]) {
                        if (visited.find(neighbor) == visited.end()) {
                            visited.insert(neighbor);
                            bfsQueue.push(neighbor);
                        }
                    }
                }
            }
            cout << endl;
            level++;
        }

        cout << "  ------------------------------------------------------------" << endl;
        cout << "  Network Analysis Complete!" << endl;
    }

    // --------------------------------------------------------
    // Fraud Chain Investigation (Depth-First Search)
    //
    // Algorithm:
    //   1. Start from given node
    //   2. Go as deep as possible along each branch
    //   3. Backtrack when no unvisited neighbor
    //   Uses recursion (implicit stack)
    //
    // Time Complexity: O(V + E)
    // --------------------------------------------------------
    void dfsTraversal(int startNode) {
        if (adjList.find(startNode) == adjList.end()) {
            cout << "  [!] Customer " << startNode
                 << " has no transaction history in graph." << endl;
            return;
        }

        cout << "\n  ============ FRAUD CHAIN INVESTIGATION (DFS) ============" << endl;
        cout << "  Starting from Customer: " << startNode << endl;
        cout << "  ---------------------------------------------------------" << endl;

        set<int> visited;
        dfsHelper(startNode, visited);

        cout << "  ---------------------------------------------------------" << endl;
        cout << "  Investigation Complete!" << endl;
    }

    // --------------------------------------------------------
    // Cycle Detection
    // Returns true if cycle found (potential fraud)
    // Time Complexity: O(V + E)
    // --------------------------------------------------------
    bool detectCycle() {
        unordered_map<int, int> color;

        // Initialize all nodes as WHITE
        for (auto& pair : adjList) {
            color[pair.first] = 0;
        }

        // Run DFS from each unvisited node
        for (auto& pair : adjList) {
            if (color[pair.first] == 0) {
                if (hasCycleDFS(pair.first, color)) {
                    return true;
                }
            }
        }

        return false;
    }

    // Display the adjacency list
    void displayGraph() {
        if (adjList.empty()) {
            cout << "  [!] Transaction graph is empty." << endl;
            return;
        }

        cout << "\n  ============ TRANSACTION GRAPH ============" << endl;
        cout << "  (Adjacency List Representation)" << endl;
        cout << "  ---------------------------------------------" << endl;

        for (auto& pair : adjList) {
            cout << "  Customer " << pair.first << " -> ";
            if (pair.second.empty()) {
                cout << "(no outgoing transactions)";
            }
            else {
                for (int i = 0; i < (int)pair.second.size(); i++) {
                    cout << pair.second[i];
                    if (i < (int)pair.second.size() - 1) cout << ", ";
                }
            }
            cout << endl;
        }

        cout << "  ---------------------------------------------" << endl;
    }

    // Get all nodes in the graph
    vector<int> getAllNodes() {
        vector<int> nodes;
        for (auto& pair : adjList) {
            nodes.push_back(pair.first);
        }
        return nodes;
    }

    bool isEmpty() {
        return adjList.empty();
    }
};
