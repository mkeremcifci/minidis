# Compiler ve Bayraklar
CC = clang
# -Iinclude: Header dosyalarını include klasöründe ara
# -Wall -Wextra: Tüm uyarıları aç (temiz kod için şart)
# -g: Debug sembollerini ekle (lldb ile debug edebilmek için)
CFLAGS = -Iinclude -Wall -Wextra -std=c11 -g

# Dizinler
SRC_DIR = src
BUILD_DIR = build
BIN_NAME = minidis

# Kaynak kodları bul (alt klasörler dahil)
SRCS = $(shell find $(SRC_DIR) -name '*.c')
# Object dosyalarını belirle (src/xxx.c -> build/xxx.o)
OBJS = $(SRCS:$(SRC_DIR)/%.c=$(BUILD_DIR)/%.o)

# Hedef: Binary oluştur
$(BUILD_DIR)/$(BIN_NAME): $(OBJS)
	@mkdir -p $(dir $@)
	@echo "Linking..."
	$(CC) $(OBJS) -o $@
	@echo "Build complete: $@"

# Hedef: Object dosyalarını derle
$(BUILD_DIR)/%.o: $(SRC_DIR)/%.c
	@mkdir -p $(dir $@)
	@echo "Compiling $<..."
	$(CC) $(CFLAGS) -c $< -o $@

# Temizlik
clean:
	@echo "Cleaning..."
	rm -rf $(BUILD_DIR)

# Çalıştır
run: $(BUILD_DIR)/$(BIN_NAME)
	./$(BUILD_DIR)/$(BIN_NAME)

.PHONY: clean run