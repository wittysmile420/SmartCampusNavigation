# Smart Campus Navigation and Evacuation Planner

## Project Overview

The Smart Campus Navigation and Evacuation Planner is a comprehensive C++ application designed to assist students, staff, and visitors in navigating a campus efficiently and safely. It provides real-time guidance, optimal route planning, and emergency evacuation route planning using advanced data structures and algorithms.

## Data Structures Implementation

### 1. **Stack** (`include/Stack.h`)
   - **Purpose**: Path backtracking when routes are blocked
   - **Implementation**: Linked list-based stack with generic templates
   - **Operations**: push(), pop(), peek(), isEmpty(), getSize()
   - **Use Case**: Stores navigation history to allow reversing steps

### 2. **Queue** (`include/Queue.h`)
   - **Purpose**: Managing users during evacuation
   - **Implementation**: FIFO (First-In-First-Out) with linked list nodes
   - **Operations**: enqueue(), dequeue(), peek(), isEmpty(), getSize()
   - **Use Case**: Processes multiple users in order during emergency evacuation

### 3. **Linked List** (`include/LinkedList.h`)
   - **Purpose**: Dynamic updates of paths and obstacles
   - **Implementation**: Doubly-linked nodes with dynamic memory
   - **Operations**: insert(), remove(), get(), append(), getSize()
   - **Use Case**: Maintains list of path updates and blockages

### 4. **Tree** (`include/Tree.h`)
   - **Purpose**: Fast searching of buildings and exits
   - **Implementation**: N-ary tree with hierarchical structure
   - **Operations**: addChild(), findNode(), getRoot(), printTree()
   - **Use Case**: Organizes buildings by category (library, dorm, classroom)

### 5. **Graph** (`include/Graph.h`)
   - **Purpose**: Representation of campus map and pathways
   - **Implementation**: Adjacency list with weighted edges
   - **Algorithms**: Dijkstra's shortest path, heuristic distance calculation
   - **Operations**: addVertex(), addEdge(), dijkstra(), getAdjacent()
   - **Use Case**: Core navigation infrastructure

### 6. **Hash Table** (`include/HashTable.h`)
   - **Purpose**: Quick lookup of building locations
   - **Implementation**: Open addressing with linear probing
   - **Operations**: insert(), get(), contains(), remove()
   - **Use Case**: Fast O(1) average access to building information

### 7. **Priority Queue** (in Graph.h)
   - **Purpose**: Selecting optimal routes efficiently
   - **Implementation**: STL priority_queue in Dijkstra's algorithm
   - **Use Case**: Efficiently processes vertices by distance in pathfinding

## Project Structure

```
SmartCampusNavigation/
├── include/
│   ├── Stack.h              # Stack data structure
│   ├── Queue.h              # Queue data structure
│   ├── LinkedList.h         # Linked list data structure
│   ├── Tree.h               # Tree data structure
│   ├── Graph.h              # Graph data structure with Dijkstra
│   ├── HashTable.h          # Hash table for quick lookups
│   └── CampusNavigator.h    # Main navigation system
├── src/
│   ├── CampusNavigator.cpp  # Implementation of campus navigator
│   └── main.cpp             # User interface and main program
├── CMakeLists.txt           # Build configuration
└── README.md                # This file
```

## Campus Map

Default campus includes:
- **Buildings**: Library, Science Building, Dormitory A & B, Student Center, Cafeteria
- **Emergency Exits**: Exit A, Exit B
- **Pathways**: Connected with realistic distances in meters

## Features

### 1. **Interactive Campus Map Display**
   - Shows all buildings and their connections
   - Displays pathway distances
   - Visualizes network topology

### 2. **Route Planning**
   - Uses Dijkstra's algorithm for shortest path
   - Calculates optimal routes between any two locations
   - Returns complete path as sequence of waypoints

### 3. **Alternative Routes**
   - Suggests multiple path options
   - Useful for avoiding congestion
   - Prevents bottlenecks in evacuation

### 4. **Path Management**
   - Block paths with reasons (construction, hazard, etc.)
   - Unblock paths when clear
   - Maintains dynamic path status updates

### 5. **Emergency Evacuation**
   - Initiates evacuation mode for multiple users
   - Queues users for orderly processing
   - Calculates fastest evacuation routes to exits
   - Provides alternative escape routes

### 6. **Building Directory**
   - Fast lookup of buildings by ID
   - Search buildings by type/category
   - Hierarchical organization via tree structure

## Compilation and Execution

### Prerequisites
- C++17 or later compiler
- CMake 3.10+
- Git (optional)

### Build Instructions

#### Using CMake (Recommended):
```powershell
cd c:\Users\sarth\OneDrive\Documents\pranav\SmartCampusNavigation
mkdir build
cd build
cmake ..
cmake --build . --config Release
```

#### Direct Compilation (Windows):
```powershell
cd c:\Users\sarth\OneDrive\Documents\pranav\SmartCampusNavigation
g++ -std=c++17 -I include src/main.cpp src/CampusNavigator.cpp -o SmartCampusNav.exe
```

### Running the Application
```powershell
cd build
./Release/SmartCampusNav.exe   # After CMake build

# OR (if using direct compilation)
./SmartCampusNav.exe
```

## Usage Guide

### Menu Options

1. **Display Campus Map** - View all buildings and connections
2. **Find Route** - Get shortest path between two locations
3. **Find Alternative Routes** - Get multiple routing options
4. **Block/Unblock Path** - Manage path availability
5. **View Path Updates** - See all path status changes
6. **Initiate Evacuation** - Add user to evacuation queue
7. **Get Evacuation Route** - Calculate escape routes
8. **Process Evacuation Queue** - Handle all queued evacuations
9. **Find Building** - Look up building information
10. **Display Evacuation Status** - View evacuation system status
11. **Demo All Features** - Run comprehensive demonstration
12. **Exit** - Close application

### Example Usage

```
Available locations: Library, ScienceBuilding, DormitoryA, DormitoryB, 
                    StudentCenter, Cafeteria, ExitA, ExitB

1. Find Route from Library to Cafeteria
   → Displays: Library -> StudentCenter -> ScienceBuilding -> DormitoryB -> Cafeteria

2. Block a path during construction
   → Status: Path Library -> StudentCenter blocked: Construction in progress

3. Initiate evacuation from multiple locations
   → Queue users, process in order, provide evacuation routes
```

## Key Algorithms

### Dijkstra's Shortest Path
- **Time Complexity**: O((V + E) log V) with priority queue
- **Space Complexity**: O(V)
- **Usage**: Finding optimal routes on campus

### Hash Table Lookup
- **Average Time**: O(1)
- **Worst Case**: O(n)
- **Usage**: Building directory searches

### Tree Traversal
- **Time Complexity**: O(n)
- **Usage**: Category-based building searches

## Data Structure Mappings

| Data Structure | Use Case | Real-World Application |
|---|---|---|
| Stack | Path backtracking | Undo navigation history |
| Queue | User evacuation | FIFO processing during emergency |
| Linked List | Dynamic updates | Real-time path modifications |
| Tree | Building hierarchy | Category-based searches |
| Graph | Campus layout | Navigation network |
| Priority Queue | Route optimization | Efficient pathfinding |
| Hash Table | Building lookup | O(1) access to building info |

## Future Enhancements

1. **SFML Graphical Interface** - Visual campus map display
2. **A* Algorithm** - Heuristic-based pathfinding
3. **Multi-floor Support** - Vertical navigation
4. **Real-time User Tracking** - Live location updates
5. **Congestion Avoidance** - Dynamic rerouting based on traffic
6. **Accessibility Options** - Routes for disabled users
7. **Weather Integration** - Indoor routing during bad weather
8. **Database Integration** - Persistent storage of campus data

## Code Quality

- **Template-based design** for generic data structures
- **Exception handling** for error cases
- **Memory management** with proper cleanup
- **Modular architecture** for maintainability
- **Comprehensive documentation** in code

## File Descriptions

| File | Purpose |
|---|---|
| `Stack.h` | Generic stack implementation |
| `Queue.h` | Generic queue implementation |
| `LinkedList.h` | Generic linked list implementation |
| `Tree.h` | N-ary tree for hierarchical data |
| `Graph.h` | Graph with Dijkstra's algorithm |
| `HashTable.h` | Hash table with linear probing |
| `CampusNavigator.h` | Main system header |
| `CampusNavigator.cpp` | System implementation |
| `main.cpp` | User interface and menu |
| `CMakeLists.txt` | Build configuration |

## Complexity Analysis

### Space Complexity
- Graph: O(V + E)
- Hash Table: O(n)
- Stack/Queue: O(n)
- Tree: O(n)
- Overall: O(V + E) dominated by graph

### Time Complexity
- Route Finding: O((V + E) log V)
- Building Lookup: O(1) average
- Path Update: O(1) amortized
- Evacuation Processing: O(n)

## Testing

To test the system:
1. Run the application and select "Demo All Features" (Option 11)
2. This will demonstrate:
   - Campus map display
   - Route finding
   - Path blocking
   - Evacuation system
   - Building lookup

## Author Notes

This project demonstrates the practical application of fundamental data structures in real-world scenarios. Each data structure serves a specific purpose:

- **Stack**: Enables easy backtracking
- **Queue**: Manages concurrent requests fairly
- **Linked List**: Provides dynamic flexibility
- **Tree**: Enables hierarchical organization
- **Graph**: Models the campus network
- **Hash Table**: Provides quick access
- **Priority Queue**: Optimizes decision making

Together, these structures create a robust campus navigation system.

## License

Educational project - Free to use and modify.

## Contact & Support

For questions or issues, please refer to the project documentation or contact the development team.

---

**Last Updated**: November 28, 2025
**Version**: 1.0
**Language**: C++17
