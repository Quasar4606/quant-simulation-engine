#include<qse/distributions/bernoulli.hpp>
#include<qse/random/random.hpp>

#include <cmath>
#include <stdexcept>

namespace qse::distributions{
    BernoulliDistribution::BernoulliDistribution(double p) : probability(p) {
        if(!std::isfinite(p) || p < 0.0 || p > 1.0){
            throw std::invalid_argument("Invalid Bernoulli probability");
        }
    }
    
    bool BernoulliDistribution::sample(qse::random::RandomEngine &rng) const {
        std::bernoulli_distribution dist(probability);
        return dist(rng.get_engine());
    }
}