# Star Tracker Attitude Determination System

A from-scratch C++ Guidance, Navigation, and Control (GNC) software stack that simulates a spacecraft's star tracker. This project solves the "Lost in Space" problem using geometric triangle matching and calculates the spacecraft's 3D orientation (attitude) using Davenport's q-method (QUEST algorithm).

## 🚀 Overview

Star trackers are the most accurate attitude sensors on modern spacecraft. This project simulates the entire data pipeline, from reading an inertial star catalog to simulating noisy camera pixels, matching the star patterns, and solving Wahba's problem to find the optimal rotation quaternion.

### Core Components

*   **StarCatalog (Inertial Frame):** Parses the HYG database (CSV) into 3D unit vectors. Filters stars by magnitude and calculates which stars fall within a specific Field of View (FOV).
*   **CameraModel (Body Frame):** Acts as a Software-in-the-Loop (SIL) sensor. Projects 3D inertial vectors onto a 2D camera plane using the Pinhole Camera Model and injects Gaussian noise to simulate real-world sensor/centroiding inaccuracies.
*   **StarMatcher ("Lost in Space"):** A geometric pattern recognition algorithm that calculates the angular distances between camera dots and searches the catalog for matching triangles to identify the stars.
*   **QuestSolver (Attitude Determination):** Uses the Eigen library to build the B-Matrix and Davenport's K-Matrix, solving for the optimal attitude quaternion via eigenvalue decomposition.

## 🛠️ Prerequisites

To build and run this project, you will need:
*   C++20 compatible compiler (GCC, Clang, or MSVC)
*   [CMake](https://cmake.org/) (VERSION 3.20 or higher)
*   [Eigen3](https://eigen.tuxfamily.org/) (For heavy linear algebra)
*   A star catalog CSV file (e.g., the HYG Database) placed in the data directory, a pre-filtered version is located there already

## ⚙️ Build Instructions

This project uses CMake for its build system. Open your terminal and run:

```bash
# Clone the repository
git clone [https://github.com/YOUR_USERNAME/StarTracker.git](https://github.com/YOUR_USERNAME/StarTracker.git)
cd StarTracker

# Create a build directory
mkdir build
cd build

# Run CMake and compile
cmake ..
cmake --build .