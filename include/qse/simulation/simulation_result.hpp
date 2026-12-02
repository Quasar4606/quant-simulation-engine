#pragma once

namespace qse::simulation {
    struct SimulationResult {
        double mean;
        double variance;
        double standard_deviation;
        double standard_error;
        double confidence_interval_lower;
        double confidence_interval_upper;
    };
}