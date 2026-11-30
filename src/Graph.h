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

public:
    //getters
    Edge* getEdge(int u, int v) {
        auto it = graph.find(u);
        if (it == graph.end())
            return nullptr;
        for (Edge& e : it->second)
            if (e.to == v)
                return &e;
        return nullptr;
    }
    bool hasVertex(int id) const {
        return graph.find(id) != graph.end();
    }

    //building the graph
    void addEdge(int u, int v, int weight, const string& nameU, const string& nameV) {
        graph[u].push_back(Edge{v, weight, true});
        graph[v].push_back(Edge{u, weight, true});
        locations[u] = nameU;
        locations[v] = nameV;
    }
    void toggleEdge(int u, int v) {
        Edge* forward = getEdge(u, v);
        Edge* backward = getEdge(v, u);
        if (forward != nullptr)
            forward->isOpen  = !forward->isOpen;
        if (backward != nullptr)
            backward->isOpen = !backward->isOpen;
    }

    //basic graph algos
    unordered_map<int, int> dijkstra(int src, unordered_map<int, int>& parent) const {
        unordered_map<int, int> dist;
        parent.clear();
        for (const auto& entry : graph)
            dist[entry.first] = INT_MAX;
        dist[src] = 0;
        priority_queue<pair<int, int>, vector<pair<int, int>>, greater<pair<int, int>>> pq;
        pq.push({0, src});
        while (!pq.empty()) {
            int d = pq.top().first;
            int u = pq.top().second;
            pq.pop();

            if (d > dist[u])
                continue;
            auto it = graph.find(u);
            if (it == graph.end())
                continue;
            for (const Edge& e : it->second) {
                if (!e.isOpen)
                    continue;

                int newDist = d + e.weight;
                if (newDist < dist[e.to]) { //relaxing
                    dist[e.to] = newDist;
                    parent[e.to] = u;
                    pq.push({newDist, e.to});
                }
            }
        }
        return dist;
    }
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
    int mstCost(const unordered_set<int>& vertices) const {
        if (vertices.empty())
            return 0;
        priority_queue<pair<int, int>, vector<pair<int, int>>, greater<pair<int, int>>> pq;

        unordered_set<int> visited;
        int result = 0;
        pq.push({0, *vertices.begin()});

        while (!pq.empty()) {
            int weight = pq.top().first;
            int u = pq.top().second;
            pq.pop();

            if (visited.find(u) != visited.end()) {
                continue;
            }

            result += weight;
            visited.insert(u);
            for (const Edge& e : graph.at(u)) {
                if (!e.isOpen)
                    continue;
                if (!vertices.count(e.to))
                    continue;
                if (visited.find(e.to) == visited.end())
                    pq.push({e.weight, e.to});
            }
        }
        return result;
    }
};
