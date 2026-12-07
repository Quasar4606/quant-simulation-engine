#include <qse/random/random.hpp>

namespace qse::random {
    RandomEngine::RandomEngine(std::uint64_t seed) : engine(seed) {}
    
    std::uint64_t RandomEngine::next(){
        return engine();
    }

    std::mt19937_64 &RandomEngine::get_engine(){
        return engine;
    }

}