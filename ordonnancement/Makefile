CXX ?= g++
CPPFLAGS ?= -I.
CXXFLAGS ?= -std=c++11 -Wall -Wextra -Wpedantic

ifeq ($(OS),Windows_NT)
EXEEXT := .exe
RUN_PREFIX := ./
CLEAN_COMMAND := cmd /C "del /Q *.o *.exe 2>NUL"
else
EXEEXT :=
RUN_PREFIX := ./
CLEAN_COMMAND := rm -f *.o prog scheduler_tests
endif

TARGET := prog$(EXEEXT)
TEST_TARGET := scheduler_tests$(EXEEXT)
CORE_OBJECTS := Processus.o Scheduler.o

.PHONY: all clean test

all: $(TARGET)

$(TARGET): main.o $(CORE_OBJECTS)
	$(CXX) $(CXXFLAGS) $^ -o $@

main.o: main.cpp Processus.h Scheduler.h
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) -c $< -o $@

Processus.o: Processus.cpp Processus.h
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) -c $< -o $@

Scheduler.o: Scheduler.cpp Scheduler.h Processus.h
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) -c $< -o $@

$(TEST_TARGET): ../tests/scheduler_tests.cpp $(CORE_OBJECTS)
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) $^ -o $@

test: $(TEST_TARGET)
	$(RUN_PREFIX)$(TEST_TARGET)

clean:
	-$(CLEAN_COMMAND)
