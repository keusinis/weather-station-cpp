#include "weather_station.h"
#include "aggregation_strategy.h"
#include "exceptions.h"

#include <algorithm>
#include <sstream>

namespace Ip3
{

struct WeatherStation::Impl
{
    static size_t objectCount;

    std::vector<std::unique_ptr<Sensor>> sensors;
    std::unique_ptr<AggregationStrategy> strategy;

    Impl()
    {
        ++objectCount;
    }

    Impl(const Impl &other)
    {
        ++objectCount;
        sensors.reserve(other.sensors.size());
        for (const auto &sensor : other.sensors)
            sensors.push_back(sensor->clone());
        if (other.strategy)
            strategy = other.strategy->clone();
    }

    ~Impl()
    {
        --objectCount;
    }

    std::vector<std::unique_ptr<Sensor>>::iterator findById(const std::string &id)
    {
        for (auto it = sensors.begin(); it != sensors.end(); ++it)
        {
            if ((*it)->getId() == id)
                return it;
        }
        return sensors.end();
    }

    std::vector<std::unique_ptr<Sensor>>::const_iterator findById(const std::string &id) const
    {
        for (auto it = sensors.begin(); it != sensors.end(); ++it)
        {
            if ((*it)->getId() == id)
                return it;
        }
        return sensors.end();
    }
};

size_t WeatherStation::Impl::objectCount = 0;

WeatherStation::WeatherStation()
    : pImpl(new Impl())
{
}

WeatherStation::WeatherStation(const WeatherStation &other)
    : pImpl(new Impl(*other.pImpl))
{
}

WeatherStation &WeatherStation::operator=(const WeatherStation &other)
{
    if (this != &other)
    {
        delete pImpl;
        pImpl = new Impl(*other.pImpl);
    }
    return *this;
}

WeatherStation::~WeatherStation()
{
    delete pImpl;
}

size_t WeatherStation::getObjectCount()
{
    return Impl::objectCount;
}

WeatherStation &WeatherStation::operator+=(std::unique_ptr<Sensor> sensor)
{
    if (!sensor)
        throw WeatherStationException("WeatherStation::operator+=: null sensor");
    if (pImpl->findById(sensor->getId()) != pImpl->sensors.end())
        throw WeatherStationException(
            "WeatherStation::operator+=: duplicate id \"" + sensor->getId() + "\"");
    pImpl->sensors.push_back(std::move(sensor));
    return *this;
}

WeatherStation &WeatherStation::operator-=(const std::string &id)
{
    auto it = pImpl->findById(id);
    if (it == pImpl->sensors.end())
        throw WeatherStationException(
            "WeatherStation::operator-=: id not found \"" + id + "\"");
    pImpl->sensors.erase(it);
    return *this;
}

WeatherStation &WeatherStation::operator%=(
    std::pair<std::string, std::unique_ptr<Sensor>> entry)
{
    auto it = pImpl->findById(entry.first);
    if (it == pImpl->sensors.end())
        throw WeatherStationException(
            "WeatherStation::operator%=: id not found \"" + entry.first + "\"");
    if (!entry.second)
        throw WeatherStationException(
            "WeatherStation::operator%=: null replacement sensor");
    *it = std::move(entry.second);
    return *this;
}

const Sensor &WeatherStation::get(const std::string &id) const
{
    auto it = pImpl->findById(id);
    if (it == pImpl->sensors.end())
        throw WeatherStationException(
            "WeatherStation::get: id not found \"" + id + "\"");
    return **it;
}

static std::vector<std::string> sortedKeys(
    const std::vector<std::unique_ptr<Sensor>> &sensors)
{
    std::vector<std::string> keys;
    keys.reserve(sensors.size());
    for (const auto &sensor : sensors)
        keys.push_back(sensor->getId() + "|" + sensor->getType());
    std::sort(keys.begin(), keys.end());
    return keys;
}

bool WeatherStation::operator==(const WeatherStation &other) const
{
    if (pImpl->sensors.size() != other.pImpl->sensors.size())
        return false;
    return sortedKeys(pImpl->sensors) == sortedKeys(other.pImpl->sensors);
}

bool WeatherStation::operator!=(const WeatherStation &other) const
{
    return !(*this == other);
}

bool WeatherStation::operator<(const WeatherStation &other) const
{
    auto a = sortedKeys(pImpl->sensors);
    auto b = sortedKeys(other.pImpl->sensors);
    return a < b;
}

bool WeatherStation::operator<=(const WeatherStation &other) const
{
    return !(*this > other);
}

bool WeatherStation::operator>(const WeatherStation &other) const
{
    return other < *this;
}

bool WeatherStation::operator>=(const WeatherStation &other) const
{
    return !(*this < other);
}

size_t WeatherStation::size() const
{
    return pImpl->sensors.size();
}

bool WeatherStation::empty() const
{
    return pImpl->sensors.empty();
}

std::string WeatherStation::toString() const
{
    static const size_t MAX_PREVIEW = 3;
    std::ostringstream oss;
    oss << pImpl->sensors.size() << ":";
    if (pImpl->sensors.empty())
        return oss.str();
    auto keys = sortedKeys(pImpl->sensors);
    size_t limit = keys.size() < MAX_PREVIEW ? keys.size() : MAX_PREVIEW;
    for (size_t i = 0; i < limit; ++i)
    {
        if (i > 0)
            oss << ",";
        oss << keys[i];
    }
    if (keys.size() > MAX_PREVIEW)
        oss << "...";
    return oss.str();
}

void WeatherStation::setStrategy(std::unique_ptr<AggregationStrategy> strategy)
{
    pImpl->strategy = std::move(strategy);
}

double WeatherStation::aggregate() const
{
    if (!pImpl->strategy)
        throw StrategyNotSet("WeatherStation::aggregate: strategy is not set");
    return pImpl->strategy->aggregate(snapshot());
}

size_t WeatherStation::countMatching(std::function<bool(const Sensor &)> predicate) const
{
    size_t count = 0;
    for (const auto &sensor : pImpl->sensors)
    {
        try
        {
            if (predicate(*sensor))
                ++count;
        }
        catch (const NotImplementedException &)
        {
        }
    }
    return count;
}

std::vector<double> WeatherStation::snapshot() const
{
    std::vector<double> values;
    values.reserve(pImpl->sensors.size());
    for (const auto &sensor : pImpl->sensors)
    {
        try
        {
            values.push_back(sensor->readValue());
        }
        catch (const NotImplementedException &)
        {
        }
    }
    return values;
}

WeatherStation::BidirectionalIterator WeatherStation::begin()
{
    return BidirectionalIterator(pImpl->sensors.begin());
}

WeatherStation::BidirectionalIterator WeatherStation::end()
{
    return BidirectionalIterator(pImpl->sensors.end());
}

WeatherStation::BidirectionalIterator::BidirectionalIterator()
{
}

WeatherStation::BidirectionalIterator::BidirectionalIterator(
    std::vector<std::unique_ptr<Sensor>>::iterator inner)
    : inner(inner)
{
}

WeatherStation::BidirectionalIterator::reference
WeatherStation::BidirectionalIterator::operator*() const
{
    return *inner;
}

WeatherStation::BidirectionalIterator::pointer
WeatherStation::BidirectionalIterator::operator->() const
{
    return inner.operator->();
}

WeatherStation::BidirectionalIterator &
WeatherStation::BidirectionalIterator::operator++()
{
    ++inner;
    return *this;
}

WeatherStation::BidirectionalIterator
WeatherStation::BidirectionalIterator::operator++(int)
{
    BidirectionalIterator copy = *this;
    ++inner;
    return copy;
}

WeatherStation::BidirectionalIterator &
WeatherStation::BidirectionalIterator::operator--()
{
    --inner;
    return *this;
}

WeatherStation::BidirectionalIterator
WeatherStation::BidirectionalIterator::operator--(int)
{
    BidirectionalIterator copy = *this;
    --inner;
    return copy;
}

bool WeatherStation::BidirectionalIterator::operator==(
    const BidirectionalIterator &other) const
{
    return inner == other.inner;
}

bool WeatherStation::BidirectionalIterator::operator!=(
    const BidirectionalIterator &other) const
{
    return inner != other.inner;
}

} // namespace Ip3
