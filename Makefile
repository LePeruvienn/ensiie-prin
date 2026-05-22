DEBUG = 1

HEADDIR = headers
SRCDIR = src
OBJDIR = obj
BINDIR = bin
BIN = $(BINDIR)/main

TEST_DIR = tests
TEST_BINDIR = $(BINDIR)/$(TEST_DIR)

CC = gcc
CFLAGS = -g -Wall -Werror -Wextra -std=c99 -I$(HEADDIR)

# Ajout des flags SDL2 pour le GUI
ENDFLAGS =$(shell pkg-config --cflags --libs sdl2) -lm

SRCS := $(wildcard $(SRCDIR)/*.c)
OBJS := $(patsubst %.c,$(OBJDIR)/%.o,$(SRCS))

# On ne peut pas compiler les tests ave le main.o sinon il ya deux fonction main définit
MAIN_OBJ = $(OBJDIR)/$(SRCDIR)/main.o
LIB_OBJS = $(filter-out $(MAIN_OBJ), $(OBJS))

TEST_SRCS := $(wildcard $(TEST_DIR)/*.c)
TEST_BINS := $(patsubst $(TEST_DIR)/%.c,$(BINDIR)/%.tst,$(TEST_SRCS))

ifeq ($(DEBUG),1)
	CFLAGS += -g
endif

all: $(BIN) $(TEST_BINS)

$(BINDIR)/%.tst: $(TEST_DIR)/%.c $(LIB_OBJS)
	@mkdir -p $(dir $@)
	$(CC) $(CFLAGS) $< $(LIB_OBJS) -o $@ $(ENDFLAGS) -lcunit

$(BIN): $(OBJS)
	@mkdir -p $(BINDIR)
	$(CC) $(OBJS) -o $@ $(ENDFLAGS)

$(OBJDIR)/%.o: %.c
	@mkdir -p $(dir $@)
	$(CC) $(CFLAGS) -c $< -o $@

test: $(TEST_BINS)
	@for t in $(TEST_BINS); do \
		name=$$(basename $$t .tst); \
		if $$t > /dev/null 2>&1; then \
			echo "$$name: OK"; \
		else \
			echo "$$name: NOT OK"; \
		fi; \
	done
clean:
	rm -rf $(OBJDIR) $(BINDIR)

.PHONY: all clean
