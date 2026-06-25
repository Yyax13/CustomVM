.PHONY: build all help

SRC := src/main.c \
			 src/utils/hash/main.c \
			 src/vm/main.c \
			 src/vm/instructions/main.c \
			 src/vm/registers/main.c \
			 src/vm/hostcalls/main.c \

CC := gcc
CC_FLAGS := -O3 -Wall

I_FLAGS := -I. \
					 -Isrc/types \
					 -Isrc/utils/hash \
					 -Isrc/utils \
					 -Isrc/ \
					 -Isrc/vm \
					 -Isrc/vm/instructions \
					 -Isrc/vm/registers \
					 -Isrc/vm/types \
					 -Isrc/vm/hostcalls

TARGET_DIR := build
TARGET := $(TARGET_DIR)/main

all: help

build: $(TARGET) ## Build the project

$(TARGET):
	mkdir -p $(TARGET_DIR)
	$(CC) $(SRC) -o $(TARGET) $(CC_FLAGS) $(I_FLAGS)

clean: ## Remove build output
	rm -rf $(TARGET) $(TARGET_CTF)

help: ## Print this help menu
	@grep -E '^[a-z.A-Z_-]+:.*?## .*$$' $(MAKEFILE_LIST) | sort | awk 'BEGIN {FS = ":.*?## "}; {printf "\033[36m%-30s\033[0m %s\n", $$1, $$2}'

