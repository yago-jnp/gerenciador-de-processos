CC = gcc
CFLAGS = -Wall -Wextra -Isrc -MMD -MP

SRC_DIR = src
BUILD_DIR = build
OBJ_DIR = $(BUILD_DIR)/obj

# 2. Busca arquivos .c na raiz de src/ e um nível de subpastas (ex: src/queue/queue.c)
SRC = $(wildcard $(SRC_DIR)/*.c $(SRC_DIR)/*/*.c)

# Transforma src/queue/queue.c em build/obj/queue/queue.o
OBJ = $(patsubst $(SRC_DIR)/%.c, $(OBJ_DIR)/%.o, $(SRC))
DEP = $(OBJ:.o=.d)

# Detecta o sistema operacional
ifeq ($(OS),Windows_NT)
	SHELL := cmd.exe
	TARGET = $(BUILD_DIR)\main.exe
	# $(@D) pega a pasta exata onde o .o será salvo (ex: build\obj\queue)
	MKDIR_OBJ = if not exist "$(subst /,\,$(@D))" mkdir "$(subst /,\,$(@D))"
	RM = if exist "$(BUILD_DIR)" rmdir /S /Q "$(BUILD_DIR)"
	RUN = $(TARGET)
else
	TARGET = $(BUILD_DIR)/main
	MKDIR_OBJ = mkdir -p $(@D)
	RM = rm -rf $(BUILD_DIR)
	RUN = ./$(TARGET)
endif

.PHONY: all run clean

all: $(TARGET)

# Etapa 2 (Linking)
$(TARGET): $(OBJ)
	$(CC) $(OBJ) -o $@

# Etapa 1 (Compilação): A regra $(OBJ_DIR)/%.o já funciona para subpastas
$(OBJ_DIR)/%.o: $(SRC_DIR)/%.c
	@$(MKDIR_OBJ)
	$(CC) $(CFLAGS) -c $< -o $@

-include $(DEP)

run: all
	$(RUN)

clean:
	@$(RM)
