# Makefile for Smart Campus Navigation Project

CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -Wpedantic -O2
INCLUDES = -Iinclude
SRCDIR = src
OBJDIR = build/obj
BINDIR = build/bin

SOURCES = $(SRCDIR)/main.cpp $(SRCDIR)/CampusNavigator.cpp
OBJECTS = $(OBJDIR)/main.o $(OBJDIR)/CampusNavigator.o
TARGET = $(BINDIR)/SmartCampusNav

# Default target
all: $(TARGET)

# Create directories if they don't exist
$(OBJDIR):
	@mkdir -p $(OBJDIR)

$(BINDIR):
	@mkdir -p $(BINDIR)

# Build executable
$(TARGET): $(OBJDIR) $(BINDIR) $(OBJECTS)
	$(CXX) $(CXXFLAGS) $(INCLUDES) $(OBJECTS) -o $(TARGET)
	@echo "Build successful! Executable: $(TARGET)"

# Compile source files
$(OBJDIR)/%.o: $(SRCDIR)/%.cpp
	$(CXX) $(CXXFLAGS) $(INCLUDES) -c $< -o $@

# Clean build artifacts
clean:
	@rm -rf build
	@echo "Cleaned build directory"

# Run the application
run: $(TARGET)
	@$(TARGET)

# Rebuild
rebuild: clean all

# Help
help:
	@echo "Available targets:"
	@echo "  all     - Build the project (default)"
	@echo "  run     - Build and run the application"
	@echo "  clean   - Remove build artifacts"
	@echo "  rebuild - Clean and build"
	@echo "  help    - Show this help message"

.PHONY: all clean run rebuild help
