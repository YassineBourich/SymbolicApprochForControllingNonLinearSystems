// Main entry point for the symbolic control system implementation
// This program demonstrates symbolic controller synthesis for reachability and safety specifications

#include "Concretization/ConcreteModel.hpp"
#include "Utilities/Math/MatrixMath/Matrix.hpp"
#include <vector>
#include "ContinuousSystem/Model_3D.hpp"
#include "ContinuousSystem/Model_2D.hpp"
#include <iostream>
#include "Visualization/ploting.hpp"
#include "Utilities/Math/Constants.hpp"
#include "SymbolicController/SafetyController.hpp"
#include "SymbolicController/ReachabilityController.hpp"
#include "SymbolicController/AutomatonBasedController.hpp"
#include "SpecificationAutomata/2D_SpecificationAutomata/ExampleSpecification_2D_0.hpp"
#include "SpecificationAutomata/2D_SpecificationAutomata/ExampleSpecification_2D_1.hpp"
#include "SpecificationAutomata/3D_SpecificationAutomata/ExampleSpecification_3D_0.hpp"
#include "SpecificationAutomata/3D_SpecificationAutomata/ExampleSpecification_3D_1.hpp"

int main() {
    std::cout << "Defining parameters" << std::endl;
    // Time step for discrete-time system evolution
    float tau = 1;
    
    // Select this for 3D symbolic model
    // Dx: Jacobian matrix with respect to state x, used for bounded Jacobian reachability analysis
    // This matrix captures how the system dynamics depend on the current state
    auto Dx = [tau](const std::vector<float>& u) {
        Matrix M(3, 3);

        M(0, 0) = 1; M(0, 1) = 0; M(0, 2) = tau * abs(u[0]);
        M(1, 0) = 0; M(1, 1) = 1; M(1, 2) = tau * abs(u[0]);
        M(2, 0) = 0; M(2, 1) = 0; M(2, 2) = 1;
        return M;
    };

    // Dw: Jacobian matrix with respect to disturbance w, used for bounded Jacobian reachability analysis
    // This matrix captures how disturbances affect the system evolution
    auto Dw = [tau](const std::vector<float>& u) {
        Matrix M(3, 3);

        M(0, 0) = tau; M(0, 1) = 0; M(0, 2) = 0;
        M(1, 0) = 0; M(1, 1) = tau; M(1, 2) = 0;
        M(2, 0) = 0; M(2, 1) = 0; M(2, 2) = tau;
        return M;
    };

    // State space bounds: [x_min, x_max] defines the region of interest for the 3D system
    // For 3D: [x, y, theta] where theta is the orientation angle
    std::vector<float> x_min{0.0f, 0.0f, -pi};
    std::vector<float> x_max{10.0f, 10.0f, pi};
    // Control input bounds: [u_min, u_max] defines admissible control values
    // For 3D: [linear velocity, angular velocity]
    std::vector<float> u_min{0.25, -1};
    std::vector<float> u_max{1, 1};
    // Disturbance bounds: [w_min, w_max] defines the uncertainty set
    std::vector<float> w_min{-0.05f, -0.05f, -0.05f};
    std::vector<float> w_max{0.05f, 0.05f, 0.05f};

    // Discretization granularity: number of partitions per dimension
    // Nx: state space discretization [x, y, theta]
    std::vector<unsigned int> Nx{100, 100, 30};
    // Nu: input space discretization [linear_vel, angular_vel]
    std::vector<unsigned int> Nu{3, 5};

    // Map of angle indices to their bounds (for handling periodic angles like orientation)
    // Key: dimension index, Value: (min_angle, max_angle)
    std::unordered_map<int, std::pair<float, float>> angles_idx;
    angles_idx[2] = std::move(std::pair{-pi, pi});
    
    std::cout << "Defining continuous system" << std::endl;
    // Create a 3D continuous-time model (e.g., mobile robot with position and orientation)
    ContinuousModel3D cont_model(tau, angles_idx);

    // Uncomment this to use 2D symbolic model (simpler 2D position-only model)
    /*auto Dx = [tau](const std::vector<float>& u) {
        Matrix M(2, 2);

        M(0, 0) = 1; M(0, 1) = 0;
        M(1, 0) = 0; M(1, 1) = 1;
        return M;
    };

    auto Dw = [tau](const std::vector<float>& u) {
        Matrix M(2, 2);

        M(0, 0) = tau; M(0, 1) = 0;
        M(1, 0) = 0; M(1, 1) = tau;
        return M;
    };

    std::vector<float> x_min{0.0f, 0.0f};
    std::vector<float> x_max{10.0f, 10.0f};
    std::vector<float> u_min{-1, -1};
    std::vector<float> u_max{1, 1};
    std::vector<float> w_min{-0.05f, -0.05f};
    std::vector<float> w_max{0.05f, 0.05f};

    std::vector<unsigned int> Nx{100, 100};
    std::vector<unsigned int> Nu{3, 3};

    
    std::cout << "Defining continuous system" << std::endl;

    ContinuousModel2D cont_model(tau);*/

    std::cout << "Defining reachability object" << std::endl;
    // Initialize reachability analysis tool with Jacobian matrices for over-approximation
    Reachability reachability(cont_model, Dx, Dw);
    // Select reachability method: BOUNDED_JACOBIAN_REACHABILITY uses Jacobian bounds for tighter approximations
    REACHABILITY_METHOD rm = BOUNDED_JACOBIAN_REACHABILITY;

    std::cout << "Symbolic construction: ...";
    // Construct the symbolic abstraction: discretize continuous system into finite transition system
    // This creates a finite-state automaton that over-approximates the continuous dynamics
    RegularSymbolicModel symb_model(cont_model, reachability, rm, Nx, Nu, x_min, x_max, u_min, u_max, w_min, w_max);
    std::cout << "\rSymbolic construction: OK" << std::endl;

    // No need for this block if using Automaton-based controller
    // This block is only needed for SafetyController or ReachabilityController
    //_________________________________________________________________________________
    std::cout << "Defining Qs_list" << std::endl;
    // Qs_list: list of symbolic states (discrete indices) that belong to the target/safe region
    std::vector<unsigned int> Qs_list;

    // Qs is the target region [a, c]x[b, d] in the 2D projection (x, y coordinates)
    // This defines a rectangular region in the state space that we want to reach or stay in
    float a = 4, b = 4, c = 8, d = 8;
    std::pair<std::vector<float>, std::vector<float>> x_min_max;
    // Iterate through all symbolic states and find those that lie within the target region
    for (size_t ksi = 0; ksi < PI(Nx); ksi++) {
        // Get the continuous bounds of the partition corresponding to symbolic state ksi
        x_min_max = symb_model.getPartitionMinAndMax(ksi);
        // Check if this partition is completely contained within the target region [a,c]x[b,d]
        if (a <= x_min_max.first.at(0) && x_min_max.second.at(0) <= c && b <= x_min_max.first.at(1) && x_min_max.second.at(1) <= d) {
            Qs_list.push_back(ksi);
        }
    }

    std::cout << "Qs_list size is: " << Qs_list.size() << std::endl;
    //_________________________________________________________________________________

    // Select the symbolic controller type:
    // - SafetyController: keeps system within safe region Qs
    // - ReachabilityController: drives system to target region Qs
    // - AutomationBasedController: enforces complex specifications via automaton
    std::cout << "Defining controller" << std::endl;
    //SafetyController controller(symb_model, SingleStageBitMap(Nx, Qs_list));
    //ReachabilityController controller(symb_model, SingleStageBitMap(Nx, Qs_list));
    // Create specification automaton that encodes the desired behavior (e.g., reach-avoid, sequencing)
    ExampleSpecification3D_1 automaton(symb_model);
    // Synthesize controller that satisfies the automaton specification
    AutomationBasedController controller(symb_model, automaton);

    std::cout << "Defining concrete model" << std::endl;
    // Combine continuous model with symbolic controller for closed-loop simulation
    ConcreteModel concrete_model(cont_model, controller);

    // Disturbance sequence: external perturbations affecting the system
    std::vector<float> w{0.04f, -0.02f, 0.01f};
    // Initial state: start from a random valid state in the controller's domain
    std::vector<float> x0 = symb_model.getPartitionMinAndMax(controller.get_random_state()).first;

    // Selecting the plotting regions (that will be plotted in the graph)
    // Extract regions from automaton for visualization (e.g., target regions, obstacles)
    Regions reg = automaton.getRegions();
    //reg.add_region(std::vector<float>{a, b}, std::vector<float>{c, d}, "green");

    // Trajectory 1: Simulate closed-loop system evolution under disturbances
    std::cout << "Defining trajectory" << std::endl;
    // Construct trajectory by iteratively applying controller and system dynamics
    std::vector<std::vector<float>> trajectory = concrete_model.contruct_trajectory(w, x0);

    std::cout << "Ploting trajectory" << std::endl;
    // Visualize the trajectory along with specification regions
    plot_trajectory(trajectory, reg);

    // Trajectory 2: Test with different disturbance and initial condition
    w = {0.03f, 0.02f, -0.01f};
    x0 = symb_model.getPartitionMinAndMax(controller.get_random_state()).first;

    std::cout << "Defining trajectory" << std::endl;
    trajectory = concrete_model.contruct_trajectory(w, x0);

    std::cout << "Ploting trajectory" << std::endl;
    plot_trajectory(trajectory, reg);
    
    // Trajectory 3: Another test case
    w = {0.03f, -0.02f, 0.01f};
    x0 = symb_model.getPartitionMinAndMax(controller.get_random_state()).first;

    std::cout << "Defining trajectory" << std::endl;
    trajectory = concrete_model.contruct_trajectory(w, x0);

    std::cout << "Ploting trajectory" << std::endl;
    plot_trajectory(trajectory, reg);
    
    // Trajectory 4: Final test case
    w = {-0.05f, 0.03f, -0.03f};
    x0 = symb_model.getPartitionMinAndMax(controller.get_random_state()).first;

    std::cout << "Defining trajectory" << std::endl;
    trajectory = concrete_model.contruct_trajectory(w, x0);

    std::cout << "Ploting trajectory" << std::endl;
    plot_trajectory(trajectory, reg);

    return 0;
}