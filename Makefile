CXX ?= g++
CXXFLAGS ?= -std=c++17 -O2 -Wall -Wextra -Wpedantic
CORE = core/Person.cpp core/StudentIO.cpp core/Benchmark.cpp core/GuiCore.cpp
HEADERS = core/Person.h core/StudentIO.h core/Benchmark.h core/GuiCore.h
student_grades: core/main.cpp $(CORE) $(HEADERS)
	$(CXX) $(CXXFLAGS) core/main.cpp $(CORE) -o $@
student_grades_tests: tests/test_core.cpp $(CORE) $(HEADERS)
	$(CXX) $(CXXFLAGS) tests/test_core.cpp $(CORE) -o $@
gui_core_tests: tests/test_gui_core.cpp $(CORE) $(HEADERS)
	$(CXX) $(CXXFLAGS) tests/test_gui_core.cpp $(CORE) -o $@
.PHONY: test clean
test: student_grades_tests gui_core_tests
	./student_grades_tests
	./gui_core_tests
clean:
	rm -f student_grades student_grades_tests gui_core_tests
