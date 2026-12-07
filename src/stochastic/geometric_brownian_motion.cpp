#include <qse/stochastic/geometric_brownian_motion.hpp>
#include <qse/random/random.hpp>
#include <qse/distributions/normal.hpp>

#include <cstddef>
#include <cmath>
#include <stdexcept>
#include <vector>

namespace qse::stochastic {
    GeometricBrownianMotion::GeometricBrownianMotion(
        double initial_price,
        double drift,
        double volatility,
        double total_time,
        std::size_t steps
    ) : initial_price(initial_price), drift(drift), volatility(volatility), total_time(total_time), steps(steps) {
        if(!std::isfinite(initial_price) || initial_price <= 0.0){
            throw std::invalid_argument("Invalid intial price");
        }
        if(!std::isfinite(drift)){
            throw std::invalid_argument("Invalid drift");
        }
        if(!std::isfinite(volatility) || volatility < 0.0) {
            throw std::invalid_argument("Invalid volatility");
        }
        if(!std::isfinite(total_time) || total_time <= 0.0){
            throw std::invalid_argument("Invalid total time");
        }
        if(steps == 0){
            throw std::invalid_argument("Invalid steps");
        }
    }

    std::vector<double> GeometricBrownianMotion::simulate(qse::random::RandomEngine &rng) const{
        std::vector<double> path(steps+1, 0.0);
        path[0] = initial_price;
        double dt = total_time / static_cast<double>(steps);
        double sqrt_dt = std::sqrt(dt);
        qse::distributions::NormalDistribution standard_normal(0.0, 1.0);
        for(std::size_t i = 1;i<=steps;i++){
            double z = standard_normal.sample(rng);
            path[i] = path[i-1] * std::exp((drift - 0.5 * volatility * volatility) * dt + volatility * sqrt_dt * z);
        }
        return path;
    }
}