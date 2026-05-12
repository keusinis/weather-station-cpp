#include "sensor.h"

#include <cmath>

namespace Ip3
{

HumiditySensor::HumiditySensor(const std::string &id,
                               const std::string &location,
                               double reading)
    : Sensor(id, location), reading(reading)
{
}

HumiditySensor::HumiditySensor(const HumiditySensor &other)
    : Sensor(other), reading(other.reading)
{
}

HumiditySensor::~HumiditySensor()
{
}

std::unique_ptr<Sensor> HumiditySensor::clone() const
{
    return std::unique_ptr<Sensor>(new HumiditySensor(*this));
}

double HumiditySensor::readValue() const
{
    if (reading < 0.0)
        return 0.0;
    if (reading > 100.0)
        return 100.0;
    return reading;
}

std::string HumiditySensor::getType() const
{
    return "humidity";
}

double HumiditySensor::computeDewPoint(double temperatureCelsius) const
{
    static const double a = 17.27;
    static const double b = 237.7;
    double rh = readValue() / 100.0;
    double alpha = (a * temperatureCelsius) / (b + temperatureCelsius) + std::log(rh);
    return (b * alpha) / (a - alpha);
}

} // namespace Ip3
