#include "../include/QuestSolver.h"
#include <iostream>

QuestSolver::QuestSolver() {
    K_matrix.setZero();
}

Eigen::Matrix3d QuestSolver::computeBMatrix(const std::vector<StarPair>& matched_stars, const std::vector<double>& weights) const {
    Eigen::Matrix3d B = Eigen::Matrix3d::Zero();

    for (size_t i = 0; i < matched_stars.size(); ++i) {
        double w = weights.empty() ? 1.0 : weights[i];

        Eigen::Vector3d b = matched_stars[i].first;
        Eigen::Vector3d r = matched_stars[i].second;

        B += w * (b * r.transpose());
    }
    return B;
}

void QuestSolver::computeKMatrix(const Eigen::Matrix3d& B) {
    double sigma = B.trace();

    Eigen::Matrix3d S = B + B.transpose();

    Eigen::Vector3d Z;
    Z << B(1, 2) - B(2, 1),
         B(2, 0) - B(0, 2),
         B(0, 1) - B(1, 0);

    K_matrix.setZero();

    K_matrix.topLeftCorner<3, 3>() = S - (sigma * Eigen::Matrix3d::Identity());

    K_matrix.topRightCorner<3, 1>() = Z;

    K_matrix.bottomLeftCorner<1, 3>() = Z.transpose();

    K_matrix(3, 3) = sigma;
}

Eigen::Quaterniond QuestSolver::solve(const std::vector<StarPair>& matched_stars, std::vector<double> weights) {
    if (matched_stars.empty()) {
        std::cerr << "Warning: No matched stars provided to solver!" << std::endl;
        return Eigen::Quaterniond::Identity();
    }

    Eigen::Matrix3d B = computeBMatrix(matched_stars, weights);
    computeKMatrix(B);

    Eigen::SelfAdjointEigenSolver<Eigen::Matrix4d> eigensolver(K_matrix);

    Eigen::Vector4d optimal_q = eigensolver.eigenvectors().col(3);

    return Eigen::Quaterniond(optimal_q(3), optimal_q(0), optimal_q(1), optimal_q(2)).normalized();
}