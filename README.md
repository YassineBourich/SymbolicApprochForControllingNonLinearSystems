# Symbolic Control System Implementation

A C++ implementation of symbolic control synthesis for continuous dynamical systems with reachability analysis and specifications.

## Overview

This project implements symbolic control techniques for synthesizing controllers that satisfy safety, reachability, and complex specifications. The system works by:

1. **Discretizing** the continuous state and input spaces into finite partitions
2. **Constructing a symbolic abstraction** (finite-state automaton) that over-approximates the continuous dynamics
3. **Synthesizing controllers** using fixed-point algorithms on the symbolic model
4. **Simulating** closed-loop trajectories to verify controller performance

## Project Structure

```
Implementation_CPP/
├── ContinuousSystem/          # Continuous-time dynamical system models
│   ├── ContinuousSystem.hpp   # Base class for continuous systems
│   ├── Model_2D.cpp/hpp        # 2D double integrator model
│   └── Model_3D.cpp/hpp       # 3D unicycle model (mobile robot)
│
├── Discretization/            # State and input space discretization
│   ├── DiscretSpace.cpp/hpp   # Base discretization class
│   ├── KSI.cpp/hpp            # State space discretization
│   ├── SIGMA.cpp/hpp          # Input space discretization
│   └── ProductSpace.cpp/hpp   # Product space for automaton composition
│
├── ReachabilityAnalysis/      # Reachability computation methods
│   └── Reachability.cpp/hpp   # Over-approximation of reachable sets
│
├── SymbolicModel/             # Symbolic abstraction construction
│   ├── SymbolicModel.hpp      # Base symbolic model interface
│   ├── RegularSymbolicModel.cpp/hpp  # Regular grid-based abstraction
│   └── ProductSymbolicModel.cpp/hpp  # Product with automaton
│
├── SymbolicController/        # Controller synthesis algorithms
│   ├── SymbolicController.hpp # Base controller interface
│   ├── SafetyController.cpp/hpp      # Safety (invariance) controller
│   ├── ReachabilityController.cpp/hpp # Reachability controller
│   └── AutomatonBasedController.cpp/hpp # Temporal logic controller
│
├── SpecificationAutomata/     # Temporal logic specifications
│   ├── SpecificationAutomaton.hpp    # Base automaton class
│   ├── 2D_SpecificationAutomata/     # 2D example specifications
│   └── 3D_SpecificationAutomata/     # 3D example specifications
│
├── Concretization/            # Closed-loop simulation
│   └── ConcreteModel.cpp/hpp  # Trajectory simulation
│
├── Utilities/                 # Supporting utilities
│   ├── BitMap/                # Bitmap data structures for fast set operations
│   ├── Math/                  # Matrix and vector math
│   ├── Regions/               # Region definitions for visualization
│   └── VectorCounter/         # Vector indexing utilities
│
├── Visualization/             # Plotting and visualization
│   └── ploting.cpp/hpp       # Trajectory plotting
│
├── main.cpp                   # Main entry point and example usage
└── Makefile                   # Build configuration
```

## Building the Project

### Prerequisites

- C++ compiler with C++20 support (e.g., GCC 10+, Clang 12+)
- OpenMP support (for parallel computation)
- Make
- GNUPlot for ploting trajectory

### Compilation

```bash
make
```

This will compile all source files and create the executable at `out/main.exe` (Windows) or `out/main` (Linux/Mac).

### Running

```bash
make run
```

## Usage

### Basic Workflow

The main workflow in `main.cpp` demonstrates the following steps:

1. **Define System Parameters**
   - Time step `tau`
   - State space bounds `[x_min, x_max]`
   - Input bounds `[u_min, u_max]`
   - Disturbance bounds `[w_min, w_max]`
   - Discretization granularity `Nx`, `Nu`

2. **Create Continuous Model**
   ```cpp
   ContinuousModel3D cont_model(tau, angles_idx);
   ```

3. **Set Up Reachability Analysis**
   ```cpp
   Reachability reachability(cont_model, Dx, Dw);
   REACHABILITY_METHOD rm = BOUNDED_JACOBIAN_REACHABILITY;
   ```

4. **Construct Symbolic Model**
   ```cpp
   RegularSymbolicModel symb_model(cont_model, reachability, rm, 
                                   Nx, Nu, x_min, x_max, 
                                   u_min, u_max, w_min, w_max);
   ```

5. **Synthesize Controller**
   - **Safety Controller**: Keeps system within safe region
     ```cpp
     SafetyController controller(symb_model, SingleStageBitMap(Nx, Qs_list));
     ```
   
   - **Reachability Controller**: Drives system to target region
     ```cpp
     ReachabilityController controller(symb_model, SingleStageBitMap(Nx, Qa_list));
     ```
   
   - **Automaton-Based Controller**: Enforces more complex specifications
     ```cpp
     ExampleSpecification3D_0 automaton(symb_model);
     AutomationBasedController controller(symb_model, automaton);
     ```

6. **Simulate Trajectories**
   ```cpp
   ConcreteModel concrete_model(cont_model, controller);
   std::vector<std::vector<float>> trajectory = 
       concrete_model.contruct_trajectory(w, x0);
   ```

7. **Visualize Results**
   ```cpp
   plot_trajectory(trajectory, reg);
   ```

### Example: 3D Mobile Robot

The default configuration in `main.cpp` uses a 3D unicycle model:

- **State**: `[x, y, theta]` (position and orientation)
- **Control**: `[v, omega]` (linear and angular velocity)
- **Dynamics**: 
  - `x_{k+1} = x_k + tau * (cos(theta_k) * v_k + w_x)`
  - `y_{k+1} = y_k + tau * (sin(theta_k) * v_k + w_y)`
  - `theta_{k+1} = theta_k + tau * (omega_k + w_theta)`

### Switching to 2D Model

To use the simpler 2D model, uncomment the 2D configuration block in `main.cpp` and comment out the 3D configuration.

## Controller Types

### 1. Safety Controller

Maintains the system within a safe region `Qs`. Computes the maximal controlled invariant set `R* ⊆ Qs` using fixed-point iteration:

```
R_0 = Qs
R_{k+1} = Qs ∩ Pre(R_k)
```

Iterates until `R_{k+1} = R_k` (fixed point).

### 2. Reachability Controller

Drives the system to a target region `Qa`. Computes backward reachable sets:

```
R_0 = Qa
R_{k+1} = Qa ∪ Pre(R_k)
```

Synthesizes a controller that steers states from `R*` to `Qa`.

### 3. Automaton-Based Controller

Enforces complex temporal logic specifications (e.g., "reach region A while avoiding region B, then reach region C"). Uses product construction between the symbolic model and a specification automaton along with the reachability controller.

## Reachability Methods

### Monotony-Based Reachability

Simple method that evaluates the system at corners of the input hyperrectangle. Assumes monotonicity for over-approximation.

### Bounded Jacobian Reachability

Uses first-order Taylor expansion with Jacobian bounds for tighter over-approximations:

```
f(x,w) ≈ f(x*,w*) + Dx*(x-x*) + Dw*(w-w*)
```

Requires providing Jacobian matrices `Dx = df/dx` and `Dw = df/dw`.

## Key Parameters

### Discretization Granularity

- `Nx`: Number of partitions per state dimension (e.g., `[100, 100, 30]` for 3D)
- `Nu`: Number of partitions per input dimension (e.g., `[3, 5]`)

**Trade-off**: Finer discretization → more accurate but slower computation.

### State Space Bounds

- `x_min`, `x_max`: Define the region of interest for analysis
- Must be chosen to contain all relevant states

### Disturbance Bounds

- `w_min`, `w_max`: Uncertainty set for robust control
- Larger bounds → more conservative (but more robust) controller

## Customization

### Adding New System Models

1. Inherit from `ContinuousSystem`
2. Implement the `f(x, u, w)` dynamics function
3. Update `main.cpp` to use your model

### Creating Custom Specifications

1. Inherit from `SpecificationAutomaton`
2. Define automaton states and transitions
3. Implement region labeling functions
4. Use with `AutomationBasedController`

### Modifying Reachability Methods

Extend `Reachability` class and add new methods to `REACHABILITY_METHOD` enum.

## Performance Considerations

- **Symbolic model construction** is the most computationally expensive step
- Computation time scales with `∏Nx * ∏Nu` (product of discretization granularities)
- OpenMP parallelization is used where applicable
- Consider using coarser discretization for initial testing

## Troubleshooting

### "Symbolic construction" takes too long
- Reduce discretization granularity (`Nx`, `Nu`)
- Use monotony-based reachability instead of bounded Jacobian

### Controller synthesis fails (empty domain)
- Check that target/safe regions are reachable
- Verify state space bounds contain the regions
- Try larger disturbance bounds (more conservative)

### Trajectories go outside expected regions
- Verify discretization is fine enough
- Check reachability method accuracy
- Ensure disturbance bounds are correct

## References

This implementation is based on symbolic control theory for continuous systems:

- **Symbolic Abstractions**: Finite-state approximations of continuous systems
- **Controlled Invariance**: Maximal safe sets for safety specifications
- **Backward Reachability**: Computing reachable sets for reachability specifications
- **Product Construction**: Combining system model with specification automata

## Supervisors

Pr. Adnane SAOUD

## Authors

Yassine BOURICH
