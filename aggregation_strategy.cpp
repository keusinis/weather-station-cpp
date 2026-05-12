#include "aggregation_strategy.h"
#include "exceptions.h"

#include <string>

namespace Ip3
{

AggregationStrategy::AggregationStrategy()
{
}

AggregationStrategy::~AggregationStrategy()
{
}

AverageAggregation::AverageAggregation()
{
}

AverageAggregation::~AverageAggregation()
{
}

std::unique_ptr<AggregationStrategy> AverageAggregation::clone() const
{
    return std::unique_ptr<AggregationStrategy>(new AverageAggregation());
}

double AverageAggregation::aggregate(const std::vector<double> &readings) const
{
    if (readings.empty())
        throw WeatherStationException("AverageAggregation::aggregate: no readings");
    double sum = 0.0;
    for (double value : readings)
        sum += value;
    return sum / static_cast<double>(readings.size());
}

std::string AverageAggregation::name() const
{
    return "average";
}

PeakAggregation::PeakAggregation()
{
}

PeakAggregation::~PeakAggregation()
{
}

std::unique_ptr<AggregationStrategy> PeakAggregation::clone() const
{
    return std::unique_ptr<AggregationStrategy>(new PeakAggregation());
}

double PeakAggregation::aggregate(const std::vector<double> &readings) const
{
    if (readings.empty())
        throw WeatherStationException("PeakAggregation::aggregate: no readings");
    double best = readings[0];
    for (size_t i = 1; i < readings.size(); ++i)
    {
        if (readings[i] > best)
            best = readings[i];
    }
    return best;
}

std::string PeakAggregation::name() const
{
    return "peak";
}

MinAggregation::MinAggregation()
{
}

MinAggregation::~MinAggregation()
{
}

std::unique_ptr<AggregationStrategy> MinAggregation::clone() const
{
    return std::unique_ptr<AggregationStrategy>(new MinAggregation());
}

double MinAggregation::aggregate(const std::vector<double> &readings) const
{
    if (readings.empty())
        throw WeatherStationException("MinAggregation::aggregate: no readings");
    double best = readings[0];
    for (size_t i = 1; i < readings.size(); ++i)
    {
        if (readings[i] < best)
            best = readings[i];
    }
    return best;
}

std::string MinAggregation::name() const
{
    return "min";
}

} // namespace Ip3
