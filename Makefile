CXX = g++
CXXFLAGS = -Wall -std=c++17 -Iinclude
LDFLAGS = 

SRC_DIR = src
INC_DIR = include
BUILD_DIR = build

SERVER_SRC = $(SRC_DIR)/server.cpp $(SRC_DIR)/tcp_socket.cpp
CLIENT_SRC = $(SRC_DIR)/client.cpp $(SRC_DIR)/tcp_socket.cpp
COMMON_HEADERS = $(INC_DIR)/common.hpp $(INC_DIR)/tcp_socket.hpp

SERVER_OBJ = $(BUILD_DIR)/server.o $(BUILD_DIR)/tcp_socket.o
CLIENT_OBJ = $(BUILD_DIR)/client.o $(BUILD_DIR)/tcp_socket.o

SERVER_EXE = $(BUILD_DIR)/server.exe
CLIENT_EXE = $(BUILD_DIR)/client.exe

all: $(BUILD_DIR) $(SERVER_EXE) $(CLIENT_EXE)

$(BUILD_DIR):
	mkdir -p $(BUILD_DIR)

$(SERVER_EXE): $(SERVER_OBJ)
	$(CXX) $(SERVER_OBJ) -o $(SERVER_EXE) $(LDFLAGS)

$(CLIENT_EXE): $(CLIENT_OBJ)
	$(CXX) $(CLIENT_OBJ) -o $(CLIENT_EXE) $(LDFLAGS)

$(BUILD_DIR)/server.o: $(SRC_DIR)/server.cpp $(COMMON_HEADERS)
	$(CXX) $(CXXFLAGS) -c $(SRC_DIR)/server.cpp -o $(BUILD_DIR)/server.o

$(BUILD_DIR)/client.o: $(SRC_DIR)/client.cpp $(COMMON_HEADERS)
	$(CXX) $(CXXFLAGS) -c $(SRC_DIR)/client.cpp -o $(BUILD_DIR)/client.o

$(BUILD_DIR)/tcp_socket.o: $(SRC_DIR)/tcp_socket.cpp $(COMMON_HEADERS)
	$(CXX) $(CXXFLAGS) -c $(SRC_DIR)/tcp_socket.cpp -o $(BUILD_DIR)/tcp_socket.o

clean:
	rm -rf $(BUILD_DIR)

run-server: $(SERVER_EXE)
	$(SERVER_EXE)

run-client: $(CLIENT_EXE)
	$(CLIENT_EXE) $(SERVER_IP) $(SERVER_PORT)

.PHONY: all clean run-server run-client