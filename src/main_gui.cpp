#include <iostream>
#include "../include/CampusNavigator.h"
#include "../include/GUIManager.h"

int main() {
    try {
        std::cout << "Initializing Smart Campus Navigation with GUI...\n";
        
        CampusNavigator navigator;
        GUIManager gui(navigator);
        
        std::cout << "Launching GUI...\n";
        gui.run();
        
    } catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << std::endl;
        return 1;
    }
    
    return 0;
}
