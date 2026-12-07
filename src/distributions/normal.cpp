#include <qse/distributions/normal.hpp>
#include <qse/random/random.hpp>

#include <cmath>
#include <stdexcept>

namespace qse::distributions {
    NormalDistribution::NormalDistribution(double mean, double stddev) : mean(mean), stddev(stddev) {
        if(!std::isfinite(mean) || !std::isfinite(stddev) || stddev < 0.0){
            throw std::invalid_argument("Invalid normal distribution parameters");
        }
    }

    double NormalDistribution::sample(qse::random::RandomEngine &rng) const{
        if(stddev == 0) return mean;
        std::normal_distribution<double> dist(mean, stddev);
        return dist(rng.get_engine());
    }
}