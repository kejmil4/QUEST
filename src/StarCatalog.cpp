#include "../include/StarCatalog.h"
#include <sstream>
#include <stdexcept>
#include <iostream>

StarCatalog::StarCatalog() {}

bool StarCatalog::LoadCatalog(const std::string& filepath) {
    std::ifstream file(filepath);

    if (!file.is_open()) {
        return false;
    }

    std::string line;
    std::string id;
    double ra, dec, mag;

    std::getline(file, line);

    while (std::getline(file, line)) {
        if (parseLine(line, id, ra, dec, mag)) {
            catalog.push_back(Star(id, ra, dec, mag));
        }
    }
    return true;
}


bool StarCatalog::parseLine(const std::string& line, std::string& id, double& ra, double& dec, double& mag) {
    std::string cell;
    std::stringstream lineStream(line);

    try {
        std::getline(lineStream, cell, ',');
        id = cell;

        for (int i = 0; i < 6; ++i) std::getline(lineStream, cell, ',');

        std::getline(lineStream, cell, ',');
        if (cell.empty()) return false;
        ra = std::stod(cell) * 15.0;

        std::getline(lineStream, cell, ',');
        if (cell.empty()) return false;
        dec = std::stod(cell);

        for (int i = 0; i < 4; ++i) std::getline(lineStream, cell, ',');

        std::getline(lineStream, cell, ',');
        if (cell.empty()) return false;
        mag = std::stod(cell);

        // If the star is dimmer than 6.0, return false to skip it since its not visible
        if (mag > 6.0) {
            return false;
        }

        return true;
    }
    catch (const std::invalid_argument& e) {
        return false;
    }
    catch (const std::out_of_range& e) {
        return false;
    }
}

constexpr double DEG_TO_RAD = std::numbers::pi / 180.0;

std::vector<Star> StarCatalog::getStarsInFOV(const Eigen::Vector3d& boresight, double fovDegrees) const {
    std::vector<Star> starsInFOV;
    double fovHalfRads = fovDegrees * DEG_TO_RAD / 2;
    double threshold = std::cos(fovHalfRads);
    for (const auto& star : catalog) {
        double dot_product = boresight.dot(star.getPosition());
        if (dot_product >= threshold) {
            starsInFOV.push_back(star);
        }
    }
    return starsInFOV;
}