CC = gcc
CFLAGS = -Wall -Wextra -I./inc -O2
LDFLAGS = 

EXE = riichi

SRC_DIR = ./src
INC_DIR = ./inc
BUILD_DIR = ./build

SRCS = $(wildcard $(SRC_DIR)/*.c)
OBJS = $(patsubst $(SRC_DIR)/%.c,$(BUILD_DIR)/%.o,$(SRCS))

all: $(EXE)
$(EXE): $(OBJS)
	$(CC) $(OBJS) -o $(EXE) $(LDFLAGS)

$(BUILD_DIR)/%.o: $(SRC_DIR)/%.c | $(BUILD_DIR)
	$(CC) $(CFLAGS) -c $< -o $@

$(BUILD_DIR):
	mkdir -p $(BUILD_DIR)

.PHONY: all clean

clean:
	rm -rf $(BUILD_DIR) $(EXE)
