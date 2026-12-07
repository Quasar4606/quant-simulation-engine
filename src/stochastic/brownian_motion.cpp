#include <qse/stochastic/brownian_motion.hpp>

#include <qse/random/random.hpp>
#include <qse/distributions/normal.hpp>

#include <cstddef>
#include <stdexcept>
#include <cmath>

namespace qse::stochastic {
    BrownianMotion::BrownianMotion(double total_time, std::size_t steps) : total_time(total_time), steps(steps) {
        if(!std::isfinite(total_time) || total_time <= 0.0 || steps == 0){
            throw std::invalid_argument("Invalid Brownian motion parameters");
        }
    } 

    std::vector<double> BrownianMotion::simulate(qse::random::RandomEngine &rng) const{
        std::vector<double> path(steps+1, 0.0);
        double dt = total_time / static_cast<double>(steps);
        double sqrt_dt = std::sqrt(dt);
        qse::distributions::NormalDistribution standard_normal(0.0, 1.0);
        for(std::size_t i = 1;i<=steps;i++){
            double z = standard_normal.sample(rng);
            path[i] = path[i-1] + sqrt_dt * z;
        }
        return path;
    }
}