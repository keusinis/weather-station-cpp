#include "exceptions.h"

namespace Ip3
{

NotImplementedException::NotImplementedException(const std::string &message)
    : std::runtime_error(message)
{
}

StrategyNotSet::StrategyNotSet(const std::string &message)
    : std::runtime_error(message)
{
}

WeatherStationException::WeatherStationException(const std::string &message)
    : std::runtime_error(message)
{
}

} // namespace Ip3
