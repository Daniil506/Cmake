// Copyright 2026 Daniil506

#include "lib_calculator/math_functions.h"

#include <cmath>
#include <stdexcept>

namespace {

const double kPi = 3.14159265358979323846;
const double kTwoPi = 2.0 * kPi;
const double kEpsilon = 1e-15;

double reduce_angle(double value) {
    value = std::fmod(value, kTwoPi);
    if (value > kPi) {
        value -= kTwoPi;
    } else if (value < -kPi) {
        value += kTwoPi;
    }
    return value;
}

}  // namespace

double my_sin(double value) {
    if (!std::isfinite(value)) {
        throw std::domain_error("sin(): argument must be finite");
    }

    const double x = reduce_angle(value);
    double term = x;
    double result = x;

    for (int index = 1; index <= 100; ++index) {
        const double first = static_cast<double>(2 * index);
        const double second = static_cast<double>(2 * index + 1);
        term *= -(x * x) / (first * second);
        result += term;
        if (std::fabs(term) < kEpsilon) {
            break;
        }
    }

    return result;
}

double my_cos(double value) {
    if (!std::isfinite(value)) {
        throw std::domain_error("cos(): argument must be finite");
    }

    const double x = reduce_angle(value);
    double term = 1.0;
    double result = 1.0;

    for (int index = 1; index <= 100; ++index) {
        const double first = static_cast<double>(2 * index - 1);
        const double second = static_cast<double>(2 * index);
        term *= -(x * x) / (first * second);
        result += term;
        if (std::fabs(term) < kEpsilon) {
            break;
        }
    }

    return result;
}

double my_tg(double value) {
    const double denominator = my_cos(value);
    if (std::fabs(denominator) < 1e-12) {
        throw std::domain_error("tg(): cosine is zero");
    }
    return my_sin(value) / denominator;
}

double my_ctg(double value) {
    const double denominator = my_sin(value);
    if (std::fabs(denominator) < 1e-12) {
        throw std::domain_error("ctg(): sine is zero");
    }
    return my_cos(value) / denominator;
}

double my_abs(double value) {
    return std::fabs(value);
}
