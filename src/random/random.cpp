#include <qse/random/random.hpp>

#include <cmath> 
#include <stdexcept>

namespace qse::random {
    RandomEngine::RandomEngine(std::uint64_t seed) : engine(seed) {}
    
    std::uint64_t RandomEngine::next(){
        return engine();
    }

    double RandomEngine::uniform(double min, double max){
        if(!std::isfinite(min) || !std::isfinite(max) || min >= max){
            throw std::invalid_argument("Invalid uniform distribution bounds");
        }
        std::uniform_real_distribution<double> dist(min, max);
        return dist(engine);
    }

    double RandomEngine::normal(double mean, double stddev){
        if(!std::isfinite(mean) || !std::isfinite(stddev) || stddev < 0.0){
            throw std::invalid_argument("Invalid normal distribution parameters");
        }
        if(stddev == 0.0){
            return mean;
        }
        std::normal_distribution<double> dist(mean, stddev);
        return dist(engine);
    }
}