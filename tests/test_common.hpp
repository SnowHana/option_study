#pragma once

// External Libraries
#include <gtest/gtest.h>
#include <cmath>
#include <vector>
#include <algorithm>

// Project Headers
#include "european.hpp"
#include "fdm.hpp"
#include "montecarlo.hpp"


#define EXPECT_RELATIVE_NEAR(val1, val2, tol_percent) \
    EXPECT_LT(std::abs((val1) - (val2)) / std::max(std::abs(val1), 1e-10), tol_percent)
