CXX      = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -pedantic

MODULE_OBJS = exceptions.o sensor.o temperature_sensor.o humidity_sensor.o \
              aggregation_strategy.o weather_station.o

# (a) Build the module object files
module.o: $(MODULE_OBJS)

exceptions.o: exceptions.h exceptions.cpp
	$(CXX) $(CXXFLAGS) -c exceptions.cpp -o exceptions.o

sensor.o: sensor.h sensor.cpp
	$(CXX) $(CXXFLAGS) -c sensor.cpp -o sensor.o

temperature_sensor.o: sensor.h temperature_sensor.cpp
	$(CXX) $(CXXFLAGS) -c temperature_sensor.cpp -o temperature_sensor.o

humidity_sensor.o: sensor.h humidity_sensor.cpp
	$(CXX) $(CXXFLAGS) -c humidity_sensor.cpp -o humidity_sensor.o

aggregation_strategy.o: aggregation_strategy.h exceptions.h aggregation_strategy.cpp
	$(CXX) $(CXXFLAGS) -c aggregation_strategy.cpp -o aggregation_strategy.o

weather_station.o: weather_station.h sensor.h aggregation_strategy.h exceptions.h weather_station.cpp
	$(CXX) $(CXXFLAGS) -c weather_station.cpp -o weather_station.o

# (b) Build the demo executable
demo.o: $(MODULE_OBJS) demo.cpp
	$(CXX) $(CXXFLAGS) demo.cpp $(MODULE_OBJS) -o demo.o

# (c) Run the demo
demo: demo.o
	./demo.o

# (d) Build the test executable
test.o: $(MODULE_OBJS) test.cpp
	$(CXX) $(CXXFLAGS) test.cpp $(MODULE_OBJS) -o test.o

# (e) Run the tests (writes to log.txt)
test: test.o
	./test.o

# (f) Clean all generated artefacts
clean:
	rm -f *.o log.txt

# (g) Rebuild everything from scratch
rebuild: clean demo.o test.o
