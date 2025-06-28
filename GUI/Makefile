##
## EPITECH PROJECT, 2025
## B-YEP-400-PAR-4-1-zappy-eric.le-roux
## File description:
## Makefile
##

CXX = g++
CXXFLAGS = -Wall -Wextra -Werror -std=c++17 -I./include
LDFLAGS = -lraylib

# Structure modulaire reorganisée
SOURCES = src/main.cpp \
          src/Core/Application.cpp \
          src/Config/ArgumentParser.cpp \
          src/Network/TcpClient.cpp \
          src/Network/NetworkModule.cpp \
          src/Game/GameState.cpp \
          src/Commands/BaseCommand.cpp \
          src/Commands/CommandFactory.cpp \
          src/Commands/CommandModule.cpp \
          src/Commands/Handlers/NameOfTeams.cpp \
          src/Commands/Map/MapSizeCommand.cpp \
          src/Commands/Map/TileContentCommand.cpp \
          src/Commands/Map/MapContentCommand.cpp \
          src/Commands/Game/PlayerNewCommand.cpp \
          src/Commands/Game/PlayerPositionCommand.cpp \
          src/Commands/Game/PlayerLevelCommand.cpp \
          src/Commands/Game/PlayerInventoryCommand.cpp \
          src/Commands/Game/PlayerBroadcastCommand.cpp \
          src/Commands/Game/PlayerExpulsionCommand.cpp \
          src/Commands/Game/PlayerIncantationCompleteCommand.cpp \
          src/Commands/Game/PlayerIncantationEndCommand.cpp \
          src/Commands/Game/EggNewCommand.cpp \
          src/Commands/Game/PlayerDeathCommand.cpp \
          src/Commands/Game/EggDeathCommand.cpp \
          src/Commands/Game/EggHatchCommand.cpp \
          src/Commands/Game/TimeUnitRequest.cpp \
          src/Commands/Game/TimeUnitModification.cpp \
          src/Commands/Game/GameEndCommand.cpp \
          src/Graphics/RaylibRenderer.cpp \
          src/Graphics/GraphicsModule.cpp \
          src/Graphics/Input/MenuManager.cpp \
          src/Graphics/Input/MenuState.cpp \
          src/Graphics/Input/MenuRenderer.cpp \
          src/Graphics/Input/EscapeMenu.cpp \
          src/Graphics/Input/KeybindsPopup.cpp \
          src/Graphics/Input/PlayerListPopup.cpp \
          src/Graphics/Input/CameraController.cpp \
          src/Graphics/UI/UIRenderer.cpp \
          src/Graphics/UI/UIShapeUtils.cpp \
          src/Graphics/UI/InstructionCard.cpp \
          src/Graphics/UI/TeamListPanel.cpp \
          src/Graphics/UI/DebugInfoPanel.cpp \
          src/Graphics/UI/ResourceLegendPanel.cpp \
          src/Graphics/UI/GameStatsPanel.cpp \
          src/Graphics/UI/TileInfoPanel.cpp \
          src/Graphics/UI/PlayerInventoryPopup.cpp \
          src/Graphics/UI/VictoryScreen.cpp \
          src/Graphics/Rendering/SceneRenderer.cpp \
          src/Graphics/Rendering/ModelManager.cpp \
          src/Graphics/Rendering/EntityRenderer.cpp \
          src/Graphics/Rendering/EffectRenderer.cpp \
          src/Graphics/Rendering/InputHandler.cpp

OBJECTS = $(SOURCES:.cpp=.o)
TARGET = zappy_gui

.PHONY: all clean fclean re debug

all: $(TARGET)

$(TARGET): $(OBJECTS)
	$(CXX) $(OBJECTS) -o $(TARGET) $(LDFLAGS)

%.o: %.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

clean:
	rm -f $(OBJECTS)

fclean: clean
	rm -f $(TARGET)

re: fclean all

debug: CXXFLAGS += -g -DDEBUG
debug: re
