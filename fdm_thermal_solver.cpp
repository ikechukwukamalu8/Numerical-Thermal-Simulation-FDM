/**
 * @file fdm_thermal_solver.cpp
 * @brief Numerical Thermal Simulation Engine via Finite Difference Methods
 * @author Ikechukwu Okechi Kamalu
 * * Description: Implements a 1D transient heat equation solver using an explicit 
 * central finite difference scheme. Simulates thermal propagation across a continuous 
 * physical domain over discrete time intervals.
 */

#include <iostream>
#include <vector>
#include <iomanip>

int main() {
    // 1. Define Physical and Numerical Simulation Parameters
    const double domain_length = 1.0;     // Total length of the spatial domain (meters)
    const int spatial_nodes = 11;         // Number of discrete spatial calculation grid points
    const double dx = domain_length / (spatial_nodes - 1); // Distance between adjacent grid nodes
    
    const double thermal_diffusivity = 0.01; // Material core property (alpha)
    const double dt = 0.005;              // Discrete simulated time step (seconds)
    const int total_time_steps = 100;    // Total temporal evaluation tracking steps
    
    // Calculate Fourier Number stability criteria to verify numerical convergence (Fo must be <= 0.5)
    double fourier_number = (thermal_diffusivity * dt) / (dx * dx);
    
    std::cout << "===================================================\n";
    std::cout << "     NUMERICAL THERMAL SIMULATION ENGINE (FDM)     \n";
    std::cout << "===================================================\n";
    std::cout << "Spatial Grid Step (dx) : " << dx << " m\n";
    std::cout << "Temporal Time Step (dt): " << dt << " s\n";
    std::cout << "Calculated Fourier Stability Number (Fo): " << fourier_number << "\n";
    
    // Explicit stability condition validation
    if (fourier_number > 0.5) {
        std::cout << "CRITICAL ERROR: System unstable. Fourier number exceeds 0.5 boundary threshold.\n";
        std::cout << "Execution Halted: Reduce time step (dt) to guarantee numerical convergence.\n";
        return 1;
    }
    std::cout << "Stability conditions verified. Launching simulation loop...\n";

    // 2. Initialize Thermal Vector Fields
    // Boundary Conditions: Fixed ambient ends at 20.0°C. 
    // Initial State: Internal core section experiences a thermal load spike of 100.0°C.
    std::vector<double> T_current(spatial_nodes, 100.0);
    T_current[0] = 20.0;
    T_current[spatial_nodes - 1] = 20.0;
    
    std::vector<double> T_next = T_current;

    // 3. Run Temporal Iteration Loop (Explicit Finite Difference Execution)
    for (int step = 0; step <= total_time_steps; ++step) {
        
        // Apply the explicit central difference stencil across inner spatial coordinates
        for (int i = 1; i < spatial_nodes - 1; ++i) {
            T_next[i] = T_current[i] + fourier_number * (T_current[i + 1] - 2.0 * T_current[i] + T_current[i - 1]);
        }
        
        // Update temporal system state vector
        T_current = T_next;
        
        // Print field snapshot profiles at regular tracking intervals
        if (step % 20 == 0) {
            std::cout << "\n[Time-Step Tracker] Step: " << step << " | Elapsed Time: " << (step * dt) << " s\n";
            std::cout << "Profile Field: ";
            std::cout << std::fixed << std::setprecision(2);
            for (int i = 0; i < spatial_nodes; ++i) {
                std::cout << T_current[i] << "  ";
            }
            std::cout << "\n";
        }
    }
    
    std::cout << "\n===================================================\n";
    std::cout << "Simulation completed successfully under absolute stability.\n";
    std::cout << "===================================================\n";
    
    return 0;
}
