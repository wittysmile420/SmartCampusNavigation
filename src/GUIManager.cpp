#include "../include/GUIManager.h"
#include <iostream>
#include <sstream>

GUIManager::GUIManager(CampusNavigator& nav)
    : window(sf::VideoMode(1200, 800), "Smart Campus Navigation"),
      navigator(nav),
      selectedStart(""),
      selectedEnd(""),
      showingRoute(false),
      statusMessage("Click 'Find Route' to start"),
      mode(0) {
    window.setFramerateLimit(60);
    
    // Try to load font from common locations
    if (!font.loadFromFile("C:\\Windows\\Fonts\\arial.ttf")) {
        if (!font.loadFromFile("/usr/share/fonts/truetype/dejavu/DejaVuSans.ttf")) {
            // Font loading might fail on some systems, but program continues
            std::cerr << "Warning: Could not load font, text display may not work\n";
        }
    }
}

void GUIManager::initialize() {
    // Create buildings
    buildings.push_back(std::make_unique<BuildingGUI>("Library", "Library", 150, 150));
    buildings.push_back(std::make_unique<BuildingGUI>("ScienceBuilding", "Science Bldg", 300, 250));
    buildings.push_back(std::make_unique<BuildingGUI>("DormitoryA", "Dorm A", 450, 100));
    buildings.push_back(std::make_unique<BuildingGUI>("DormitoryB", "Dorm B", 500, 200));
    buildings.push_back(std::make_unique<BuildingGUI>("StudentCenter", "Student Center", 300, 180));
    buildings.push_back(std::make_unique<BuildingGUI>("Cafeteria", "Cafeteria", 450, 350));
    
    // Create exits
    exits.push_back(std::make_unique<ExitGUI>("Exit A", 80, 100));
    exits.push_back(std::make_unique<ExitGUI>("Exit B", 550, 450));
    
    // Create buttons
    buttons.push_back(std::make_unique<Button>(50, 650, 120, 40, "Find Route", 0));
    buttons.push_back(std::make_unique<Button>(180, 650, 120, 40, "Block Path", 1));
    buttons.push_back(std::make_unique<Button>(310, 650, 120, 40, "Evacuate", 2));
    buttons.push_back(std::make_unique<Button>(440, 650, 120, 40, "Clear Route", 3));
    buttons.push_back(std::make_unique<Button>(570, 650, 150, 40, "Show All Paths", 4));
    buttons.push_back(std::make_unique<Button>(730, 650, 120, 40, "Reset", 5));
}

void GUIManager::run() {
    initialize();
    
    while (window.isOpen()) {
        processEvents();
        update();
        
        window.clear(sf::Color::White);
        
        // Draw everything
        drawCampusMap();
        drawPathways();
        drawBuildings();
        drawExits();
        drawRoute();
        drawButtons();
        drawUI();
        
        window.display();
    }
}

void GUIManager::processEvents() {
    sf::Event event;
    while (window.pollEvent(event)) {
        if (event.type == sf::Event::Closed) {
            window.close();
        } else if (event.type == sf::Event::MouseButtonPressed) {
            handleMouseClick(sf::Vector2f(event.mouseButton.x, event.mouseButton.y));
        } else if (event.type == sf::Event::MouseMoved) {
            handleMouseMove(sf::Vector2f(event.mouseMove.x, event.mouseMove.y));
        }
    }
}

void GUIManager::handleMouseMove(sf::Vector2f mousePos) {
    for (auto& button : buttons) {
        button->update(mousePos);
    }
}

void GUIManager::handleMouseClick(sf::Vector2f mousePos) {
    // Check if a building was clicked
    for (auto& building : buildings) {
        if (building->isClicked(mousePos)) {
            if (mode == 0) {
                selectedStart = building->buildingId;
                building->highlight();
                statusMessage = "Selected Start: " + building->name + " | Now select destination";
                mode = 2;
                return;
            } else if (mode == 2) {
                selectedEnd = building->buildingId;
                building->highlight();
                statusMessage = "Start: " + selectedStart + " | End: " + selectedEnd + " | Click 'Find Route'";
                mode = 0;
                return;
            }
        }
    }
    
    // Check if a button was clicked
    for (auto& button : buttons) {
        if (button->isClicked(mousePos)) {
            switch (button->id) {
            case 0: // Find Route
                if (!selectedStart.empty() && !selectedEnd.empty()) {
                    currentRoute = navigator.findRoute(selectedStart, selectedEnd);
                    showingRoute = true;
                    std::string routeStr = "Route: ";
                    for (const auto& loc : currentRoute) {
                        routeStr += loc + " -> ";
                    }
                    statusMessage = routeStr;
                } else {
                    statusMessage = "Please select both start and end locations";
                }
                break;
                
            case 1: // Block Path
                statusMessage = "Path blocking feature - interact via console";
                break;
                
            case 2: // Evacuate
                if (!selectedStart.empty()) {
                    navigator.initiateEvacuation(selectedStart, "User001");
                    statusMessage = "Evacuation initiated from " + selectedStart;
                } else {
                    statusMessage = "Select a starting location first";
                }
                break;
                
            case 3: // Clear Route
                currentRoute.clear();
                showingRoute = false;
                selectedStart = "";
                selectedEnd = "";
                statusMessage = "Route cleared. Select new locations.";
                // Reset building colors
                for (auto& b : buildings) {
                    b->normal();
                }
                break;
                
            case 4: // Show All Paths
                statusMessage = "Showing all campus pathways";
                break;
                
            case 5: // Reset
                currentRoute.clear();
                showingRoute = false;
                selectedStart = "";
                selectedEnd = "";
                mode = 0;
                statusMessage = "Reset. Click 'Find Route' to start";
                for (auto& b : buildings) {
                    b->normal();
                }
                break;
            }
            return;
        }
    }
}

void GUIManager::update() {
    // Update logic here
}

void GUIManager::drawCampusMap() {
    // Draw campus boundary
    sf::RectangleShape boundary(sf::Vector2f(1000, 500));
    boundary.setPosition(20, 50);
    boundary.setFillColor(sf::Color::Transparent);
    boundary.setOutlineColor(sf::Color::Black);
    boundary.setOutlineThickness(2.0f);
    window.draw(boundary);
}

void GUIManager::drawPathways() {
    // Draw pathways between buildings as lines
    sf::Color pathColor(200, 200, 200);
    float thickness = 2.0f;
    
    // Define pathway connections
    std::vector<std::pair<sf::Vector2f, sf::Vector2f>> pathways = {
        {{150, 150}, {300, 180}},    // Library to StudentCenter
        {{300, 180}, {300, 250}},    // StudentCenter to ScienceBuilding
        {{300, 250}, {500, 200}},    // ScienceBuilding to DormitoryB
        {{450, 100}, {300, 180}},    // DormitoryA to StudentCenter
        {{450, 100}, {450, 350}},    // DormitoryA to Cafeteria
        {{500, 200}, {450, 350}},    // DormitoryB to Cafeteria
        {{150, 150}, {80, 100}},     // Library to ExitA
        {{300, 250}, {80, 100}},     // ScienceBuilding to ExitA
        {{450, 350}, {550, 450}},    // Cafeteria to ExitB
    };
    
    for (const auto& pathway : pathways) {
        sf::Vertex line[] = {
            sf::Vertex(pathway.first, pathColor),
            sf::Vertex(pathway.second, pathColor)
        };
        window.draw(line, 2, sf::Lines);
    }
}

void GUIManager::drawBuildings() {
    for (auto& building : buildings) {
        building->draw(window);
        
        // Draw building labels
        sf::Text label(building->name, font, 10);
        label.setPosition(building->x - 20, building->y - 40);
        label.setFillColor(sf::Color::Black);
        window.draw(label);
    }
}

void GUIManager::drawExits() {
    for (auto& exit : exits) {
        exit->draw(window);
        
        // Draw exit labels
        sf::Text label(exit->name, font, 10);
        label.setPosition(exit->x - 20, exit->y + 20);
        label.setFillColor(sf::Color::Red);
        window.draw(label);
    }
}

void GUIManager::drawRoute() {
    if (!showingRoute || currentRoute.empty()) return;
    
    // Define building positions for route drawing
    std::map<std::string, sf::Vector2f> positions = {
        {"Library", {150, 150}},
        {"StudentCenter", {300, 180}},
        {"ScienceBuilding", {300, 250}},
        {"DormitoryA", {450, 100}},
        {"DormitoryB", {500, 200}},
        {"Cafeteria", {450, 350}},
        {"ExitA", {80, 100}},
        {"ExitB", {550, 450}}
    };
    
    // Draw route as highlighted path
    for (size_t i = 0; i < currentRoute.size() - 1; i++) {
        auto it1 = positions.find(currentRoute[i]);
        auto it2 = positions.find(currentRoute[i + 1]);
        
        if (it1 != positions.end() && it2 != positions.end()) {
            sf::Vertex line[] = {
                sf::Vertex(it1->second, sf::Color::Red),
                sf::Vertex(it2->second, sf::Color::Red)
            };
            window.draw(line, 2, sf::Lines);
        }
    }
}

void GUIManager::drawButtons() {
    for (auto& button : buttons) {
        button->draw(window, font);
    }
}

void GUIManager::drawUI() {
    // Draw title
    sf::Text title("Smart Campus Navigation - GUI", font, 20);
    title.setPosition(20, 10);
    title.setFillColor(sf::Color::Black);
    window.draw(title);
    
    // Draw status message
    sf::Text status(statusMessage, font, 12);
    status.setPosition(20, 580);
    status.setFillColor(sf::Color::Black);
    window.draw(status);
    
    // Draw legend
    sf::Text legendTitle("Legend:", font, 12);
    legendTitle.setPosition(20, 610);
    legendTitle.setFillColor(sf::Color::Black);
    window.draw(legendTitle);
    
    sf::Text legend1("Green=Building  Red=Exit  Red Line=Route", font, 10);
    legend1.setPosition(100, 610);
    legend1.setFillColor(sf::Color::Black);
    window.draw(legend1);
}
