CC = gcc
CFLAGS = -std=c11 -Wall -Wextra -Wpedantic -O2
SRC_DIR = src
OBJ_DIR = build
BIN = chama_gestao

SRCS = $(wildcard $(SRC_DIR)/*.c)
OBJS = $(patsubst $(SRC_DIR)/%.c,$(OBJ_DIR)/%.o,$(SRCS))

.PHONY: all clean run

all: $(BIN)

$(BIN): $(OBJS)
	$(CC) $(CFLAGS) -o $@ $^

$(OBJ_DIR)/%.o: $(SRC_DIR)/%.c | $(OBJ_DIR)
	$(CC) $(CFLAGS) -c -o $@ $<

$(OBJ_DIR):
ifeq ($(OS),Windows_NT)
	if not exist $(OBJ_DIR) mkdir $(OBJ_DIR)
else
	mkdir -p $(OBJ_DIR)
endif

run: $(BIN)
	./$(BIN)

clean:
ifeq ($(OS),Windows_NT)
	if exist $(OBJ_DIR) rmdir /s /q $(OBJ_DIR)
	if exist $(BIN) del /q $(BIN)
	if exist $(BIN).exe del /q $(BIN).exe
else
	rm -rf $(OBJ_DIR) $(BIN) $(BIN).exe
endif
