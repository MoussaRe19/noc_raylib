CC      ?= gcc
CFLAGS  := -Wall -Wextra -std=c99 -O2 -D_GNU_SOURCE -I.
LDFLAGS := -lraylib -lm -lGL -lpthread -ldl -lrt -lX11

APP_NAME  := app
BUILD_DIR := build

CORE_SRCS := $(filter-out main.c, $(wildcard *.c))
CLEAN_TARGET := $(patsubst examples/%,%,$(patsubst %.c,%,$(TARGET)))

ifdef TARGET
    ENTRY_SRC := examples/$(CLEAN_TARGET).c
else
    ENTRY_SRC := main.c
endif

SRCS := $(ENTRY_SRC) $(CORE_SRCS)
OBJS := $(patsubst %.c, $(BUILD_DIR)/%.o, $(SRCS))
DEPS := $(OBJS:.o=.d)

.PHONY: all clean run bear

all: $(APP_NAME)

$(APP_NAME): $(OBJS)
	$(CC) $^ -o $@ $(LDFLAGS)

-include $(DEPS)

$(BUILD_DIR)/%.o: %.c | $(BUILD_DIR)
	mkdir -p $(dir $@)
	$(CC) $(CFLAGS) -MMD -MP -c $< -o $@

$(BUILD_DIR)/examples/%.o: examples/%.c | $(BUILD_DIR)
	mkdir -p $(dir $@)
	$(CC) $(CFLAGS) -MMD -MP -c $< -o $@

$(BUILD_DIR):
	mkdir -p $(BUILD_DIR)

# --- BEAR INTEGRATION ---
bear: clean
	bear $(MAKE) all TARGET=$(TARGET)

clean:
	rm -rf $(BUILD_DIR) $(APP_NAME)

run: all
	./$(APP_NAME)