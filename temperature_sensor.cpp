#include "sensor.h"

namespace Ip3
{

TemperatureSensor::TemperatureSensor(const std::string &id,
                                     const std::string &location,
                                     double reading)
    : Sensor(id, location), reading(reading), calibrationOffset(0.0)
{
}

TemperatureSensor::TemperatureSensor(const TemperatureSensor &other)
    : Sensor(other), reading(other.reading), calibrationOffset(other.calibrationOffset)
{
}

TemperatureSensor::~TemperatureSensor()
{
}

std::unique_ptr<Sensor> TemperatureSensor::clone() const
{
    return std::unique_ptr<Sensor>(new TemperatureSensor(*this));
}

double TemperatureSensor::readValue() const
{
    return reading + calibrationOffset;
}

void TemperatureSensor::calibrate(double reference)
{
    calibrationOffset = reference - reading;
}

std::string TemperatureSensor::getType() const
{
    return "temperature";
}

double TemperatureSensor::toFahrenheit() const
{
    return readValue() * 9.0 / 5.0 + 32.0;
}

} // namespace Ip3
