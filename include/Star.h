#pragma once
#include <string>
#include <Eigen/Dense>

class Star {
private:
    std::string id;
    double rightAscension;
    double declination;
    double visualMagnitude;
    Eigen::Vector3d position;

    Eigen::Vector3d calculatePosition();

public:
    Star(const std::string& id, double rightAscension, double declination, double visualMagnitude);

    ~Star() = default;

    const std::string& getId() const;
    double getVisualMagnitude() const;
    Eigen::Vector3d getPosition() const;
};