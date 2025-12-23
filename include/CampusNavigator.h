#ifndef CAMPUS_NAVIGATOR_H
#define CAMPUS_NAVIGATOR_H

#include "Graph.h"
#include "Stack.h"
#include "Queue.h"
#include "LinkedList.h"
#include "Tree.h"
#include "HashTable.h"
#include <string>
#include <vector>

struct Building {
    std::string id;
    std::string name;
    std::string type; // library, dormitory, classroom, etc.
};

struct User {
    std::string userId;
    std::string currentLocation;
    std::string destinationLocation;
};

struct PathUpdate {
    std::string pathName;
    bool isBlocked;
    std::string reason;
};

class CampusNavigator {
private:
    Graph campusMap;
    HashTable<std::string, Building> buildingDirectory;
    LinkedList<PathUpdate> pathUpdates;
    Stack<std::string> pathBacktrack;
    Queue<User> evacuationQueue;
    Tree<std::string> buildingCategoryTree;
    int evacuationMode;
    
public:
    CampusNavigator();
    
    // Campus setup
    void setupCampusMap();
    void addBuilding(std::string id, std::string name, std::string type);
    
    // Navigation
    std::vector<std::string> findRoute(std::string start, std::string end);
    std::vector<std::vector<std::string>> findAlternativeRoutes(std::string start, std::string end, int numAlternatives);
    
    // Path management
    void blockPath(std::string from, std::string to, std::string reason);
    void unblockPath(std::string from, std::string to);
    void updatePathStatus();
    
    // Evacuation
    void initiateEvacuation(std::string userLocation, std::string userId);
    std::string getEvacuationRoute(std::string currentLocation);
    void processEvacuationQueue();
    
    // Building search
    Building findBuilding(std::string buildingId);
    std::vector<std::string> searchBuildingsByType(std::string type);
    
    // Display
    void displayCampusMap();
    void displayRoute(std::vector<std::string> route);
    void displayEvacuationStatus();
};

#endif
