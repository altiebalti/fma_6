# задав вручну, тому що інакше на макосі не працювало
LLVM_PATH = /opt/homebrew/opt/llvm

CC = $(LLVM_PATH)/bin/clang++

CFLAGS = -I$(LLVM_PATH)/include
LDFLAGS = -L$(LLVM_PATH)/lib -lclang -Wl,-rpath,$(LLVM_PATH)/lib

TARGET = block_analyzer
SOURCE = main.cpp
TEST_FILE = test1.cpp

all: $(TARGET)

$(TARGET): $(SOURCE)
	$(CC) $(CFLAGS) $(SOURCE) $(LDFLAGS) -o $(TARGET)

run: $(TARGET)
	./$(TARGET) $(TEST_FILE)

clean:
	rm -f $(TARGET)

.PHONY: all run clean