# Echoes of the Fallen
#   make        build the game (./EchoesOfTheFallen)
#   make run    build and play
#   make test   build and run the unit tests (fetches googletest on first use)
#   make clean  remove build output

CXX      ?= g++
CXXFLAGS ?= -std=c++17 -Wall -Wextra -O2
CPPFLAGS += -Iheader -MMD -MP

BUILD    := build
GAME     := EchoesOfTheFallen
TESTBIN  := $(BUILD)/runAllTests

SRCS     := $(wildcard src/*.cpp src/subclass/*.cpp)
LIB_SRCS := $(filter-out src/Main.cpp,$(SRCS))
TEST_SRCS:= $(wildcard test/*.cpp)

OBJ       = $(patsubst %.cpp,$(BUILD)/%.o,$(1))
GAME_OBJS := $(call OBJ,$(SRCS))
LIB_OBJS  := $(call OBJ,$(LIB_SRCS))
TEST_OBJS := $(call OBJ,$(TEST_SRCS))

GTEST_DIR  := test/googletest
GTEST_INC  := -I$(GTEST_DIR)/googletest/include -I$(GTEST_DIR)/googlemock/include
GTEST_OBJS := $(BUILD)/gtest/gtest-all.o $(BUILD)/gtest/gtest_main.o $(BUILD)/gtest/gmock-all.o
GTEST_STAMP:= $(GTEST_DIR)/googletest/include/gtest/gtest.h

.PHONY: all run test clean

all: $(GAME)

$(GAME): $(GAME_OBJS)
	$(CXX) $(CXXFLAGS) $^ -o $@

run: $(GAME)
	./$(GAME)

$(BUILD)/%.o: %.cpp
	@mkdir -p $(dir $@)
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) -c $< -o $@

# ---- tests ----

test: $(TESTBIN)
	./$(TESTBIN)

$(TESTBIN): $(TEST_OBJS) $(LIB_OBJS) $(GTEST_OBJS)
	$(CXX) $(CXXFLAGS) $^ -o $@ -pthread

$(TEST_OBJS): CPPFLAGS += $(GTEST_INC)
$(TEST_OBJS): | $(GTEST_STAMP)

$(GTEST_STAMP):
	git submodule update --init $(GTEST_DIR)

$(BUILD)/gtest/gtest-all.o: $(GTEST_STAMP)
	@mkdir -p $(dir $@)
	$(CXX) $(CXXFLAGS) $(GTEST_INC) -I$(GTEST_DIR)/googletest -c $(GTEST_DIR)/googletest/src/gtest-all.cc -o $@
$(BUILD)/gtest/gtest_main.o: $(GTEST_STAMP)
	@mkdir -p $(dir $@)
	$(CXX) $(CXXFLAGS) $(GTEST_INC) -c $(GTEST_DIR)/googletest/src/gtest_main.cc -o $@
$(BUILD)/gtest/gmock-all.o: $(GTEST_STAMP)
	@mkdir -p $(dir $@)
	$(CXX) $(CXXFLAGS) $(GTEST_INC) -I$(GTEST_DIR)/googletest -I$(GTEST_DIR)/googlemock -c $(GTEST_DIR)/googlemock/src/gmock-all.cc -o $@

clean:
	rm -rf $(BUILD) $(GAME)

-include $(GAME_OBJS:.o=.d) $(TEST_OBJS:.o=.d)
