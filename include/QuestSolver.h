#pragma once
#include <vector>
#include <utility>
#include <Eigen/Dense>

using StarPair = std::pair<Eigen::Vector3d, Eigen::Vector3d>;

class QuestSolver {
private:
    Eigen::Matrix4d K_matrix;

    Eigen::Matrix3d computeBMatrix(const std::vector<StarPair>& matched_stars, const std::vector<double>& weights) const;

    void computeKMatrix(const Eigen::Matrix3d& B);

public:
    QuestSolver();
    ~QuestSolver() = default;

    Eigen::Quaterniond solve(const std::vector<StarPair>& matched_stars, std::vector<double> weights = {});
};