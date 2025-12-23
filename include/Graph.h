#ifndef GRAPH_H
#define GRAPH_H

#include <unordered_map>
#include <vector>
#include <string>
#include <limits>
#include <queue>
#include <algorithm>
#include <cmath>

struct Edge {
    std::string destination;
    double weight; // distance in meters
    
    Edge(std::string dest, double w) : destination(dest), weight(w) {}
};

class Graph {
private:
    std::unordered_map<std::string, std::vector<Edge>> adjacencyList;
    std::unordered_map<std::string, std::pair<double, double>> coordinates; // x, y coordinates
    
public:
    void addVertex(std::string name, double x, double y) {
        if (adjacencyList.find(name) == adjacencyList.end()) {
            adjacencyList[name] = std::vector<Edge>();
            coordinates[name] = {x, y};
        }
    }
    
    void addEdge(std::string from, std::string to, double weight) {
        if (adjacencyList.find(from) != adjacencyList.end() &&
            adjacencyList.find(to) != adjacencyList.end()) {
            adjacencyList[from].push_back(Edge(to, weight));
            adjacencyList[to].push_back(Edge(from, weight)); // undirected graph
        }
    }
    
    std::vector<std::string> getAdjacent(std::string vertex) {
        std::vector<std::string> adjacent;
        if (adjacencyList.find(vertex) != adjacencyList.end()) {
            for (const auto& edge : adjacencyList[vertex]) {
                adjacent.push_back(edge.destination);
            }
        }
        return adjacent;
    }
    
    double getEdgeWeight(std::string from, std::string to) {
        if (adjacencyList.find(from) != adjacencyList.end()) {
            for (const auto& edge : adjacencyList[from]) {
                if (edge.destination == to) {
                    return edge.weight;
                }
            }
        }
        return -1;
    }
    
    std::vector<std::string> dijkstra(std::string start, std::string end) {
        std::unordered_map<std::string, double> distances;
        std::unordered_map<std::string, std::string> previous;
        std::priority_queue<std::pair<double, std::string>,
                          std::vector<std::pair<double, std::string>>,
                          std::greater<std::pair<double, std::string>>> pq;
        
        // Initialize distances
        for (const auto& vertex : adjacencyList) {
            distances[vertex.first] = std::numeric_limits<double>::max();
        }
        distances[start] = 0;
        pq.push({0, start});
        
        while (!pq.empty()) {
            auto [currentDist, currentVertex] = pq.top();
            pq.pop();
            
            if (currentDist > distances[currentVertex]) continue;
            
            for (const auto& edge : adjacencyList[currentVertex]) {
                double newDist = currentDist + edge.weight;
                if (newDist < distances[edge.destination]) {
                    distances[edge.destination] = newDist;
                    previous[edge.destination] = currentVertex;
                    pq.push({newDist, edge.destination});
                }
            }
        }
        
        // Reconstruct path
        std::vector<std::string> path;
        std::string current = end;
        
        while (current != "") {
            path.push_back(current);
            if (previous.find(current) != previous.end()) {
                current = previous[current];
            } else {
                break;
            }
        }
        
        std::reverse(path.begin(), path.end());
        return path;
    }
    
    std::vector<std::string> getVertices() {
        std::vector<std::string> vertices;
        for (const auto& vertex : adjacencyList) {
            vertices.push_back(vertex.first);
        }
        return vertices;
    }
    
    std::pair<double, double> getCoordinates(std::string vertex) {
        if (coordinates.find(vertex) != coordinates.end()) {
            return coordinates[vertex];
        }
        return {0, 0};
    }
    
    double getHeuristic(std::string current, std::string goal) {
        auto [x1, y1] = getCoordinates(current);
        auto [x2, y2] = getCoordinates(goal);
        return sqrt((x2 - x1) * (x2 - x1) + (y2 - y1) * (y2 - y1));
    }
};

#endif
