CC = gcc
CFLAGS = -std=c17 -g -O2 -Wall -Wextra -pedantic -fsanitize=address
LDFLAGS = -lglfw -lvulkan -ldl -lpthread

SRC = src/main.c \
		src/app.c \
		src/window.c \
		src/vk_instance.c \
		src/vk_surface.c \
		src/vk_support.c \
		src/vk_device.c \
		src/vk_swapchain.c \
		src/vk_pipeline.c

TARGET = glass

$(TARGET): $(SRC)
	$(CC) $(CFLAGS) -o $@ $(SRC) $(LDFLAGS)

.PHONY: test clean

test: $(TARGET)
	./$(TARGET)

clean:
	rm -f $(TARGET)
