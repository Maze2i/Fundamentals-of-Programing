CC = g++
BUILD = build
SRC = src
IO = inout
Z = zadN
CFLAGS = -Wall -Wextra -Wshadow -g -pedantic -fsanitize=address,undefined -O0
LDFLAGS = -fsanitize=address,undefined
LDLIBS = -lm
BIN = $(BUILD)/$(Z)
IN = $(IO)/$(Z).in
OUT = $(IO)/$(Z).out

$(BUILD)/%: $(BUILD)/%.o
	$(CC) $(LDFLAGS) $< -o $@ $(LDLIBS)
$(BUILD)/%.o: $(SRC)/%.cpp
	$(CC) $(CFLAGS) -c $< -o $@ 
clean:
	rm -rf $(BUILD)/*
debug: $(BIN)
	touch $(IN)
	touch $(OUT)
	./$(BIN) < $(IN) > $(OUT)
.PHONY: clean debug