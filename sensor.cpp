#include "sensor.h"

#include <sstream>

namespace Ip3
{

Sensor::Sensor(const std::string &id, const std::string &location)
    : id(id), location(location)
{
}

Sensor::Sensor(const Sensor &other)
    : id(other.id), location(other.location)
{
}

Sensor::~Sensor()
{
}

void Sensor::calibrate(double)
{
}

std::string Sensor::getId() const
{
    return id;
}

std::string Sensor::getLocation() const
{
    return location;
}

std::string Sensor::toString() const
{
    std::ostringstream oss;
    oss << getType() << " " << id << " " << location;
    return oss.str();
}

} // namespace Ip3
