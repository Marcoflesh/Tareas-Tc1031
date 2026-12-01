/*
 * graph.h
 *
 *  Created on: 20/11/2026
*   Author: Marco Hdz
 */

#ifndef GRAPH_H
#define GRAPH_H

#include <string>
#include <sstream>
#include <vector>
#include <queue>
#include <stack>
#include <list>
#include <algorithm>

using namespace std;

class Graph {
private:
    int nodes;
    vector<int>* lists;
    int* matrix;

    void addEdgeAdjList(int, int);
    void addEdgeAdjMatrix(int, int);
    void sortAdjList();
    string depthH(int, int, stack<int>&, list<int>&, vector<vector<int>>&);
    string breathH(int, int, queue<int>&, list<int>&, vector<vector<int>>&);
    string print_v(list<int>);
    string print_p(vector<vector<int>>&, int, int);
    bool contains(list<int>, int);

public:
    Graph();
    void loadGraphList(string, int);
    void loadGraphMat(string, int, int);
    string printAdjList();
    string printAdjMat();
    string DFS(int, int);
    string BFS(int, int);
};

Graph::Graph() {
    nodes = 0;
    lists = 0;
    matrix = 0;
}

void Graph::loadGraphList(string data, int a) {
    nodes = a;
    lists = new vector<int>[nodes];

    stringstream ss{data};
    string par;
    while (ss >> par) {
        unsigned int coma = par.find(',');
        int u = stoi(par.substr(1, coma - 1));
        int v = stoi(par.substr(coma + 1, par.size() - coma - 2));
        addEdgeAdjList(u, v);
    }
    sortAdjList();
}

void Graph::loadGraphMat(string data, int a, int b) {
    nodes = a;
    matrix = new int[a * b];
    for (int i = 0; i < a * b; i++) {
        matrix[i] = 0;
    }
    stringstream ss(data);
    string pair;
    while (ss >> pair) {
        unsigned int coma = pair.find(',');
        int u = stoi(pair.substr(1, coma - 1));
        int v = stoi(pair.substr(coma + 1, pair.size() - coma - 2));
        addEdgeAdjMatrix(u, v);
    }
}

void Graph::addEdgeAdjList(int u, int v) {
    lists[u].push_back(v);
    lists[v].push_back(u);
}

void Graph::addEdgeAdjMatrix(int u, int v) {
    matrix[u * nodes + v] = 1;
    matrix[v * nodes + u] = 1;
}

void Graph::sortAdjList() {
    for (int i = 0; i < nodes; i++) {
        sort(lists[i].begin(), lists[i].end());
    }
}

string Graph::printAdjList() {
    stringstream aux;
    for (int i = 0; i < nodes; i++) {
        aux << "vertex " << i << " :";
        for (unsigned int j = 0; j < lists[i].size(); j++) {
            aux << " " << lists[i][j];
        }
        aux << " ";
    }
    return aux.str();
}

string Graph::printAdjMat() {
    stringstream aux;
    for (int i = 0; i < nodes; i++) {
        for (int j = 0; j < nodes; j++) {
            aux << matrix[i * nodes + j] << " ";
        }
    }
    return aux.str();
}

string Graph::DFS(int start, int goal) {
    stack<int> st;
    list<int> visited;
    vector<vector<int>> paths(nodes, vector<int>(1, - 1));

    st.push(start);
    string valor = depthH(start, goal, st, visited, paths);
    valor = valor + print_p(paths, start, goal);

    return valor;
}

string Graph::depthH(int current, int goal, stack<int>& st, list<int>& visited,
    vector<vector<int>>& paths) {
    
    if (current == goal) {
        visited.push_back(current);
        return print_v(visited);
    } else if (st.empty()) {return "node not found";}
    else {
        current = st.top();
        st.pop();
        visited.push_back(current);

        for (unsigned int i = 0; i < lists[current].size(); i++) {
            int vecino = lists[current][i];
            if (!contains(visited, vecino)) {
                st.push(vecino);
                paths[vecino][0] = current;
            }
        }
        if (st.empty()) {return "node not found";}
        
        return depthH(st.top(), goal, st, visited, paths);
    } 
}

string Graph::BFS(int start, int goal) {
    queue<int> qu;
    list<int> visited;
    vector<vector<int>> paths(nodes, vector<int>(1, -1));

    qu.push(start);
    string valor = breathH(start, goal, qu, visited, paths);
    valor = valor + print_p(paths, start, goal);

    return valor;
}

string Graph::breathH(int current, int goal, queue<int>& qu, list<int>& visited,
    vector<vector<int>>& paths) {
    if (current == goal) {
        visited.push_back(current);
        return print_v(visited);
    } else if (qu.empty()) {return "node not found";}
    else {
        current = qu.front();
        qu.pop();
        visited.push_back(current);

        for (unsigned int i = 0; i < lists[current].size(); i++) {
            int vecino = lists[current][i];
            if (!contains(visited, vecino)) {
                qu.push(vecino);
                if (paths[vecino][0] == -1) {
                    paths[vecino][0] = current;
                }
            }
        }
        if (qu.empty()) {return "node not found";}

        return breathH(qu.front(), goal, qu, visited, paths);
    }
}

bool Graph::contains(list<int> ls, int node) {
    return find(ls.begin(), ls.end(), node) != ls.end();
}

string Graph::print_v(list<int> q) {
    stringstream aux;
    aux << "visited: ";
    while (!q.empty()) {
        aux << q.front() << " ";
        q.pop_front();
    }
    return aux.str();
}

string Graph::print_p(vector<vector<int>>& path, int start, int goal) {
    int node = path[goal][0];
    stack<int> reverse;
    reverse.push(goal);
    stringstream aux;
    aux << "path:";
    while (node != start) {
        reverse.push(node);
        node = path[node][0];
    }
    reverse.push(start);
    while (!reverse.empty()) {
        aux << " " << reverse.top();
        reverse.pop();
    }
    return aux.str();
}

#endif