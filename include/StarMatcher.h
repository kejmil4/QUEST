#pragma once
#include <vector>
#include <utility>
#include <Eigen/Dense>
#include "Star.h"

using StarPair = std::pair<Eigen::Vector3d, Eigen::Vector3d>;

class StarMatcher {
private:
    double angular_tolerance_rads; 

    double calculateAngle(const Eigen::Vector3d& v1, const Eigen::Vector3d& v2) const;

public:
    StarMatcher(double tolerance_degrees = 0.05);
    
    ~StarMatcher() = default;

    std::vector<StarPair> match(
        const std::vector<Eigen::Vector3d>& body_vectors, 
        const std::vector<Star>& catalog_stars
    ) const;
};