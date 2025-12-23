# 🎨 GUI Frontends - Quick Start

## Three Ways to Use Your Project

### ✨ EASIEST: Web GUI (Recommended!)

**Simply open `index.html` in your browser!**

```powershell
cd "c:\Users\sarth\OneDrive\Documents\pranav\SmartCampusNavigation"
start index.html
```

**What you'll see:**
- Beautiful interactive campus map
- Easy selection of buildings
- Real-time route visualization
- Emergency evacuation planning
- Statistics dashboard

**Try this:**
1. Select "Library" as start
2. Select "Cafeteria" as destination  
3. Click "Find Route"
4. See the path on the map!

---

### 🖥️ Professional: C++ GUI (With SFML)

**For advanced graphics and performance:**

```powershell
# Install SFML first (one-time setup)
vcpkg install sfml:x64-windows

# Build
cd build
cmake .. -DBUILD_GUI=ON
cmake --build . --config Release

# Run
./Release/SmartCampusNavGUI.exe
```

**Features:**
- Smooth 60 FPS graphics
- Interactive click controls
- Real-time path visualization
- Professional appearance

---

### 📝 Original: Console Version

**Still available and fully functional:**

```powershell
./SmartCampusNav.exe
```

---

## 📊 Which Should I Use?

| Goal | Use |
|------|-----|
| **Quick Demo** | Web GUI |
| **Show to Friends** | Web GUI |
| **Professional Presentation** | Web GUI or C++ GUI |
| **Testing Features** | Console |
| **Full Development** | Console |
| **Publication** | Any (all are production-ready) |

---

## 🎯 Features in Each Frontend

All three versions include:

✅ Campus map with 8 buildings
✅ 10 pathways/connections  
✅ 2 emergency exits
✅ Shortest path finding
✅ Alternative routes
✅ Evacuation planning
✅ Real-time visualization
✅ Building directory

---

## 💻 Files to Know

**Web Frontend:**
- `index.html` - Open in browser!

**C++ GUI:**
- `include/GUI.h` - UI components
- `include/GUIManager.h` - Manager
- `src/main_gui.cpp` - Entry point
- `src/GUIManager.cpp` - Implementation

**Console:**
- `src/main.cpp` - Entry point
- `src/CampusNavigator.cpp` - Logic

**Setup:**
- `GUI_SETUP.md` - Detailed guide
- `CMakeLists.txt` - Build config

---

## 🚀 START HERE

### Step 1: Open Web GUI (Instant!)
```powershell
start index.html
```

### Step 2: Try It Out
- Select start location
- Select end location
- Click "Find Route"
- Watch path appear!

### Step 3: Explore
- Try "Evacuate" button
- Click on map buildings
- Check the statistics
- Reset and try different routes

---

**Everything is production-ready!** 🎉

Choose your favorite frontend and start using it!
