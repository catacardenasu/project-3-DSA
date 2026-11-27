#include <iostream>
#include <vector>
#include <string>
#include <unordered_map>
#include <set>
#include <unordered_set>

using namespace std;

//
// Created by catac_07fjpav on 11/22/2026.
//

#ifndef PROJECT3_GRAPH_H
#define PROJECT3_GRAPH_H

struct ClassInfo {
    string name;
    int locationId;
    int startMinutes; // only fro extra credit
    int endMinutes;
};

struct Student {
    string name;
    string id;
    int residenceId;
    set<string> classes;  // std::set keeps codes sorted, which printShortestEdges needs
};

struct Edge {
    int to;
    int weight;
    bool isOpen;
};

class Graph {
    unordered_map<int, vector<Edge>> graph; // by lcoation ID
    unordered_map<int, string> locations;
    Edge* findEdge(int u, int v);

public:
    void addEdge(int u, int v, int weight, const string& nameU, const string& nameV);
    bool hasVertex(int id) const;
    void toggleEdge(int u, int v);
    string edgeStatus(int u, int v);
    bool isConnected(int a, int b) const;
    unordered_map<int, int> shortestDistances(int src, unordered_map<int, int>& parent) const;
    int shortestDistance(int src, int dst) const;
    int mstCost(const unordered_set<int>& vertices) const;
};


#endif //PROJECT3_GRAPH_H