#include "../include/StarMatcher.h"

StarMatcher::StarMatcher(double tolerance_degrees) {
    angular_tolerance_rads = tolerance_degrees * std::numbers::pi / 180.0;
}

double StarMatcher::calculateAngle(const Eigen::Vector3d& v1, const Eigen::Vector3d& v2) const {
    double dot_product = std::clamp(v1.dot(v2), -1.0, 1.0);
    return std::acos(dot_product);
}

std::vector<StarPair> StarMatcher::match(const std::vector<Eigen::Vector3d>& body_vectors, const std::vector<Star>& catalog_stars) const {
    std::vector<StarPair> matched_pairs;

    if (body_vectors.size() < 3) return matched_pairs;

    Eigen::Vector3d b1 = body_vectors[0];
    Eigen::Vector3d b2 = body_vectors[1];
    Eigen::Vector3d b3 = body_vectors[2];
    // TODO: Implement brightness sorting and iterative combination search to reject false stars

    double body_12 = calculateAngle(b1, b2);
    double body_23 = calculateAngle(b2, b3);
    double body_31 = calculateAngle(b3, b1);

    for (size_t i = 0; i < catalog_stars.size(); ++i) {
        for (size_t j = 0; j < catalog_stars.size(); ++j) {
            if (i == j) continue;

            double cat_12 = calculateAngle(catalog_stars[i].getPosition(), catalog_stars[j].getPosition());

            if (std::abs(cat_12 - body_12) <= angular_tolerance_rads) {

                for (size_t k = 0; k < catalog_stars.size(); ++k) {
                    if (k == i || k == j) continue;

                    double cat_23 = calculateAngle(catalog_stars[j].getPosition(), catalog_stars[k].getPosition());
                    double cat_31 = calculateAngle(catalog_stars[k].getPosition(), catalog_stars[i].getPosition());

                    if (std::abs(cat_23 - body_23) <= angular_tolerance_rads &&
                        std::abs(cat_31 - body_31) <= angular_tolerance_rads) {

                        matched_pairs.push_back({b1, catalog_stars[i].getPosition()});
                        matched_pairs.push_back({b2, catalog_stars[j].getPosition()});
                        matched_pairs.push_back({b3, catalog_stars[k].getPosition()});

                        return matched_pairs;
                    }
                }
            }
        }
    }

    return matched_pairs;
}
