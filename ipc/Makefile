CXX := g++
CXXFLAGS := -std=c++11 -Wall -Wextra -Iinclude
LDLIBS := -lrt -pthread

SRC := src/Message_queue.cpp src/Shared_mem.cpp src/Smpr.cpp src/IPC_cif.cpp
OBJ := $(SRC:.cpp=.o)
LIB := libipc.a
TESTS := test_send test_recv test_shm_sender test_shm_receiver

.PHONY: all clean

all: $(LIB) $(TESTS)

$(LIB): $(OBJ)
	ar rcs $@ $^

%.o: %.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

test_send: test/test_send.cpp $(LIB)
	$(CXX) $(CXXFLAGS) -o $@ $< $(LIB) $(LDLIBS)

test_recv: test/test_recv.cpp $(LIB)
	$(CXX) $(CXXFLAGS) -o $@ $< $(LIB) $(LDLIBS)

test_shm_sender: test/test_shm_sender.cpp $(LIB)
	$(CXX) $(CXXFLAGS) -o $@ $< $(LIB) $(LDLIBS)

test_shm_receiver: test/test_shm_receiver.cpp $(LIB)
	$(CXX) $(CXXFLAGS) -o $@ $< $(LIB) $(LDLIBS)

clean:
	rm -f $(OBJ) $(LIB) $(TESTS)
