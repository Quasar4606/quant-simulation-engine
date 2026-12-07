#pragma once

namespace qse::pricing {

    struct OptionResult {
        double price;
        double variance;
        double standard_error;
        double ci_lower;
        double ci_upper;
    };
}