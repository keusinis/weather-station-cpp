/**
 * @brief Sensor class hierarchy for the WeatherStation project
 * @author Rytis Tauras
 *
 * A polymorphic hierarchy describing weather sensors. Every sensor has an id
 * (unique inside a station) and a location. The polymorphism target is
 * readValue() which returns a single double; some
 * sensor types (such as the wind sensor) cannot reduce their measurement to a
 * single value and must throw NotImplementedException instead.
 *
 * Polymorphic copying is provided through clone() (Prototype pattern). The
 * copy assignment operator is deleted to prevent slicing; the copy constructor
 * is protected so that only derived classes can chain it from their own copy
 * constructors. External code must use clone() instead.
 *
 * Classes:
 *   - Sensor             abstract base
 *   - TemperatureSensor  reading + calibration offset, returns calibrated °C
 *   - HumiditySensor     reading clamped to [0, 100], returns relative humidity
 *
 * A third class WindSensor is required to complete the hierarchy. Its
 * declaration is intentionally NOT present here and its implementation is
 * NOT provided. See missing.txt for the description of how WindSensor must
 * be designed and implemented; test.cpp uses it and will not compile until
 * a colleague adds its declaration here and provides wind_sensor.cpp.
 *
 * Implementation developed with assistance from AI tools (Claude Opus 4.7).
 *
 * Namespace: Ip3
 */

#ifndef SENSOR_H
#define SENSOR_H

#include <memory>
#include <string>

namespace Ip3
{

    class Sensor
    {
    private:
        std::string id;
        std::string location;

    public:
        Sensor(const std::string &id, const std::string &location);
        Sensor &operator=(const Sensor &other) = delete;
        virtual ~Sensor();

        virtual std::unique_ptr<Sensor> clone() const = 0;

        virtual double readValue() const = 0;
        virtual void calibrate(double reference);
        virtual std::string getType() const = 0;

        std::string getId() const;
        std::string getLocation() const;

        std::string toString() const;

    protected:
        Sensor(const Sensor &other);
    };

    class TemperatureSensor : public Sensor
    {
    private:
        double reading;
        double calibrationOffset;

    public:
        TemperatureSensor(const std::string &id,
                          const std::string &location,
                          double reading);
        TemperatureSensor(const TemperatureSensor &other);
        TemperatureSensor &operator=(const TemperatureSensor &other) = delete;
        ~TemperatureSensor() override;

        std::unique_ptr<Sensor> clone() const override;

        double readValue() const override;
        void calibrate(double reference) override;
        std::string getType() const override;

        double toFahrenheit() const;
    };

    class HumiditySensor : public Sensor
    {
    private:
        double reading;

    public:
        HumiditySensor(const std::string &id,
                       const std::string &location,
                       double reading);
        HumiditySensor(const HumiditySensor &other);
        HumiditySensor &operator=(const HumiditySensor &other) = delete;
        ~HumiditySensor() override;

        std::unique_ptr<Sensor> clone() const override;

        double readValue() const override;
        std::string getType() const override;

        double computeDewPoint(double temperatureCelsius) const;
    };

} // namespace Ip3

#endif
