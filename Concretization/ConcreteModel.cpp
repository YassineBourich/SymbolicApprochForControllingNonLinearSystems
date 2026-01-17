#include "ConcreteModel.hpp"

// Constructor: combine continuous model with symbolic controller for closed-loop simulation
ConcreteModel::ConcreteModel(ContinuousSystem& cont_model, SymbolicController& symb_controller)
 : cont_model(cont_model), symb_controller(symb_controller) {}

// Simulate closed-loop trajectory: apply controller to continuous system under disturbances
// Returns sequence of states [x_0, x_1, ..., x_T] where T is when controller finishes or max_iter reached
std::vector<std::vector<float>> ConcreteModel::contruct_trajectory(const std::vector<float>& w, const std::vector<float>& x0, size_t max_iter) {
    // Reset controller state (important for automaton-based controllers)
    symb_controller.reset();
    std::vector<std::vector<float>> trajectory;

    // Initialize trajectory with initial state
    trajectory.push_back(x0);
    size_t t = 0;
    std::vector<float> x_t;
    std::vector<float> x_tp1;
    unsigned int sigma;
    std::cout << "Defining g" << std::endl;
    // Simulate until controller reaches terminal state or max iterations
    while ((!symb_controller.is_finished(symb_controller.q(trajectory.at(trajectory.size() - 1)))) && (t < max_iter)) {
        t++;
        // Get current state
        x_t = trajectory.at(trajectory.size() - 1);
        // Quantize to symbolic state and get control command
        sigma = symb_controller.h(symb_controller.q(x_t));
        // Apply continuous dynamics: x_{t+1} = f(x_t, u_t, w)
        x_tp1 = cont_model.f(x_t, symb_controller.p(sigma), w);
        // Handle periodic angles (wrap to valid range)
        correct_f_angles(cont_model, x_tp1);
        // Append to trajectory
        trajectory.push_back(x_tp1);
    }

    return trajectory;
}