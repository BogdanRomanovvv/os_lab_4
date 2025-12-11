
# Определение ОС
DETECTED_OS := $(shell uname -s)
RM := rm -f
RMDIR := rm -rf
MKDIR := mkdir -p
SEP := /
EXE_EXT :=
DLL_EXT := .so
LIB_PREFIX := lib
LDFLAGS := -lm -ldl

# Компилятор и флаги
CC := gcc
CFLAGS := -Wall -O2
DLL_FLAGS := -shared -DBUILD_DLL -fPIC
DLL_CFLAGS := $(CFLAGS) $(DLL_FLAGS)

# Директории
BUILD_DIR := ../build
SRC_DIR := .

# Целевые файлы
DLL1 := $(BUILD_DIR)$(SEP)implementation1$(DLL_EXT)
DLL2 := $(BUILD_DIR)$(SEP)implementation2$(DLL_EXT)
PROG1 := $(BUILD_DIR)$(SEP)program1$(EXE_EXT)
PROG2 := $(BUILD_DIR)$(SEP)program2$(EXE_EXT)

# Исходные файлы
SRC1 := $(SRC_DIR)/implementation1.c
SRC2 := $(SRC_DIR)/implementation2.c
PROG1_SRC := $(SRC_DIR)/program1.c
PROG2_SRC := $(SRC_DIR)/program2.c
HEADER := $(SRC_DIR)/common.h

# Цели по умолчанию
.PHONY: all clean info help

all: info $(DLL1) $(DLL2) $(PROG1) $(PROG2)
	@echo ""
	@echo "===================================="
	@echo "Сборка завершена успешно!"
	@echo "===================================="
	@echo ""
	@echo "Созданные файлы в папке build:"
	@echo "  - implementation1$(DLL_EXT)"
	@echo "  - implementation2$(DLL_EXT)"
	@echo "  - program1$(EXE_EXT)"
	@echo "  - program2$(EXE_EXT)"
	@echo ""

info:
	@echo "===================================="
	@echo "Сборка лабораторной работы №4"
	@echo "===================================="
	@echo "Обнаружена ОС: $(DETECTED_OS)"
	@echo "Компилятор: $(CC)"
	@echo ""

# Создание директории build
$(BUILD_DIR):
	$(MKDIR) $(BUILD_DIR)

# Компиляция DLL/SO библиотек
$(DLL1): $(SRC1) $(HEADER) | $(BUILD_DIR)
	@echo [1/4] Компиляция implementation1$(DLL_EXT)...
	$(CC) $(DLL_CFLAGS) -o $@ $(SRC1) $(LDFLAGS)
	@echo       Успешно

$(DLL2): $(SRC2) $(HEADER) | $(BUILD_DIR)
	@echo "[2/4] Компиляция implementation2$(DLL_EXT)..."
	$(CC) $(DLL_CFLAGS) -o $@ $(SRC2) $(LDFLAGS)
	@echo       Успешно

# Компиляция program1 (статическая линковка)
# gcc -o build/program1 ./program1.c -Lbuild -limplementation1 -lm -ldl -Wl,-rpath='$ORIGIN'
$(PROG1): $(PROG1_SRC) $(DLL1) $(HEADER)
	@echo "[3/4] Компиляция program1 (статическая линковка)..."
	@ln -sf implementation1.so $(BUILD_DIR)/libimplementation1.so
	$(CC) $(CFLAGS) -o $@ $(PROG1_SRC) -L$(BUILD_DIR) -limplementation1 $(LDFLAGS) -Wl,-rpath='$$ORIGIN'
	@echo "      Успешно"

# Компиляция program2 (динамическая загрузка)
$(PROG2): $(PROG2_SRC) $(HEADER) | $(BUILD_DIR)
	@echo "[4/4] Компиляция program2$(EXE_EXT) (динамическая загрузка)..."
	$(CC) $(CFLAGS) -o $@ $(PROG2_SRC) $(LDFLAGS)
#gcc -Wall -O2 -o build/program2 ./program2.c -lm -ldl
	@echo       Успешно

# Очистка
clean:
	@echo "Очистка проекта..."
	$(RMDIR) $(BUILD_DIR)
	@echo "Очистка завершена"

# Пересборка
rebuild: clean all

# Запуск программы 1
run1: $(PROG1)
	@echo "Запуск program1..."
	@cd $(BUILD_DIR) && ./program1$(EXE_EXT)

# Запуск программы 2
run2: $(PROG2)
	@echo "Запуск program2..."
	@cd $(BUILD_DIR) && ./program2$(EXE_EXT)

# Справка
help:
	@echo "Доступные команды:"
	@echo "  make           - Собрать весь проект"
	@echo "  make all       - То же что и make"
	@echo "  make clean     - Удалить все скомпилированные файлы"
	@echo "  make rebuild   - Очистить и пересобрать проект"
	@echo "  make run1      - Запустить program1"
	@echo "  make run2      - Запустить program2"
	@echo "  make help      - Показать эту справку"
