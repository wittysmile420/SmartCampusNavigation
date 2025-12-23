#ifndef GUI_MANAGER_H
#define GUI_MANAGER_H

#include <SFML/Graphics.hpp>
#include "CampusNavigator.h"
#include "GUI.h"
#include <vector>
#include <string>
#include <memory>

class GUIManager {
private:
    sf::RenderWindow window;
    sf::Font font;
    CampusNavigator& navigator;
    
    std::vector<std::unique_ptr<BuildingGUI>> buildings;
    std::vector<std::unique_ptr<ExitGUI>> exits;
    std::vector<std::unique_ptr<Button>> buttons;
    std::vector<sf::CircleShape> pathNodes;
    
    std::string selectedStart;
    std::string selectedEnd;
    std::vector<std::string> currentRoute;
    bool showingRoute;
    std::string statusMessage;
    
    // UI States
    int mode; // 0: Normal, 1: SelectStart, 2: SelectEnd
    
public:
    GUIManager(CampusNavigator& nav);
    ~GUIManager() = default;
    
    void initialize();
    void run();
    void handleMouseClick(sf::Vector2f mousePos);
    void handleMouseMove(sf::Vector2f mousePos);
    void drawCampusMap();
    void drawBuildings();
    void drawExits();
    void drawPathways();
    void drawButtons();
    void drawRoute();
    void drawUI();
    void processEvents();
    void update();
};

#endif
