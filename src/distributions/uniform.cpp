#include <qse/distributions/uniform.hpp>
#include <qse/random/random.hpp>

#include <cmath>
#include <stdexcept>

namespace qse::distributions {
    UniformDistribution::UniformDistribution(double min, double max) : min(min), max(max) {
        if(!std::isfinite(min) || !std::isfinite(max) || min >= max){
            throw std::invalid_argument("Invalid uniform distribution bounds");
        }
    }

    double UniformDistribution::sample(qse::random::RandomEngine &rng) const{
        std::uniform_real_distribution<double> dist(min, max);
        return dist(rng.get_engine());
    }
}