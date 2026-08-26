#pragma once
#include <Eigen/Dense>
#include <vector>
#include "Star.h"


struct PixelObservation {
    double x;
    double y;
};

class CameraModel {
private:
    int resolution_x;
    int resolution_y;
    double focal_length;
    
    double noise_std_dev;

public:
    CameraModel(int res_x, int res_y, double focal_len, double noise);

    std::vector<PixelObservation> simulateImage(const std::vector<Eigen::Vector3d>& body_vectors) const;

    std::vector<Eigen::Vector3d> pixelsToBodyVectors(const std::vector<PixelObservation>& pixels) const;
};