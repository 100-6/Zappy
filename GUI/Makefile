##
## EPITECH PROJECT, 2025
## B-YEP-400-PAR-4-1-zappy-eric.le-roux
## File description:
## Makefile
##

# Makefile moderne pour Zappy GUI - Architecture C++17 refactorisée

# Configuration du compilateur
CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -Werror -O2 -g
INCLUDES = -I./include -I/usr/local/includels

# Dépendances externes
LIBS = -L/usr/local/lib -lraylib -lGL -lm -lpthread -ldl -lrt -lX11

# Répertoires
SRC_DIR = src
INCLUDE_DIR = include
OBJ_DIR = build
BIN_DIR = .

# Fichiers sources (organisation modulaire)
CORE_SOURCES = $(SRC_DIR)/core/ZappyApplication.cpp
COMMAND_SOURCES = $(SRC_DIR)/commands/MszCommand.cpp
NETWORK_SOURCES = $(SRC_DIR)/networking/TcpNetworkClient.cpp
RENDER_SOURCES = $(SRC_DIR)/rendering/RaylibRenderer.cpp $(SRC_DIR)/rendering/AssetManager.cpp
UTILS_SOURCES = $(SRC_DIR)/utils/ArgumentParser.cpp
FACTORY_SOURCES = $(SRC_DIR)/factories/ConcreteFactories.cpp
MAIN_SOURCE = $(SRC_DIR)/main.cpp

# Tous les fichiers sources
SOURCES = $(CORE_SOURCES) $(COMMAND_SOURCES) $(NETWORK_SOURCES) \
          $(RENDER_SOURCES) $(UTILS_SOURCES) $(FACTORY_SOURCES) $(MAIN_SOURCE)

# Fichiers objets
OBJECTS = $(SOURCES:$(SRC_DIR)/%.cpp=$(OBJ_DIR)/%.o)

# Nom de l'exécutable
TARGET = $(BIN_DIR)/zappy_gui

# Règles
.PHONY: all clean fclean re debug release

all: $(TARGET)

# Compilation de l'exécutable
$(TARGET): $(OBJECTS) | $(BIN_DIR)
	@echo "Linking $(TARGET)..."
	@$(CXX) $(OBJECTS) -o $(TARGET) $(LIBS)
	@echo "Build completed successfully!"

# Compilation des fichiers objets
$(OBJ_DIR)/%.o: $(SRC_DIR)/%.cpp | $(OBJ_DIR)
	@echo "Compiling $<..."
	@mkdir -p $(dir $@)
	@$(CXX) $(CXXFLAGS) $(INCLUDES) -c $< -o $@

# Création des répertoires
$(OBJ_DIR):
	@mkdir -p $(OBJ_DIR)

$(BIN_DIR):
	@mkdir -p $(BIN_DIR)

# Configuration debug
debug: CXXFLAGS += -DDEBUG -fsanitize=address -fsanitize=undefined
debug: $(TARGET)

# Configuration release
release: CXXFLAGS += -DNDEBUG
release: $(TARGET)

# Nettoyage
clean:
	@echo "Cleaning object files..."
	@rm -rf $(OBJ_DIR)

fclean: clean
	@echo "Cleaning executable..."
	@rm -f $(TARGET)

re: fclean all

# Informations de compilation
info:
	@echo "Compiler: $(CXX)"
	@echo "Flags: $(CXXFLAGS)"
	@echo "Includes: $(INCLUDES)"
	@echo "Libraries: $(LIBS)"
	@echo "Sources: $(SOURCES)"
	@echo "Target: $(TARGET)"

# Vérification des dépendances
check-deps:
	@echo "Checking dependencies..."
	@pkg-config --exists raylib || (echo "Error: raylib not found. Please install raylib development package." && exit 1)
	@echo "All dependencies satisfied."

# Installation locale (optionnel)
install: $(TARGET)
	@echo "Installing to /usr/local/bin..."
	@sudo cp $(TARGET) /usr/local/bin/

# Génération de la documentation (avec Doxygen si disponible)
doc:
	@if command -v doxygen >/dev/null 2>&1; then \
		echo "Generating documentation..."; \
		doxygen; \
	else \
		echo "Doxygen not found. Please install doxygen to generate documentation."; \
	fi

# Tests de style (avec clang-format si disponible)
format:
	@if command -v clang-format >/dev/null 2>&1; then \
		echo "Formatting code..."; \
		find $(SRC_DIR) $(INCLUDE_DIR) -name "*.cpp" -o -name "*.hpp" | xargs clang-format -i; \
		echo "Code formatted."; \
	else \
		echo "clang-format not found. Please install clang-format."; \
	fi

# Analyse statique (avec cppcheck si disponible)
analyze:
	@if command -v cppcheck >/dev/null 2>&1; then \
		echo "Running static analysis..."; \
		cppcheck --enable=all --std=c++17 $(SRC_DIR) $(INCLUDE_DIR); \
	else \
		echo "cppcheck not found. Please install cppcheck."; \
	fi