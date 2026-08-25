#include "../include/Star.h"
#include <cmath>
#include <numbers>

Star::Star(const std::string &id, double rightAscension, double declination, double visualMagnitude)
    : id(id),
    rightAscension(rightAscension),
    declination(declination),
    visualMagnitude(visualMagnitude)
{
    position = calculatePosition();
}

constexpr double DEG_TO_RAD = std::numbers::pi / 180.0;

Eigen::Vector3d Star::calculatePosition()
{
    double alpha = rightAscension * DEG_TO_RAD;
    double delta = declination * DEG_TO_RAD;

    double x = std::cos(delta) * std::cos(alpha);
    double y = std::cos(delta) * std::sin(alpha);
    double z = std::sin(delta);

    return Eigen::Vector3d(x, y, z);
}

const std::string& Star::getId() const
{
    return id;
}
double Star::getVisualMagnitude() const {
    return visualMagnitude;
}
Eigen::Vector3d Star::getPosition() const {
    return position;
}
