/**
 * @brief WeatherStation container
 * @author Rytis Tauras
 *
 * A container that owns a collection of Sensor pointers and exposes them
 * through a bidirectional iterator. All fields are hidden behind the pimpl
 * idiom — the header declares only a forward-declared Impl and a raw pointer
 * to it. Deep copy is provided through clone() on every sensor (Prototype).
 *
 * CRUD operations are exposed as compound operators:
 *   - operator+=  insert (Create)             — duplicate id throws
 *   - get()       read   (Read)               — missing id throws
 *   - operator%=  update (Update)             — missing id throws
 *   - operator-=  remove (Delete)             — missing id throws
 *
 * Strategy pattern: the container owns an optional AggregationStrategy and
 * exposes setStrategy() and aggregate(); calling aggregate() before setting
 * a strategy throws StrategyNotSet.
 *
 * Callback: countMatching() accepts a std::function<bool(const Sensor&)>
 * and walks the sensors counting matches. Sensors whose predicate throws
 * NotImplementedException (e.g. WindSensor) are treated as non-matches and
 * silently skipped, so callbacks that touch readValue() Just Work regardless
 * of which concrete sensor types are in the container.
 *
 * Polymorphism pass-through: snapshot() walks every sensor and calls its
 * virtual readValue(), silently skipping sensors which throw
 * NotImplementedException (e.g. WindSensor).
 *
 * Implementation developed with assistance from AI tools (Claude Opus 4.7).
 *
 * Namespace: Ip3
 */

#ifndef WEATHER_STATION_H
#define WEATHER_STATION_H

#include "sensor.h"

#include <cstddef>
#include <functional>
#include <memory>
#include <string>
#include <utility>
#include <vector>

namespace Ip3
{

    class AggregationStrategy;

    class WeatherStation
    {
    private:
        struct Impl;
        Impl *pImpl;

    public:
        class BidirectionalIterator;

        WeatherStation();
        WeatherStation(const WeatherStation &other);
        WeatherStation &operator=(const WeatherStation &other);
        ~WeatherStation();

        static size_t getObjectCount();

        WeatherStation &operator+=(std::unique_ptr<Sensor> sensor);
        WeatherStation &operator-=(const std::string &id);
        WeatherStation &operator%=(std::pair<std::string, std::unique_ptr<Sensor>> entry);

        const Sensor &get(const std::string &id) const;

        bool operator==(const WeatherStation &other) const;
        bool operator!=(const WeatherStation &other) const;
        bool operator<(const WeatherStation &other) const;
        bool operator<=(const WeatherStation &other) const;
        bool operator>(const WeatherStation &other) const;
        bool operator>=(const WeatherStation &other) const;

        size_t size() const;
        bool empty() const;
        std::string toString() const;

        void setStrategy(std::unique_ptr<AggregationStrategy> strategy);
        double aggregate() const;

        size_t countMatching(std::function<bool(const Sensor &)> predicate) const;
        std::vector<double> snapshot() const;

        BidirectionalIterator begin();
        BidirectionalIterator end();

        class BidirectionalIterator
        {
        private:
            std::vector<std::unique_ptr<Sensor>>::iterator inner;

        public:
            using iterator_category = std::bidirectional_iterator_tag;
            using value_type        = std::unique_ptr<Sensor>;
            using difference_type   = std::ptrdiff_t;
            using pointer           = std::unique_ptr<Sensor> *;
            using reference         = std::unique_ptr<Sensor> &;

            BidirectionalIterator();
            explicit BidirectionalIterator(
                std::vector<std::unique_ptr<Sensor>>::iterator inner);

            reference operator*() const;
            pointer   operator->() const;

            BidirectionalIterator &operator++();
            BidirectionalIterator  operator++(int);
            BidirectionalIterator &operator--();
            BidirectionalIterator  operator--(int);

            bool operator==(const BidirectionalIterator &other) const;
            bool operator!=(const BidirectionalIterator &other) const;
        };
    };

} // namespace Ip3

#endif
