DEBUG = 1

HEADDIR = headers
SRCDIR = src
OBJDIR = obj
BINDIR = bin
BIN = $(BINDIR)/main

CC = gcc
CFLAGS = -g -Wall -Werror -std=c99 -I$(HEADDIR)
ENDFLAGS = -lm

SRCS := $(wildcard $(SRCDIR)/*.c)
OBJS := $(patsubst %.c,$(OBJDIR)/%.o,$(SRCS))

ifeq ($(DEBUG),1)
	CFLAGS += -g
endif

all: $(BIN)

$(BIN): $(OBJS)
	@mkdir -p $(BINDIR)
	$(CC) $(OBJS) -o $@ $(ENDFLAGS)

$(OBJDIR)/%.o: %.c
	@mkdir -p $(dir $@)
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -rf $(OBJDIR) $(BIN)

.PHONY: all clean
