/**
 * @brief Aggregation strategy hierarchy (Strategy pattern)
 * @author Rytis Tauras
 *
 * The WeatherStation container can produce a single aggregate value from the
 * collection of readings it currently holds, but the meaning of that value
 * depends on the configured strategy:
 *   - AverageAggregation: arithmetic mean of readings
 *   - PeakAggregation:    largest reading
 *   - MinAggregation:     smallest reading
 *
 * If aggregate() is called on the container before a strategy has been set,
 * the container throws StrategyNotSet.
 *
 * Strategies are polymorphic, copy-deleted, and provide clone() so the
 * container can take a deep copy when its caller wants to keep ownership.
 *
 * Implementation developed with assistance from AI tools (Claude Opus 4.7).
 *
 * Namespace: Ip3
 */

#ifndef AGGREGATION_STRATEGY_H
#define AGGREGATION_STRATEGY_H

#include <memory>
#include <vector>

namespace Ip3
{

    class AggregationStrategy
    {
    public:
        AggregationStrategy();
        AggregationStrategy(const AggregationStrategy &other) = delete;
        AggregationStrategy &operator=(const AggregationStrategy &other) = delete;
        virtual ~AggregationStrategy();

        virtual std::unique_ptr<AggregationStrategy> clone() const = 0;
        virtual double aggregate(const std::vector<double> &readings) const = 0;
        virtual std::string name() const = 0;
    };

    class AverageAggregation : public AggregationStrategy
    {
    public:
        AverageAggregation();
        ~AverageAggregation() override;

        std::unique_ptr<AggregationStrategy> clone() const override;
        double aggregate(const std::vector<double> &readings) const override;
        std::string name() const override;
    };

    class PeakAggregation : public AggregationStrategy
    {
    public:
        PeakAggregation();
        ~PeakAggregation() override;

        std::unique_ptr<AggregationStrategy> clone() const override;
        double aggregate(const std::vector<double> &readings) const override;
        std::string name() const override;
    };

    class MinAggregation : public AggregationStrategy
    {
    public:
        MinAggregation();
        ~MinAggregation() override;

        std::unique_ptr<AggregationStrategy> clone() const override;
        double aggregate(const std::vector<double> &readings) const override;
        std::string name() const override;
    };

} // namespace Ip3

#endif
