#include <iostream>
#include <fstream>
#include <vector>
#include <Eigen/Dense>
#include <nlohmann/json.hpp>

using json = nlohmann::json;

int main(int argc, char **argv)
{
    const std::string path = (argc > 1) ? argv[1] : "/Users/kaitohara-lee/Documents/cpptest/Data/ScannedPoints.mrk.json";

    std::ifstream in(path);
    if (!in)
    {
        std::cerr << "Could not open " << path << "\n";
        return 1;
    }

    json j;
    in >> j;

    std::vector<Eigen::Vector3d> P;

    // Expect: markups[0].controlPoints[*].position = [x,y,z]
    const auto &cps = j.at("markups").at(0).at("controlPoints");
    P.reserve(cps.size());
    for (const auto &cp : cps)
    {
        const auto &pos = cp.at("position");
        // Some files may be float; get<double>() handles both.
        P.emplace_back(pos.at(0).get<double>(),
                       pos.at(1).get<double>(),
                       pos.at(2).get<double>());
    }

    std::cout << "Loaded " << P.size() << " points\n";

    for (size_t i = 0; i < std::min<size_t>(5, P.size()); ++i)
    {
        std::cout << i << ": (" << P[i].x() << ", "
                  << P[i].y() << ", " << P[i].z() << ")\n";
    }
    return 0;
}
