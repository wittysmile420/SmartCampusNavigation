#include <iostream>
#include "../include/CampusNavigator.h"
#include "../include/Stack.h"
#include "../include/Queue.h"
#include "../include/LinkedList.h"
#include "../include/Tree.h"
#include "../include/HashTable.h"

void displayMenu() {
    std::cout << "\n========================================" << std::endl;
    std::cout << "   Smart Campus Navigation System" << std::endl;
    std::cout << "========================================" << std::endl;
    std::cout << "1. Display Campus Map" << std::endl;
    std::cout << "2. Find Route Between Locations" << std::endl;
    std::cout << "3. Find Alternative Routes" << std::endl;
    std::cout << "4. Block/Unblock Path" << std::endl;
    std::cout << "5. View Path Updates" << std::endl;
    std::cout << "6. Initiate Evacuation" << std::endl;
    std::cout << "7. Get Evacuation Route" << std::endl;
    std::cout << "8. Process Evacuation Queue" << std::endl;
    std::cout << "9. Find Building" << std::endl;
    std::cout << "10. Display Evacuation Status" << std::endl;
    std::cout << "11. Demo All Features" << std::endl;
    std::cout << "0. Exit" << std::endl;
    std::cout << "========================================" << std::endl;
}

void demoAllFeatures(CampusNavigator& navigator) {
    std::cout << "\n\n====== DEMONSTRATING ALL FEATURES ======\n" << std::endl;
    
    // Display campus map
    navigator.displayCampusMap();
    
    // Find a route
    std::cout << "\n--- Finding route from Library to Cafeteria ---" << std::endl;
    std::vector<std::string> route = navigator.findRoute("Library", "Cafeteria");
    navigator.displayRoute(route);
    
    // Block a path
    std::cout << "\n--- Blocking a path ---" << std::endl;
    navigator.blockPath("Library", "StudentCenter", "Construction in progress");
    
    // View path updates
    navigator.updatePathStatus();
    
    // Initiate evacuation
    std::cout << "\n--- Initiating Evacuation ---" << std::endl;
    navigator.initiateEvacuation("Library", "User001");
    navigator.initiateEvacuation("ScienceBuilding", "User002");
    navigator.initiateEvacuation("DormitoryA", "User003");
    
    // Get evacuation route
    std::cout << "\n--- Getting Evacuation Route ---" << std::endl;
    navigator.getEvacuationRoute("Library");
    
    // Display evacuation status
    navigator.displayEvacuationStatus();
    
    // Process evacuation queue
    navigator.processEvacuationQueue();
    
    // Display evacuation status after processing
    navigator.displayEvacuationStatus();
    
    // Find building
    std::cout << "\n--- Finding a Building ---" << std::endl;
    Building lib = navigator.findBuilding("LIB001");
    std::cout << "Building ID: " << lib.id << ", Name: " << lib.name 
              << ", Type: " << lib.type << std::endl;
}

int main() {
    CampusNavigator navigator;
    int choice;
    
    while (true) {
        displayMenu();
        std::cout << "Enter your choice: ";
        std::cin >> choice;
        
        switch (choice) {
        case 1:
            navigator.displayCampusMap();
            break;
            
        case 2: {
            std::string start, end;
            std::cout << "Available locations: Library, ScienceBuilding, DormitoryA, DormitoryB, StudentCenter, Cafeteria, ExitA, ExitB\n";
            std::cout << "Enter start location: ";
            std::cin >> start;
            std::cout << "Enter end location: ";
            std::cin >> end;
            
            std::vector<std::string> route = navigator.findRoute(start, end);
            navigator.displayRoute(route);
            break;
        }
            
        case 3: {
            std::string start, end;
            std::cout << "Enter start location: ";
            std::cin >> start;
            std::cout << "Enter end location: ";
            std::cin >> end;
            
            auto alternatives = navigator.findAlternativeRoutes(start, end, 3);
            std::cout << "Found " << alternatives.size() << " route(s)" << std::endl;
            for (size_t i = 0; i < alternatives.size(); i++) {
                std::cout << "Route " << (i + 1) << ": ";
                for (const auto& loc : alternatives[i]) {
                    std::cout << loc << " -> ";
                }
                std::cout << std::endl;
            }
            break;
        }
            
        case 4: {
            int action;
            std::string from, to, reason;
            std::cout << "1. Block Path\n2. Unblock Path\nChoose: ";
            std::cin >> action;
            
            if (action == 1) {
                std::cout << "Enter from location: ";
                std::cin >> from;
                std::cout << "Enter to location: ";
                std::cin >> to;
                std::cout << "Enter reason for blocking: ";
                std::cin.ignore();
                std::getline(std::cin, reason);
                navigator.blockPath(from, to, reason);
            } else {
                std::cout << "Enter from location: ";
                std::cin >> from;
                std::cout << "Enter to location: ";
                std::cin >> to;
                navigator.unblockPath(from, to);
            }
            break;
        }
            
        case 5:
            navigator.updatePathStatus();
            break;
            
        case 6: {
            std::string location, userId;
            std::cout << "Enter user location: ";
            std::cin >> location;
            std::cout << "Enter user ID: ";
            std::cin >> userId;
            navigator.initiateEvacuation(location, userId);
            break;
        }
            
        case 7: {
            std::string location;
            std::cout << "Enter current location: ";
            std::cin >> location;
            navigator.getEvacuationRoute(location);
            break;
        }
            
        case 8:
            navigator.processEvacuationQueue();
            break;
            
        case 9: {
            std::string buildingId;
            std::cout << "Available buildings: LIB001, SCI001, DOR001, DOR002, CEN001, CAF001\n";
            std::cout << "Enter building ID: ";
            std::cin >> buildingId;
            Building building = navigator.findBuilding(buildingId);
            if (building.id != "") {
                std::cout << "Building: " << building.name << " (Type: " << building.type << ")" << std::endl;
            }
            break;
        }
            
        case 10:
            navigator.displayEvacuationStatus();
            break;
            
        case 11:
            demoAllFeatures(navigator);
            break;
            
        case 0:
            std::cout << "Exiting... Thank you for using Smart Campus Navigation!" << std::endl;
            return 0;
            
        default:
            std::cout << "Invalid choice! Please try again." << std::endl;
        }
    }
    
    return 0;
}
