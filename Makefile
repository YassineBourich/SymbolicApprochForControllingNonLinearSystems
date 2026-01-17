CXX = g++

CXXFLAGS = -std=c++20 -O3 -march=native -Wall -fopenmp
LDFLAGS  = -fopenmp


# output directory
OUT = out

# sources
SRC = \
	Utilities/Math/VectorMath/VectorMath.cpp \
	Utilities/Math/MatrixMath/Matrix.cpp \
	Utilities/VectorCounter/VectorCounter.cpp \
	Utilities/Regions/Regions.cpp \
	Utilities/BitMap/BitMap.cpp \
	Utilities/BitMap/SingleStageBitMap/SingleStageBitMap.cpp \
	ContinuousSystem/ContinuousSystem.cpp \
	ContinuousSystem/Model_3D.cpp \
	ContinuousSystem/Model_2D.cpp \
	Discretization/DiscretSpace.cpp \
	Discretization/KSI.cpp \
	Discretization/SIGMA.cpp \
	Discretization/ProductSpace.cpp \
	ReachabilityAnalysis/Reachability.cpp \
	SpecificationAutomata/SpecificationAutomaton.cpp \
	SpecificationAutomata/2D_SpecificationAutomata/ExampleSpecification_2D_0.cpp \
	SpecificationAutomata/2D_SpecificationAutomata/ExampleSpecification_2D_1.cpp \
	SpecificationAutomata/3D_SpecificationAutomata/ExampleSpecification_3D_0.cpp \
	SpecificationAutomata/3D_SpecificationAutomata/ExampleSpecification_3D_1.cpp \
	SymbolicModel/SymbolicModel.cpp \
	SymbolicModel/RegularSymbolicModel.cpp \
	SymbolicModel/ProductSymbolicModel.cpp \
	SymbolicController/SymbolicController.cpp \
	SymbolicController/SafetyController.cpp \
	SymbolicController/ReachabilityController.cpp \
	SymbolicController/AutomatonBasedController.cpp \
	Concretization/ConcreteModel.cpp \
	Visualization/ploting.cpp \
	main.cpp


# object files live in OUT/
OBJ = $(SRC:%.cpp=$(OUT)/%.o)

ifeq ($(OS),Windows_NT)
    EXE = .exe
else
    EXE =
endif

TARGET = $(OUT)/main$(EXE)

# default rule
all: $(OUT) $(TARGET)

# create output directory (including subdirs)
$(OUT):
	mkdir -p $(OUT)/Concretization
	mkdir -p $(OUT)/ContinuousSystem
	mkdir -p $(OUT)/Discretization
	mkdir -p $(OUT)/ReachabilityAnalysis
	mkdir -p $(OUT)/SpecificationAutomata
	mkdir -p $(OUT)/SpecificationAutomata/3D_SpecificationAutomata
	mkdir -p $(OUT)/SpecificationAutomata/2D_SpecificationAutomata
	mkdir -p $(OUT)/SymbolicController
	mkdir -p $(OUT)/SymbolicModel
	mkdir -p $(OUT)/Utilities
	mkdir -p $(OUT)/Utilities/BitMap
	mkdir -p $(OUT)/Utilities/BitMap/SingleStageBitMap
	mkdir -p $(OUT)/Utilities/Math
	mkdir -p $(OUT)/Utilities/Math/MatrixMath
	mkdir -p $(OUT)/Utilities/Math/VectorMath
	mkdir -p $(OUT)/Utilities/VectorCounter
	mkdir -p $(OUT)/Utilities/Regions
	mkdir -p $(OUT)/Visualization

# link step
$(TARGET): $(OBJ)
	$(CXX) -o $(TARGET) $(OBJ) $(LDFLAGS)

# compile each .cpp into out/… .o
$(OUT)/%.o: %.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

# run target
run: $(TARGET)
	$(TARGET)

clean:
	rm -rf $(OUT)