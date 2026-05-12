#include "aggregation_strategy.h"
#include "exceptions.h"
#include "sensor.h"
#include "weather_station.h"

#include <algorithm>
#include <cassert>
#include <iostream>
#include <memory>
#include <utility>

static void section(const std::string &title)
{
    std::cout << "\n--- " << title << " ---\n";
}

struct TypeIs
{
    std::string wanted;

    explicit TypeIs(const std::string &wanted)
        : wanted(wanted)
    {
    }

    bool operator()(const Ip3::Sensor &sensor) const
    {
        return sensor.getType() == wanted;
    }
};

int main()
{
    try
    {
        std::cout << "Starting demo...\n";

        section("1. Construction and CRUD");

        Ip3::WeatherStation station;
        station += std::unique_ptr<Ip3::Sensor>(
            new Ip3::TemperatureSensor("T1", "roof",   22.5));
        station += std::unique_ptr<Ip3::Sensor>(
            new Ip3::TemperatureSensor("T2", "garden", 27.0));
        station += std::unique_ptr<Ip3::Sensor>(
            new Ip3::HumiditySensor("H1", "roof",      55.0));
        station += std::unique_ptr<Ip3::Sensor>(
            new Ip3::HumiditySensor("H2", "cellar",    78.0));

        std::cout << "  station: " << station.toString() << "\n";

        station %= {"T2", std::unique_ptr<Ip3::Sensor>(
            new Ip3::TemperatureSensor("T2", "garden", 30.0))};
        std::cout << "  after update T2 -> 30.0: " << station.get("T2").readValue() << "\n";

        section("2. Polymorphism (virtual readValue)");

        double total = 0.0;
        // polymorphism
        for (auto it = station.begin(); it != station.end(); ++it)
            total += (*it)->readValue();
        std::cout << "  sum of readings: " << total << "\n";

        section("3. dynamic_cast to access a child-only method");

        for (auto it = station.begin(); it != station.end(); ++it)
        {
            Ip3::Sensor *base = (*it).get();
            Ip3::TemperatureSensor *temp =
                dynamic_cast<Ip3::TemperatureSensor *>(base);
            if (temp)
            {
                std::cout << "  " << temp->getId()
                          << " = " << temp->toFahrenheit() << " F\n";
            }
        }

        section("4. Iterator + <algorithm>");

        // iterator
        std::for_each(station.begin(), station.end(),
            [](const std::unique_ptr<Ip3::Sensor> &sensor)
            {
                std::cout << "  visiting " << sensor->getId() << "\n";
            });

        section("5. Deep copy (Prototype-based)");

        // deep copy
        Ip3::WeatherStation backup = station;
        station -= "H2";
        std::cout << "  station after -= H2: " << station.toString() << "\n";
        std::cout << "  backup still holds H2: "
                  << (backup.get("H2").readValue()) << "\n";

        section("6. Strategy");

        // strategy
        station.setStrategy(std::unique_ptr<Ip3::AggregationStrategy>(
            new Ip3::AverageAggregation()));
        std::cout << "  average reading: " << station.aggregate() << "\n";

        station.setStrategy(std::unique_ptr<Ip3::AggregationStrategy>(
            new Ip3::PeakAggregation()));
        std::cout << "  peak reading:    " << station.aggregate() << "\n";

        section("7. Callback");

        // callback
        size_t hotCount = station.countMatching(
            [](const Ip3::Sensor &sensor) { return sensor.readValue() > 25.0; });
        std::cout << "  sensors reading above 25.0: " << hotCount << "\n";

        size_t humidityCount = station.countMatching(TypeIs("humidity"));
        std::cout << "  humidity sensors:           " << humidityCount << "\n";

        section("8. Strategy not set throws");

        try
        {
            Ip3::WeatherStation fresh;
            fresh.aggregate();
        }
        catch (const Ip3::StrategyNotSet &e)
        {
            std::cout << "  caught StrategyNotSet: " << e.what() << "\n";
        }

        section("9. Comparisons");

        Ip3::WeatherStation a;
        a += std::unique_ptr<Ip3::Sensor>(
            new Ip3::TemperatureSensor("X1", "a", 1.0));
        Ip3::WeatherStation b;
        b += std::unique_ptr<Ip3::Sensor>(
            new Ip3::TemperatureSensor("X1", "a", 99.0));
        std::cout << "  a == b (compared by id+type): "
                  << (a == b ? "true" : "false") << "\n";
        Ip3::WeatherStation c;
        c += std::unique_ptr<Ip3::Sensor>(
            new Ip3::TemperatureSensor("Z9", "a", 1.0));
        std::cout << "  a <  c (lexicographic ids):   "
                  << (a < c ? "true" : "false") << "\n";

        std::cout << "\nEnd of Demo.\n";
    }
    catch (const std::exception &e)
    {
        std::cerr << "[FATAL] Unexpected exception: " << e.what() << "\n";
        return 1;
    }
    catch (...)
    {
        std::cerr << "[FATAL] Unknown exception — demo aborted.\n";
        return 1;
    }

    assert(Ip3::WeatherStation::getObjectCount() == 0);
    return 0;
}
