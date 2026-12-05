#编译器
CC = gcc
CFLAGS = -Wall -g

#目标文件
TARGET = test_linux
SRC = test_linux.c
#默认目标
all: $(TARGET)
$(TARGET):$(SRC)
	$(CC) $(CFLAGS) -o $(TARGET) $(SRC)

#运行
run: $(TARGET)
	./$(TARGET)

#清理
clean:
	rm -f $(TARGET)

.PHONY: all run clean