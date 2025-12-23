cmake_minimum_required(VERSION 3.10)
project(SmartCampusNavigation)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Include directories
include_directories(${PROJECT_SOURCE_DIR}/include)

# Console version source files
set(SOURCES_CONSOLE
    src/main.cpp
    src/CampusNavigator.cpp
)

# Create console executable
add_executable(SmartCampusNav ${SOURCES_CONSOLE})

# Compiler flags for better error detection
if(MSVC)
    target_compile_options(SmartCampusNav PRIVATE /W4)
else()
    target_compile_options(SmartCampusNav PRIVATE -Wall -Wextra -Wpedantic)
endif()

# GUI version (optional - requires SFML)
option(BUILD_GUI "Build GUI version with SFML" OFF)

if(BUILD_GUI)
    find_package(SFML 2.5 COMPONENTS graphics window system)
    
    if(SFML_FOUND)
        set(SOURCES_GUI
            src/main_gui.cpp
            src/CampusNavigator.cpp
            src/GUIManager.cpp
        )
        
        add_executable(SmartCampusNavGUI ${SOURCES_GUI})
        
        target_link_libraries(SmartCampusNavGUI sfml-graphics sfml-window sfml-system)
        
        if(MSVC)
            target_compile_options(SmartCampusNavGUI PRIVATE /W4)
        else()
            target_compile_options(SmartCampusNavGUI PRIVATE -Wall -Wextra -Wpedantic)
        endif()
        
        message(STATUS "GUI version will be built as SmartCampusNavGUI")
    else()
        message(WARNING "SFML not found. GUI version will not be built. Install SFML to enable GUI.")
    endif()
endif()
