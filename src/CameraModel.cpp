#include "../include/CameraModel.h"
#include <random>

CameraModel::CameraModel(int res_x, int res_y, double focal_len, double noise)
    : resolution_x(res_x), resolution_y(res_y), focal_length(focal_len), noise_std_dev(noise)
{
}

std::vector<PixelObservation> CameraModel::simulateImage(const std::vector<Eigen::Vector3d>& body_vectors) const {
    std::vector<PixelObservation> pixel_obs;

    std::random_device rd;
    std::mt19937 gen(rd());
    std::normal_distribution<double> noise_dist(0.0, noise_std_dev);

    double center_x = resolution_x / 2.0;
    double center_y = resolution_y / 2.0;

    for (const auto& v : body_vectors) {
        if (v.z() <= 0.0) continue;

        double u = (v.x() / v.z()) * focal_length + center_x;
        double v_coord = (v.y() / v.z()) * focal_length + center_y;

        u += noise_dist(gen);
        v_coord += noise_dist(gen);

        if (u >= 0 && u <= resolution_x && v_coord >= 0 && v_coord <= resolution_y) {
            pixel_obs.push_back({u, v_coord});
        }
    }
    return pixel_obs;
}

std::vector<Eigen::Vector3d> CameraModel::pixelsToBodyVectors(const std::vector<PixelObservation>& pixels) const {
    std::vector<Eigen::Vector3d> body_vectors;

    double center_x = resolution_x / 2.0;
    double center_y = resolution_y / 2.0;

    for (const auto& p : pixels) {
        double x_ray = (p.x - center_x) / focal_length;
        double y_ray = (p.y - center_y) / focal_length;
        double z_ray = 1.0;

        Eigen::Vector3d ray(x_ray, y_ray, z_ray);

        body_vectors.push_back(ray.normalized());
    }
    return body_vectors;
}