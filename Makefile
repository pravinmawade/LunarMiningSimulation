# Compiler and flags
CXX = g++
CXXFLAGS = -Wall -Wextra -std=c++17 -MMD -MP
INCLUDES = -IINC

# Sources and objects
SRCS = main.cpp MetricsMgr.cpp MiningManager.cpp MiningSimulator.cpp MiningSite.cpp MiningTruck.cpp \
			SiteManager.cpp StationManager.cpp TruckFleet.cpp UnloadStation.cpp

SRC_DIR = SRC
INC_DIR = INC
BUILD_DIR = build

SRCS = $(wildcard $(SRC_DIR)/*.cpp)
OBJS = $(patsubst $(SRC_DIR)/%.cpp,$(BUILD_DIR)/%.o,$(SRCS))
DEPS = $(OBJS:.o=.d)

# Output binary
TARGET = MineSimulator

# Default rule
all: $(TARGET)

# Link
$(TARGET): $(OBJS)
	$(CXX) $(CXXFLAGS) -o $@ $(OBJS)

# Compile 
$(BUILD_DIR)/%.o: $(SRC_DIR)/%.cpp | $(BUILD_DIR)
	$(CXX) $(CXXFLAGS) $(INCLUDES) -c $< -o $@

$(BUILD_DIR):
	mkdir -p $(BUILD_DIR)

# Clean build artifacts
clean:
	rm -rf $(BUILD_DIR) $(TARGET)

# Include dependency files if they exist
-include $(DEPS)
