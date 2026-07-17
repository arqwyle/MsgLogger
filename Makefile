CXX = g++

CXXFLAGS = -std=c++17 -Wall -Wextra -O2
CXXFLAGS_LIB = $(CXXFLAGS) -fPIC
CXXFLAGS_APP = $(CXXFLAGS)

LDFLAGS_SHARED = -shared
LDFLAGS_APP = -L. -lmsglogger -lpthread -Wl,-rpath=.

TARGET_LIB = libmsglogger.so
TARGET_APP = test

LIB_SRC = MsgLogger.cpp
APP_SRC = MsgLoggerTest.cpp LogService.cpp

LIB_OBJ = $(LIB_SRC:.cpp=.o)
APP_OBJ = $(APP_SRC:.cpp=.o)

all: lib app

lib: $(TARGET_LIB)

app: $(TARGET_APP)

$(TARGET_LIB): $(LIB_OBJ)
	$(CXX) $(LDFLAGS_SHARED) -o $@ $^

$(TARGET_APP): $(APP_OBJ) $(TARGET_LIB)
	$(CXX) $(CXXFLAGS_APP) -o $@ $(APP_OBJ) $(LDFLAGS_APP)

%.o: %.cpp
	$(CXX) $(CXXFLAGS_LIB) -c $< -o $@

clean:
	rm -f *.o $(TARGET_LIB) $(TARGET_APP)

.PHONY: all clean