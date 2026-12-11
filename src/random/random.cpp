#include "random.h"

#include <random>
#include <stdexcept>

int Random::between(int minInclusive, int maxInclusive)
{
    if (minInclusive > maxInclusive) {
        throw std::invalid_argument("minimum must not exceed maximum");
    }

    static std::mt19937 engine(std::random_device{}());
    std::uniform_int_distribution<int> distribution(minInclusive, maxInclusive);
    return distribution(engine);
}
