#pragma once
#include <iostream>
#include <vector>
#include <string>
#include <unordered_map>
#include <set>
#include <unordered_set>
#include <queue>
#include <stack>

using namespace std;

//
// Created by catac_07fjpav on 11/22/2026.
//


struct ClassInfo {
    string name;
    int locationId;
    int startMinutes; // only fro extra credit
    int endMinutes; // ec
};

struct Student {
    string name;
    string id;
    int residenceId;
    set<string> classes;
};

struct Edge {
    int to;
    int weight;
    bool isOpen = true;
};

class Graph {
    unordered_map<int, vector<Edge>> graph; // by lcoation ID
    unordered_map<int, string> locations;
    //helper for toggle edge
    Edge* findEdge(int u, int v);

public:
    //getters
    const Edge* getEdge(int u, int v) const;
    bool hasVertex(int id) const;

    //building the graph
    void addEdge(int u, int v, int weight, const string& nameU, const string& nameV);
    void toggleEdge(int u, int v);

    //basic graph algos
    unordered_map<int, int> dijkstra(int src, unordered_map<int, int>& parent) const;
    bool stPath(int a, int b) const {
        if (a==b)
            return true;
        if (graph.find(a) == graph.end() || graph.find(b) == graph.end())
            return false;

        set<int> visited;
        queue<int> q;
        visited.insert(a);
        q.push(a);
        while (!q.empty()) {
            int u = q.front();
            q.pop();
            for (const Edge& e : graph.at(u)) {
                if (!e.isOpen)
                    continue;
                int v = e.to;
                if (v == b) {
                    return true;
                }
                if (visited.find(v) == visited.end()) {
                    visited.insert(v);
                    q.push(v);
                }
            }
        }
        return false;
    }
    int mstCost(const unordered_set<int>& vertices) const;
};
