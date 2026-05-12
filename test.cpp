#include "aggregation_strategy.h"
#include "exceptions.h"
#include "sensor.h"
#include "weather_station.h"

#include <cassert>
#include <fstream>
#include <iostream>
#include <memory>
#include <string>
#include <utility>

class Logger
{
public:
    explicit Logger(const std::string &filename)
        : file(filename)
    {
    }

    template <typename T>
    Logger &operator<<(const T &value)
    {
        std::cout << value;
        file << value;
        return *this;
    }

    Logger &operator<<(std::ostream &(*manip)(std::ostream &))
    {
        manip(std::cout);
        manip(file);
        return *this;
    }

private:
    std::ofstream file;
};

static int passed = 0;
static int failed = 0;

static void report(Logger &log, const std::string &name, bool condition,
                   const std::string &detail)
{
    std::string verdict = condition ? "PASS" : "FAIL";
    log << "  [" << verdict << "] " << name << "\n";
    log << "         " << detail << "\n\n";
    if (condition)
        ++passed;
    else
        ++failed;
}

static std::unique_ptr<Ip3::Sensor> makeTemp(const std::string &id, double reading)
{
    return std::unique_ptr<Ip3::Sensor>(
        new Ip3::TemperatureSensor(id, "loc", reading));
}

static std::unique_ptr<Ip3::Sensor> makeHumidity(const std::string &id, double reading)
{
    return std::unique_ptr<Ip3::Sensor>(
        new Ip3::HumiditySensor(id, "loc", reading));
}

static std::unique_ptr<Ip3::Sensor> makeWind(const std::string &id,
                                             double speed,
                                             double direction)
{
    return std::unique_ptr<Ip3::Sensor>(
        new Ip3::WindSensor(id, "loc", speed, direction));
}

static void runTests(Logger &log)
{
    log << "Starting tests...\n\n";

    {
        Ip3::WeatherStation s;
        report(log, "T01  Default construction",
               s.empty() && s.size() == 0,
               "empty()=true, size()=0");
    }

    {
        Ip3::WeatherStation s;
        s += makeTemp("T1", 20.0);
        report(log, "T02  operator+= single sensor",
               s.size() == 1 && s.get("T1").readValue() == 20.0,
               "size=1, T1.readValue()=20.0");
    }

    {
        Ip3::WeatherStation s;
        s += makeTemp("T1", 1.0);
        s += makeHumidity("H1", 50.0);
        s -= "T1";
        report(log, "T03  operator-= removes by id",
               s.size() == 1,
               "after removing T1, size=1");
    }

    {
        Ip3::WeatherStation s;
        s += makeTemp("T1", 1.0);
        s %= {"T1", makeTemp("T1", 99.0)};
        report(log, "T04  operator%= updates value",
               s.get("T1").readValue() == 99.0,
               "T1.readValue()=99.0 after update");
    }

    {
        Ip3::WeatherStation s;
        bool caught = false;
        try
        {
            s -= "ghost";
        }
        catch (const Ip3::WeatherStationException &)
        {
            caught = true;
        }
        report(log, "T05  -= on missing id throws",
               caught,
               "WeatherStationException thrown");
    }

    {
        Ip3::WeatherStation s;
        s += makeTemp("T1", 1.0);
        bool caught = false;
        try
        {
            s += makeTemp("T1", 2.0);
        }
        catch (const Ip3::WeatherStationException &)
        {
            caught = true;
        }
        report(log, "T06  += on duplicate id throws",
               caught,
               "WeatherStationException thrown");
    }

    {
        Ip3::WeatherStation original;
        original += makeTemp("T1", 1.0);
        original += makeHumidity("H1", 50.0);
        Ip3::WeatherStation copy(original);
        original += makeTemp("T2", 2.0);
        report(log, "T07  Copy constructor deep copy",
               copy.size() == 2 && original.size() == 3,
               "copy unchanged after original was modified");
    }

    {
        Ip3::WeatherStation src;
        src += makeTemp("T1", 1.0);
        Ip3::WeatherStation dst;
        dst = src;
        src += makeTemp("T2", 2.0);
        report(log, "T08  Copy assignment deep copy",
               dst.size() == 1 && src.size() == 2,
               "dst unchanged after src was modified");
    }

    {
        Ip3::WeatherStation s;
        s += makeTemp("T1", 10.0);
        s += makeTemp("T2", 20.0);
        s += makeTemp("T3", 30.0);
        s.setStrategy(std::unique_ptr<Ip3::AggregationStrategy>(
            new Ip3::AverageAggregation()));
        report(log, "T09  Strategy: average",
               s.aggregate() == 20.0,
               "average of 10,20,30 = 20");
    }

    {
        Ip3::WeatherStation s;
        s += makeTemp("T1", 10.0);
        s += makeTemp("T2", 30.0);
        s.setStrategy(std::unique_ptr<Ip3::AggregationStrategy>(
            new Ip3::PeakAggregation()));
        report(log, "T10  Strategy: peak",
               s.aggregate() == 30.0,
               "peak of 10,30 = 30");
    }

    {
        Ip3::WeatherStation s;
        s += makeTemp("T1", 10.0);
        s += makeTemp("T2", 30.0);
        s.setStrategy(std::unique_ptr<Ip3::AggregationStrategy>(
            new Ip3::MinAggregation()));
        report(log, "T11  Strategy: min",
               s.aggregate() == 10.0,
               "min of 10,30 = 10");
    }

    {
        Ip3::WeatherStation s;
        s += makeTemp("T1", 10.0);
        bool caught = false;
        try
        {
            s.aggregate();
        }
        catch (const Ip3::StrategyNotSet &)
        {
            caught = true;
        }
        report(log, "T12  aggregate() throws StrategyNotSet",
               caught,
               "StrategyNotSet thrown when no strategy was configured");
    }

    {
        Ip3::WeatherStation s;
        s += makeTemp("T1", 10.0);
        s += makeTemp("T2", 30.0);
        s += makeHumidity("H1", 50.0);
        size_t hot = s.countMatching(
            [](const Ip3::Sensor &sensor) { return sensor.readValue() > 20.0; });
        size_t humidity = s.countMatching(
            [](const Ip3::Sensor &sensor) { return sensor.getType() == "humidity"; });
        report(log, "T13  countMatching with two callbacks",
               hot == 2 && humidity == 1,
               "hot=2 (T2 and H1), humidity=1 (H1)");
    }

    {
        Ip3::WeatherStation s;
        s += makeTemp("T1", 10.0);
        s += makeTemp("T2", 20.0);
        size_t walked = 0;
        for (auto it = s.begin(); it != s.end(); ++it)
            ++walked;
        report(log, "T14  Iterator forward walk",
               walked == 2,
               "walked through 2 sensors");
    }

    {
        Ip3::WeatherStation s;
        s += makeTemp("T1", 10.0);
        s += makeTemp("T2", 20.0);
        auto it = s.end();
        --it;
        bool last = (*it)->getId() == "T2";
        --it;
        bool first = (*it)->getId() == "T1";
        report(log, "T15  Iterator backward walk",
               last && first,
               "--end() gives T2, then T1");
    }

    {
        Ip3::HumiditySensor h("H1", "loc", 150.0);
        Ip3::HumiditySensor h2("H2", "loc", -10.0);
        report(log, "T16  HumiditySensor clamps reading",
               h.readValue() == 100.0 && h2.readValue() == 0.0,
               "150 -> 100, -10 -> 0");
    }

    {
        Ip3::TemperatureSensor t("T1", "loc", 0.0);
        bool zeroF = t.toFahrenheit() == 32.0;
        t.calibrate(10.0);
        bool calibratedF = t.toFahrenheit() == 50.0;
        report(log, "T17  TemperatureSensor calibrate + Fahrenheit",
               zeroF && calibratedF,
               "0C=32F, calibrated to 10C => 50F");
    }

    {
        Ip3::TemperatureSensor t("T1", "loc", 25.0);
        auto copy = t.clone();
        Ip3::Sensor *base = copy.get();
        bool tempType  = base->getType() == "temperature";
        bool tempValue = base->readValue() == 25.0;
        Ip3::TemperatureSensor *down =
            dynamic_cast<Ip3::TemperatureSensor *>(base);
        report(log, "T18  Prototype clone + dynamic_cast",
               tempType && tempValue && down != nullptr,
               "cloned object reports temperature/25.0 and casts back");
    }

    {
        Ip3::WeatherStation a, b, c;
        a += makeTemp("T1", 1.0);
        b += makeTemp("T1", 1.0);
        c += makeTemp("T2", 1.0);
        bool eqOk  = (a != c) == !(a == c);
        bool ltOk  = (a < c)  == !(a >= c);
        bool leqOk = (a <= c) == !(a > c);
        bool gtOk  = (c > a)  == (a < c);
        report(log, "T19  Comparison alignment",
               eqOk && ltOk && leqOk && gtOk,
               "!= == !(==), < == !(>=), <= == !(>), >a==a<");
        report(log, "T20  Comparison equality by id+type",
               a == b,
               "same ids/types compare equal even with different readings");
    }

    {
        Ip3::WeatherStation s;
        s += makeTemp("T1", 10.0);
        std::string text = s.toString();
        report(log, "T21  toString format",
               text.find("1:") != std::string::npos &&
               text.find("T1|temperature") != std::string::npos,
               "toString()=\"" + text + "\"");
    }

    {
        Ip3::WindSensor w("W1", "rooftop", 5.3, 180.0);
        bool caught = false;
        try
        {
            w.readValue();
        }
        catch (const Ip3::NotImplementedException &)
        {
            caught = true;
        }
        report(log, "T22  WindSensor::readValue throws NotImplementedException",
               caught,
               "wind cannot be reduced to a single double");
    }

    {
        Ip3::WindSensor w("W1", "rooftop", 5.3, 180.0);
        bool speed = w.getSpeed() == 5.3;
        bool dir   = w.getDirection() == 180.0;
        bool type  = w.getType() == "wind";
        report(log, "T23  WindSensor accessors",
               speed && dir && type,
               "getSpeed()=5.3, getDirection()=180, getType()=wind");
    }

    {
        Ip3::WindSensor w("W1", "rooftop", 5.3, 180.0);
        std::unique_ptr<Ip3::Sensor> copy = w.clone();
        Ip3::WindSensor *down = dynamic_cast<Ip3::WindSensor *>(copy.get());
        report(log, "T24  WindSensor Prototype clone",
               down != nullptr &&
                   down->getSpeed() == 5.3 &&
                   down->getDirection() == 180.0,
               "cloned WindSensor preserves both dimensions");
    }

    {
        Ip3::WeatherStation s;
        s += makeTemp("T1", 10.0);
        s += makeWind("W1", 7.0, 90.0);
        s += makeHumidity("H1", 40.0);
        s.setStrategy(std::unique_ptr<Ip3::AggregationStrategy>(
            new Ip3::AverageAggregation()));
        double avg = s.aggregate();
        report(log, "T25  Container skips WindSensor in snapshot",
               avg == 25.0,
               "average of 10 and 40 (wind skipped) = 25");
    }

    {
        Ip3::WeatherStation s;
        s += makeWind("W1", 1.0, 1.0);
        Ip3::WeatherStation copy = s;
        s -= "W1";
        bool stillThere = copy.get("W1").getType() == "wind";
        report(log, "T26  Deep copy works for WindSensor too",
               stillThere && s.empty(),
               "after removing from original, copy still owns its WindSensor");
    }

    {
        Ip3::WeatherStation s;
        s += makeTemp("T1", 10.0);
        s += makeWind("W1", 7.0, 90.0);
        s += makeTemp("T2", 30.0);
        size_t hot = s.countMatching(
            [](const Ip3::Sensor &sensor) { return sensor.readValue() > 20.0; });
        report(log, "T27  countMatching skips WindSensor (NIE-throwing predicate)",
               hot == 1,
               "T2 matches; WindSensor throws and is treated as no-match");
    }

    log << "Results: " << passed << " passed, " << failed << " failed\n";
}

int main()
{
    try
    {
        Logger log("log.txt");
        runTests(log);
    }
    catch (const std::exception &e)
    {
        std::cerr << "[FATAL] " << e.what() << "\n";
        return 1;
    }
    catch (...)
    {
        std::cerr << "[FATAL] Unknown exception in test runner.\n";
        return 1;
    }

    assert(Ip3::WeatherStation::getObjectCount() == 0);
    return (failed == 0) ? 0 : 1;
}
