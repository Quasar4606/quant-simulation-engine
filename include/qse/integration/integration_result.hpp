#pragma once

namespace qse::integration {
    struct IntegrationResult{
        double estimate;
        double variance;
        double standard_deviation;
        double standard_error;
        double confidence_interval_lower;
        double confidence_interval_upper;
    };
}