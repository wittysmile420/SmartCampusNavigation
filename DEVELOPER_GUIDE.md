# Smart Campus Navigation - Developer Documentation

## Quick Start

### Compilation
```powershell
cd c:\Users\sarth\OneDrive\Documents\pranav\SmartCampusNavigation
g++ -std=c++17 -Wall -Wextra -I include src/main.cpp src/CampusNavigator.cpp -o SmartCampusNav.exe
```

### Execution
```powershell
./SmartCampusNav.exe
```

## Data Structure Details

### 1. Stack (Path Backtracking)
```cpp
// Example usage in navigation
Stack<string> pathBacktrack;
pathBacktrack.push("Library");
pathBacktrack.push("StudentCenter");
pathBacktrack.push("ScienceBuilding");

// Backtrack when path is blocked
string lastLocation = pathBacktrack.pop(); // ScienceBuilding
```

**Real-world application**: When a user encounters a blocked pathway, the stack allows them to reverse their steps and try an alternative route.

---

### 2. Queue (Evacuation Management)
```cpp
// Example evacuation scenario
Queue<User> evacuationQueue;
evacuationQueue.enqueue(User{"U001", "Library", "ExitA"});
evacuationQueue.enqueue(User{"U002", "DormitoryA", "ExitB"});
evacuationQueue.enqueue(User{"U003", "Cafeteria", "ExitA"});

// Process evacuations FIFO order
while (!evacuationQueue.isEmpty()) {
    User evacuee = evacuationQueue.dequeue();
    // Handle evacuation
}
```

**Real-world application**: During emergencies, the queue ensures orderly evacuation with fair processing of all users.

---

### 3. Linked List (Dynamic Path Updates)
```cpp
// Example of dynamic path management
LinkedList<PathUpdate> pathUpdates;
pathUpdates.append(PathUpdate{"Library-StudentCenter", true, "Construction"});
pathUpdates.append(PathUpdate{"DormitoryB-Cafeteria", true, "Hazard"});

// Later, unblock a path
pathUpdates.append(PathUpdate{"Library-StudentCenter", false, "Cleared"});

// Display all updates
for (int i = 0; i < pathUpdates.getSize(); i++) {
    PathUpdate update = pathUpdates.get(i);
    cout << "Path: " << update.pathName << " | Status: " 
         << (update.isBlocked ? "BLOCKED" : "CLEAR") << endl;
}
```

**Real-world application**: The linked list allows efficient insertion and removal of path updates without array resizing.

---

### 4. Tree (Building Hierarchy)
```cpp
// Example building categorization
Tree<string> buildingTree("Campus");
buildingTree.addChild("Campus", "library");
buildingTree.addChild("Campus", "classroom");
buildingTree.addChild("Campus", "dormitory");
buildingTree.addChild("Campus", "facility");

// Add specific buildings
buildingTree.addChild("library", "Central Library");
buildingTree.addChild("dormitory", "Dormitory A");
buildingTree.addChild("dormitory", "Dormitory B");

// Search for specific categories
TreeNode<string>* dormitoryNode = buildingTree.findNode("dormitory");
```

**Real-world application**: Trees enable hierarchical organization of campus buildings by category for efficient searching and navigation.

---

### 5. Graph (Campus Navigation Network)
```cpp
// Example campus graph construction
Graph campusMap;

// Add vertices (buildings)
campusMap.addVertex("Library", 10, 20);
campusMap.addVertex("ScienceBuilding", 30, 40);
campusMap.addVertex("Cafeteria", 55, 50);

// Add edges (pathways with distances)
campusMap.addEdge("Library", "ScienceBuilding", 280);
campusMap.addEdge("ScienceBuilding", "Cafeteria", 300);

// Find shortest path using Dijkstra's algorithm
vector<string> route = campusMap.dijkstra("Library", "Cafeteria");
// Output: Library -> ScienceBuilding -> Cafeteria
```

**Real-world application**: Graphs represent the campus layout and enable efficient pathfinding algorithms.

---

### 6. Hash Table (Fast Building Lookup)
```cpp
// Example building directory
HashTable<string, Building> buildingDirectory;

// Add buildings
Building lib{"LIB001", "Central Library", "library"};
buildingDirectory.insert("LIB001", lib);

// O(1) average lookup
Building found = buildingDirectory.get("LIB001");
cout << "Found: " << found.name << endl;

// Check existence
if (buildingDirectory.contains("SCI001")) {
    // Building exists
}
```

**Real-world application**: Hash tables provide constant-time access to building information for quick searches.

---

### 7. Priority Queue (Route Optimization)
```cpp
// Used internally in Dijkstra's algorithm
priority_queue<pair<double, string>,
               vector<pair<double, string>>,
               greater<pair<double, string>>> pq;

// Dijkstra's algorithm maintains distances efficiently
pq.push({0, "Library"});
// Processes vertices by shortest distance first
while (!pq.empty()) {
    auto [distance, vertex] = pq.top();
    pq.pop();
    // Process vertex
}
```

**Real-world application**: Priority queues ensure we always process the shortest known path next, enabling efficient route planning.

---

## Campus Map Structure

```
                    ExitA (5,5)
                      |  \
                      |   \
              Library (10,20) -- StudentCenter (35,25)
                        |            |       \
                        |            |        \
                        |      ScienceBuilding (30,40)
                        |            |         /
                        |            |        /
                        |       DormitoryB (60,30)
                        |            |      /
                        |            |     /
                 DormitoryA (50,10)  |    /
                        |            |   /
                        \_________Cafeteria (55,50)
                                    |
                              ExitB (65,65)
```

### Vertices (Buildings/Exits):
- Library (10, 20)
- Science Building (30, 40)
- Dormitory A (50, 10)
- Dormitory B (60, 30)
- Student Center (35, 25)
- Cafeteria (55, 50)
- Exit A (5, 5)
- Exit B (65, 65)

### Edges (Pathways):
All pathways are bidirectional with distances in meters.

---

## Algorithm Complexity Analysis

### Dijkstra's Algorithm
- **Time Complexity**: O((V + E) log V) with binary heap
- **Space Complexity**: O(V)
- **Where**: V = vertices, E = edges

### Hash Table Operations
- **Insert**: O(1) average, O(n) worst case
- **Search**: O(1) average, O(n) worst case
- **Delete**: O(1) average, O(n) worst case

### Linked List Operations
- **Insert**: O(n)
- **Delete**: O(n)
- **Search**: O(n)

### Tree Operations
- **Search**: O(n)
- **Insert**: O(1) at known position
- **Display**: O(n)

---

## Feature Examples

### Finding a Route
```
Menu Selection: 2 (Find Route Between Locations)
Start Location: Library
End Location: Cafeteria

Output:
=== Optimal Route ===
Library -> StudentCenter -> ScienceBuilding -> DormitoryB -> Cafeteria
```

### Emergency Evacuation
```
Menu Selection: 6 (Initiate Evacuation)
User Location: Library
User ID: User001

Menu Selection: 8 (Process Evacuation Queue)

Output:
Processing evacuation for user: User001 from Library
Evacuation Routes from Library:
Route to Exit A: Library -> ExitA
Route to Exit B: Library -> StudentCenter -> ScienceBuilding -> DormitoryB -> Cafeteria -> ExitB
```

### Path Management
```
Menu Selection: 4 (Block/Unblock Path)
Choose: 1 (Block Path)
From Location: Library
To Location: StudentCenter
Reason: Construction in progress

Status: Path Library -> StudentCenter blocked: Construction in progress
```

---

## Class Relationships

```
CampusNavigator
├── Graph (campusMap)
│   └── Dijkstra's algorithm
├── HashTable (buildingDirectory)
│   └── Fast lookups
├── LinkedList (pathUpdates)
│   └── Dynamic updates
├── Stack (pathBacktrack)
│   └── Path reversal
├── Queue (evacuationQueue)
│   └── FIFO processing
└── Tree (buildingCategoryTree)
    └── Hierarchical organization
```

---

## Error Handling

The system includes comprehensive error handling:

```cpp
try {
    Building building = buildingDirectory.get("INVALID");
} catch (const std::exception& e) {
    std::cout << "Building not found: " << e.what() << std::endl;
}

if (stack.isEmpty()) {
    std::cout << "Cannot pop from empty stack" << std::endl;
}

if (queue.isEmpty()) {
    std::cout << "No users in evacuation queue" << std::endl;
}
```

---

## Future Enhancement Ideas

1. **A* Algorithm** - Heuristic-based pathfinding with coordinates
2. **Multi-floor Support** - 3D graph for vertical navigation
3. **Real-time Crowding** - Dynamic edge weights based on congestion
4. **Accessibility Routes** - Paths for disabled users (elevators, ramps)
5. **Weather Integration** - Indoor routing during bad weather
6. **Database Backend** - Persistent storage of campus data
7. **Mobile App** - Cross-platform mobile application
8. **AR Navigation** - Augmented reality turn-by-turn directions
9. **Traffic Simulation** - Simulate user flow and evacuation times
10. **Analytics** - Track navigation patterns and congestion hotspots

---

## Testing Checklist

- [x] Stack push/pop operations
- [x] Queue enqueue/dequeue operations
- [x] Linked list insert/remove/get
- [x] Tree node creation and traversal
- [x] Graph vertex/edge addition
- [x] Dijkstra's shortest path
- [x] Hash table insert/get/remove
- [x] Route finding between locations
- [x] Path blocking and unblocking
- [x] Evacuation queue processing
- [x] Building lookup
- [x] Demo of all features

---

## File Locations

```
SmartCampusNavigation/
├── include/
│   ├── Stack.h              (95 lines)
│   ├── Queue.h              (65 lines)
│   ├── LinkedList.h         (95 lines)
│   ├── Tree.h               (75 lines)
│   ├── Graph.h              (135 lines)
│   ├── HashTable.h          (90 lines)
│   └── CampusNavigator.h    (45 lines)
├── src/
│   ├── CampusNavigator.cpp  (220 lines)
│   └── main.cpp             (240 lines)
├── CMakeLists.txt           (25 lines)
├── Makefile                 (35 lines)
└── README.md                (Comprehensive documentation)
```

---

## Performance Metrics

| Operation | Time Complexity | Space Complexity | Use Case |
|-----------|-----------------|------------------|----------|
| Find Route | O((V+E) log V) | O(V) | Navigation |
| Find Building | O(1) avg | O(n) | Directory lookup |
| Block Path | O(1) | O(1) | Path management |
| Evacuate User | O(1) | O(n) | Queue handling |
| Update Display | O(V+E) | O(1) | Visualization |

---

## Code Statistics

- **Total Lines of Code**: ~1000
- **Data Structures**: 7 types
- **Algorithms**: 3 major algorithms
- **Classes**: 9 templates/classes
- **Functions**: 50+ public methods

---

## License & Attribution

Educational project for demonstrating practical use of data structures. Free for educational and learning purposes.

Created: November 28, 2025
Version: 1.0
Language: C++17

---

## Conclusion

This project successfully demonstrates how fundamental data structures solve real-world problems in a campus navigation system. Each structure plays a critical role in creating an efficient, safe, and user-friendly application for navigation and emergency management.
