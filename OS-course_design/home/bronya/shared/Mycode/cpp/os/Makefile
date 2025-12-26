CC = gcc
CFLAGS = -Wall -g -I./src
TARGET = my_os

# 自动查找 src 文件夹及其子文件夹下的所有 .c 文件
SRCS = $(shell find src -name "*.c")
OBJS = $(SRCS:.c=.o)

all: $(TARGET)

$(TARGET): $(OBJS)
	@echo "正在链接生成..."
	$(CC) $(CFLAGS) -o $(TARGET) $(OBJS)
	@echo "编译成功！输入 ./$(TARGET) 运行。"

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f $(OBJS) $(TARGET)