#pragma once
#include <vector>
#include "Star.h"
#include <string>
#include <fstream>
#include <Eigen/Dense>

class StarCatalog {
private:
    std::vector<Star> catalog;
    bool parseLine(const std::string& line, std::string& id, double& ra, double& dec, double& mag);

public:
    StarCatalog();
    ~StarCatalog() = default;

    bool LoadCatalog(const std::string& filepath);

    std::vector<Star> getStarsInFOV(const Eigen::Vector3d& boresight, double fovDegrees) const;

};
