#include <iostream>
#include <vector>
#include <random>
#include <algorithm>
#include <Eigen/Dense>

#include "../include/StarCatalog.h"
#include "../include/CameraModel.h"
#include "../include/StarMatcher.h"
#include "../include/QuestSolver.h"

int main() {
    std::cout << "--- Starting Star Tracker Simulation ---\n" << std::endl;

    StarCatalog catalog;
    std::cout << "Loading Star Catalog..." << std::endl;
    // Full csv
    // if (!catalog.LoadCatalog("../data/hyg_v42.csv")) {
    //     std::cerr << "FAILED to load! Please check the file path." << std::endl;
    //     return -1;
    // }
    // Pre-filtered version
    if (!catalog.LoadCatalog("../data/stars.csv")) {
        std::cerr << "FAILED to load! Please check the file path." << std::endl;
        return -1;
    }

    CameraModel camera(1024, 1024, 1000.0, 0.5);

    StarMatcher matcher(0.1);
    QuestSolver solver;

    double true_angle = 45.0 * (std::numbers::pi / 180.0);
    Eigen::Vector3d true_axis(0.0, 1.0, 0.0);
    Eigen::Quaterniond q_true(Eigen::AngleAxisd(true_angle, true_axis));

    std::cout << "TRUE Attitude (W, X, Y, Z): "
              << q_true.w() << ", " << q_true.x() << ", "
              << q_true.y() << ", " << q_true.z() << std::endl;

    Eigen::Vector3d camera_boresight_body(0.0, 0.0, 1.0);
    Eigen::Vector3d boresight_inertial = q_true.inverse() * camera_boresight_body;

    std::vector<Star> visible_stars = catalog.getStarsInFOV(boresight_inertial, 50.0);
    std::cout << "Stars visible in camera FOV: " << visible_stars.size() << std::endl;

    if (visible_stars.size() < 3) {
        std::cerr << "Not enough stars in FOV to determine attitude!" << std::endl;
        return -1;
    }

    std::vector<Eigen::Vector3d> perfect_body_vectors;
    for (const auto& star : visible_stars) {
        perfect_body_vectors.push_back(q_true * star.getPosition());
    }

    std::vector<PixelObservation> pixels = camera.simulateImage(perfect_body_vectors);
    std::vector<Eigen::Vector3d> noisy_body_vectors = camera.pixelsToBodyVectors(pixels);

    std::random_device rd;
    std::mt19937 g(rd());
    std::shuffle(noisy_body_vectors.begin(), noisy_body_vectors.end(), g);

    std::cout << "Running Star Matcher..." << std::endl;
    std::vector<StarPair> matched_pairs = matcher.match(noisy_body_vectors, visible_stars);

    std::cout << "Successfully matched " << matched_pairs.size() << " stars!" << std::endl;

    if (matched_pairs.size() < 3) {
        std::cerr << "Matcher failed to find enough stars. Satellite is lost!" << std::endl;
        return -1;
    }
    std::cout << "Running QUEST Solver..." << std::endl;
    Eigen::Quaterniond q_est = solver.solve(matched_pairs).inverse();

    std::cout << "ESTIMATED Attitude (W, X, Y, Z): "
              << q_est.w() << ", " << q_est.x() << ", "
              << q_est.y() << ", " << q_est.z() << std::endl;

    Eigen::Quaterniond q_error = q_true.inverse() * q_est;

    Eigen::AngleAxisd angle_axis_error(q_error);
    double error_degrees = angle_axis_error.angle() * (180.0 / std::numbers::pi);

    std::cout << "---------------------------------------" << std::endl;
    std::cout << "Final Attitude Error: " << error_degrees << " degrees" << std::endl;

    if (error_degrees < 0.5) {
        std::cout << "MISSION SUCCESS! The tracker works perfectly." << std::endl;
    } else {
        std::cout << "MISSION FAILED! Error is too high." << std::endl;
    }

    return 0;
}