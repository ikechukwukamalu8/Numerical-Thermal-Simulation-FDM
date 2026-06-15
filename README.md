# Numerical Thermal Simulation Engine via Finite Difference Methods

This repository features a native **C++** application implementing classical **Numerical Methods** to solve physical transport equations. It deploys a one-dimensional **Finite Difference Method (FDM)** using an explicit central difference numerical approximation scheme to simulate dynamic, transient thermal dissipation over space and time.

---

## Engineering Domain & Physical Context

Predicting dynamic temperature distribution across physical media is critical for calculating stress tolerances, operational parameters, and life-cycle degradation in industrial components. When an asset experiences a thermal spike, heat disperses toward lower-energy states until it matches boundary equilibrium. 

This engine simulates this physical progression deterministically by tracking changes over discrete steps, serving as a baseline mathematical benchmark for traditional physics-driven simulations.

---

## Core Numerical Formulation

The simulation solves the transient 1D heat equation without internal heat generation sources, which is governed by the following parabolic partial differential equation (PDE):

$$\frac{\partial T}{\partial t} = \alpha \frac{\partial^2 T}{\partial x^2}$$

Where $\alpha$ represents the material's thermal diffusivity coefficient. Utilizing Taylor series expansions, the continuous derivatives are mapped onto discrete grids via an explicit finite difference stencil:

$$T_i^{n+1} = T_i^n + \text{Fo} \left( T_{i+1}^n - 2T_i^n + T_{i-1}^n \right)$$

* $T_i^n$: Temperature at spatial coordinate index $i$ and temporal iteration step $n$.
* $\text{Fo}$: The dimensionless stability criterion parameter (Fourier Number), defined as:

$$\text{Fo} = \frac{\alpha \Delta t}{(\Delta x)^2}$$

To guarantee numerical convergence and avoid infinite error accumulation, the simulation strictly enforces the stability threshold condition:

$$\text{Fo} \le 0.5$$

---

## Implementation Structure

* **`fdm_thermal_solver.cpp`**: Core C++ engine source code utilizing the standard library (`std::vector`) to maintain state matrices, optimize inner loops, and monitor stability criteria constraints.

---

## Simulation Execution Output Profile

When compiled and executed using any standard C++ compiler, the numerical engine maps convergence towards equilibrium across fixed $20.0^\circ\text{C}$ boundaries:

```text
===================================================
     NUMERICAL THERMAL SIMULATION ENGINE (FDM)     
===================================================
Spatial Grid Step (dx) : 0.10 m
Temporal Time Step (dt): 0.01 s
Calculated Fourier Stability Number (Fo): 0.500000
Stability conditions verified. Launching simulation loop...

[Time-Step Tracker] Step: 0 | Elapsed Time: 0.00 s
Profile Field: 20.00  100.00  100.00  100.00  100.00  100.00  100.00  100.00  100.00  100.00  20.00  

[Time-Step Tracker] Step: 20 | Elapsed Time: 0.10 s
Profile Field: 20.00  32.03  44.02  55.83  65.41  68.75  65.41  55.83  44.02  32.03  20.00  

[Time-Step Tracker] Step: 40 | Elapsed Time: 0.20 s
Profile Field: 20.00  24.97  29.93  34.79  38.74  40.11  38.74  34.79  29.93  24.97  20.00  

[Time-Step Tracker] Step: 100 | Elapsed Time: 0.50 s
Profile Field: 20.00  20.17  20.32  20.45  20.53  20.56  20.53  20.45  20.32  20.17  20.00  

===================================================
Simulation completed successfully under absolute stability.
===================================================
