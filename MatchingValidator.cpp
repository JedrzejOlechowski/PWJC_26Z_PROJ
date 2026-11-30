#include "MatchingValidator.h"
#include "distances.h"

#include <algorithm>
#include <cmath>
#include <unordered_map>

namespace {

// Tolerancje ze specyfikacji: próg 1e-9 * max(1, R), koszty 1e-6 * max(1, |F|).
bool exceedsThreshold(double distance, double threshold) {
    return distance > threshold + 1e-9 * std::max(1.0, threshold);
}

bool nearlyEqual(double x, double y) {
    return std::abs(x - y) <= 1e-6 * std::max(1.0, std::abs(y));
}

// Licznik wystąpień każdego punktu jednego zbioru, wyszukiwany po identyfikatorze.
class UsageCounter {
public:
    explicit UsageCounter(const Dataset& dataset) {
        for (const Point& point : dataset.points) {
            usage_.emplace(point.id, Entry{&point, 0});
        }
    }

    // Zwraca punkt o danym identyfikatorze albo nullptr, gdy go nie ma.
    const Point* use(const std::string& id) {
        const auto it = usage_.find(id);
        if (it == usage_.end()) {
            return nullptr;
        }
        ++it->second.count;
        return it->second.point;
    }

    void reportWrongUsage(const std::string& side, std::vector<std::string>& errors) const {
        for (const auto& [id, entry] : usage_) {
            if (entry.count != 1) {
                errors.push_back("point " + id + " from " + side + " appears " + std::to_string(entry.count)
                                 + " times instead of exactly once");
            }
        }
    }

private:
    struct Entry {
        const Point* point;
        int count;
    };
    std::unordered_map<std::string, Entry> usage_;
};

} // namespace

std::vector<std::string> findMatchingErrors(const MatchingResult& result, const Dataset& a, const Dataset& b) {
    std::vector<std::string> errors;
    UsageCounter usageA(a);
    UsageCounter usageB(b);

    double distanceSum = 0.0;
    for (const Match& match : result.matches) {
        const Point* pointA = usageA.use(match.idA);
        const Point* pointB = usageB.use(match.idB);
        if (pointA == nullptr) errors.push_back("pair uses unknown point " + match.idA + " from A");
        if (pointB == nullptr) errors.push_back("pair uses unknown point " + match.idB + " from B");
        if (pointA == nullptr || pointB == nullptr) continue;

        const double distance = euclideanDistance(*pointA, *pointB);
        if (exceedsThreshold(distance, result.threshold)) {
            errors.push_back("pair " + match.idA + " " + match.idB + " exceeds threshold");
        }
        if (!nearlyEqual(match.distance, distance)) {
            errors.push_back("pair " + match.idA + " " + match.idB + " has wrong distance");
        }
        distanceSum += distance;
    }

    for (const std::string& id : result.unmatchedA) {
        if (usageA.use(id) == nullptr) errors.push_back("unknown unmatched point " + id + " from A");
    }
    for (const std::string& id : result.unmatchedB) {
        if (usageB.use(id) == nullptr) errors.push_back("unknown unmatched point " + id + " from B");
    }
    usageA.reportWrongUsage("A", errors);
    usageB.reportWrongUsage("B", errors);

    const double unmatchedCount = static_cast<double>(result.unmatchedA.size() + result.unmatchedB.size());
    if (!nearlyEqual(result.distanceCost, distanceSum)) {
        errors.push_back("distance_cost differs from the sum of pair distances");
    }
    if (!nearlyEqual(result.penaltyCost, result.penalty * unmatchedCount)) {
        errors.push_back("penalty_cost differs from penalty * number of unmatched points");
    }
    if (!nearlyEqual(result.totalCost, result.distanceCost + result.penaltyCost)) {
        errors.push_back("total_cost differs from distance_cost + penalty_cost");
    }
    return errors;
}
