/**
 * @brief Custom exceptions for the WeatherStation project
 * @author Rytis Tauras
 *
 * Three exception types used across the module:
 *   - NotImplementedException: thrown by sensors which cannot answer readValue()
 *   - StrategyNotSet:          thrown by the container when aggregate() is called
 *                              before a strategy has been configured
 *   - WeatherStationException: thrown by the container on invalid CRUD operations
 *                              (duplicate id, missing id, etc.)
 *
 * Implementation developed with assistance from AI tools (Claude Opus 4.7).
 *
 * Namespace: Ip3
 */

#ifndef EXCEPTIONS_H
#define EXCEPTIONS_H

#include <stdexcept>
#include <string>

namespace Ip3
{

    class NotImplementedException : public std::runtime_error
    {
    public:
        explicit NotImplementedException(const std::string &message);
    };

    class StrategyNotSet : public std::runtime_error
    {
    public:
        explicit StrategyNotSet(const std::string &message);
    };

    class WeatherStationException : public std::runtime_error
    {
    public:
        explicit WeatherStationException(const std::string &message);
    };

} // namespace Ip3

#endif
