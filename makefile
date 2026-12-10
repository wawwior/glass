CC = gcc
CFLAGS = -std=c17 -g -O2 -Wall -Wextra -pedantic
LDFLAGS = -lglfw -lvulkan -ldl -lpthread
SLANGC = slangc
SLANGFLAGS = -target spirv -profile spirv_1_4 -fvk-use-entrypoint-name

BUILD = build
TARGET = $(BUILD)/glass

SRC = src/main.c \
		src/app.c \
		src/window.c \
		src/renderer.c \
		src/vertex.c \
		src/vk_instance.c \
		src/vk_surface.c \
		src/vk_support.c \
		src/vk_device.c \
		src/vk_swapchain.c \
		src/vk_pipeline.c \
		src/vk_commands.c \
		src/vk_buffer.c \
		src/util/file.c \
		src/util/log.c

OBJ = $(patsubst src/%.c,$(BUILD)/obj/%.o,$(SRC))
DEP = $(OBJ:.o=.d)

SHADER_SRC = $(wildcard shaders/*.slang)
SHADER_LIB = $(wildcard shaders/lib/*.slang)
SHADER_SPV = $(patsubst shaders/%.slang,$(BUILD)/shaders/%.spv,$(SHADER_SRC))

all: $(TARGET) shaders
shaders: $(SHADER_SPV)

run: all
	./$(TARGET)

$(TARGET): $(OBJ) $(SHADER_SPV) | $(BUILD)
	@mkdir -p $(dir $@)
	$(CC) $(CFLAGS) -o $@ $(OBJ) $(LDFLAGS)

$(BUILD)/obj/%.o: src/%.c $(MAKEFILE_LIST) | $(BUILD)/obj
	@mkdir -p $(dir $@)
	$(CC) $(CFLAGS) -MMD -MP -c $< -o $@

$(BUILD)/shaders/%.spv: shaders/%.slang $(SHADER_LIB)
	@mkdir -p $(dir $@)
	$(SLANGC) $< $(SLANGFLAGS) -o $@

$(BUILD) $(BUILD)/obj $(BUILD)/shaders:
	mkdir -p $@

-include $(DEP)

.PHONY: clean

clean:
	rm -rf $(BUILD)
