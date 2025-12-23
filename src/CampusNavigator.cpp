#include "../include/CampusNavigator.h"
#include <iostream>
#include <algorithm>

CampusNavigator::CampusNavigator() 
    : buildingCategoryTree("Campus"), evacuationMode(0) {
    setupCampusMap();
}

void CampusNavigator::setupCampusMap() {
    // Add buildings (vertices) with coordinates
    // Library at (10, 20)
    campusMap.addVertex("Library", 10, 20);
    // Science Building at (30, 40)
    campusMap.addVertex("ScienceBuilding", 30, 40);
    // Dormitory A at (50, 10)
    campusMap.addVertex("DormitoryA", 50, 10);
    // Dormitory B at (60, 30)
    campusMap.addVertex("DormitoryB", 60, 30);
    // Student Center at (35, 25)
    campusMap.addVertex("StudentCenter", 35, 25);
    // Cafeteria at (55, 50)
    campusMap.addVertex("Cafeteria", 55, 50);
    // Emergency Exit A at (5, 5)
    campusMap.addVertex("ExitA", 5, 5);
    // Emergency Exit B at (65, 65)
    campusMap.addVertex("ExitB", 65, 65);
    
    // Add pathways (edges) with distances in meters
    campusMap.addEdge("Library", "StudentCenter", 150);
    campusMap.addEdge("Library", "ExitA", 250);
    campusMap.addEdge("StudentCenter", "ScienceBuilding", 120);
    campusMap.addEdge("StudentCenter", "DormitoryA", 200);
    campusMap.addEdge("ScienceBuilding", "DormitoryB", 180);
    campusMap.addEdge("DormitoryA", "Cafeteria", 300);
    campusMap.addEdge("DormitoryB", "Cafeteria", 150);
    campusMap.addEdge("Cafeteria", "ExitB", 200);
    campusMap.addEdge("ScienceBuilding", "ExitA", 280);
    
    // Add buildings to directory
    addBuilding("LIB001", "Library", "library");
    addBuilding("SCI001", "Science Building", "classroom");
    addBuilding("DOR001", "Dormitory A", "dormitory");
    addBuilding("DOR002", "Dormitory B", "dormitory");
    addBuilding("CEN001", "Student Center", "facility");
    addBuilding("CAF001", "Cafeteria", "facility");
    
    // Build building category tree
    buildingCategoryTree.addChild("Campus", "library");
    buildingCategoryTree.addChild("Campus", "classroom");
    buildingCategoryTree.addChild("Campus", "dormitory");
    buildingCategoryTree.addChild("Campus", "facility");
}

void CampusNavigator::addBuilding(std::string id, std::string name, std::string type) {
    Building building{id, name, type};
    buildingDirectory.insert(id, building);
}

std::vector<std::string> CampusNavigator::findRoute(std::string start, std::string end) {
    // Use Dijkstra's algorithm to find the shortest path
    std::vector<std::string> route = campusMap.dijkstra(start, end);
    
    // Store in backtrack stack for potential backtracking
    for (const auto& location : route) {
        pathBacktrack.push(location);
    }
    
    return route;
}

std::vector<std::vector<std::string>> CampusNavigator::findAlternativeRoutes(
    std::string start, std::string end, int numAlternatives) {
    
    std::vector<std::vector<std::string>> alternatives;
    std::vector<std::string> mainRoute = findRoute(start, end);
    alternatives.push_back(mainRoute);
    
    // In a real implementation, we would calculate k-shortest paths
    // For now, we return the main route
    return alternatives;
}

void CampusNavigator::blockPath(std::string from, std::string to, std::string reason) {
    PathUpdate update{from + "-" + to, true, reason};
    pathUpdates.append(update);
    std::cout << "Path " << from << " -> " << to << " blocked: " << reason << std::endl;
}

void CampusNavigator::unblockPath(std::string from, std::string to) {
    PathUpdate update{from + "-" + to, false, "Path cleared"};
    pathUpdates.append(update);
    std::cout << "Path " << from << " -> " << to << " unblocked" << std::endl;
}

void CampusNavigator::updatePathStatus() {
    // Display all path updates
    std::cout << "\n=== Path Status Updates ===" << std::endl;
    for (int i = 0; i < pathUpdates.getSize(); i++) {
        PathUpdate update = pathUpdates.get(i);
        std::cout << "Path: " << update.pathName << " | Status: " 
                  << (update.isBlocked ? "BLOCKED" : "CLEAR") << " | Reason: " 
                  << update.reason << std::endl;
    }
}

void CampusNavigator::initiateEvacuation(std::string userLocation, std::string userId) {
    User evacuee{userId, userLocation, "ExitA"}; // Default exit
    evacuationQueue.enqueue(evacuee);
    evacuationMode = 1;
    std::cout << "User " << userId << " added to evacuation queue from " << userLocation << std::endl;
}

std::string CampusNavigator::getEvacuationRoute(std::string currentLocation) {
    // Find nearest exit
    std::vector<std::string> exitA = campusMap.dijkstra(currentLocation, "ExitA");
    std::vector<std::string> exitB = campusMap.dijkstra(currentLocation, "ExitB");
    
    std::cout << "Evacuation Routes from " << currentLocation << ":" << std::endl;
    std::cout << "Route to Exit A: ";
    for (const auto& loc : exitA) std::cout << loc << " -> ";
    std::cout << std::endl;
    
    std::cout << "Route to Exit B: ";
    for (const auto& loc : exitB) std::cout << loc << " -> ";
    std::cout << std::endl;
    
    return "Exit route determined";
}

void CampusNavigator::processEvacuationQueue() {
    std::cout << "\n=== Processing Evacuation Queue ===" << std::endl;
    while (!evacuationQueue.isEmpty()) {
        User evacuee = evacuationQueue.dequeue();
        std::cout << "Processing evacuation for user: " << evacuee.userId 
                  << " from " << evacuee.currentLocation << std::endl;
        getEvacuationRoute(evacuee.currentLocation);
    }
    evacuationMode = 0;
}

Building CampusNavigator::findBuilding(std::string buildingId) {
    try {
        return buildingDirectory.get(buildingId);
    } catch (const std::exception& e) {
        std::cout << "Building not found: " << buildingId << std::endl;
        return Building{"", "", ""};
    }
}

std::vector<std::string> CampusNavigator::searchBuildingsByType(std::string type) {
    std::vector<std::string> results;
    // In a real implementation, we would search the tree efficiently
    std::cout << "Searching for buildings of type: " << type << std::endl;
    return results;
}

void CampusNavigator::displayCampusMap() {
    std::cout << "\n=== Campus Map ===" << std::endl;
    auto vertices = campusMap.getVertices();
    for (const auto& vertex : vertices) {
        std::cout << vertex << " -> Adjacent: ";
        auto adjacent = campusMap.getAdjacent(vertex);
        for (const auto& adj : adjacent) {
            double weight = campusMap.getEdgeWeight(vertex, adj);
            std::cout << adj << "(" << weight << "m) ";
        }
        std::cout << std::endl;
    }
}

void CampusNavigator::displayRoute(std::vector<std::string> route) {
    std::cout << "\n=== Optimal Route ===" << std::endl;
    for (size_t i = 0; i < route.size(); i++) {
        std::cout << route[i];
        if (i < route.size() - 1) std::cout << " -> ";
    }
    std::cout << std::endl;
}

void CampusNavigator::displayEvacuationStatus() {
    std::cout << "\n=== Evacuation Status ===" << std::endl;
    std::cout << "Evacuation Mode: " << (evacuationMode ? "ACTIVE" : "INACTIVE") << std::endl;
    std::cout << "Users in Evacuation Queue: " << evacuationQueue.getSize() << std::endl;
}
