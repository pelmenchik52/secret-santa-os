cmake_minimum_required(VERSION 3.16)
project(SecretSanta LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTORCC ON)

# Шукаємо Qt6
find_package(Qt6 COMPONENTS Widgets REQUIRED)

set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin)

include_directories(common)

# ==========================================
# 1. Збірка LAUNCHER
# ==========================================
add_executable(Launcher
    launcher/main.cpp
    launcher/LauncherWindow.h
    launcher/LauncherWindow.cpp
    launcher/LauncherWindow.ui
)
target_link_libraries(Launcher PRIVATE Qt6::Widgets)

# ==========================================
# 2. Збірка SERVER
# ==========================================
add_executable(Server
    server/main.cpp
    # Core
    server/core/ServerCore.h
    server/core/ServerCore.cpp
    server/core/IPCManager.h
    server/core/IPCManager.cpp
    server/core/ParticipantManager.h
    server/core/ParticipantManager.cpp
    server/core/ShuffleEngine.h
    server/core/ShuffleEngine.cpp
    # UI
    server/ui/ServerWindow.h
    server/ui/ServerWindow.cpp
    server/ui/ServerWindow.ui
    server/ui/CreateEventWidget.h
    server/ui/CreateEventWidget.cpp
    server/ui/CreateEventWidget.ui
    server/ui/ParticipantsWidget.h
    server/ui/ParticipantsWidget.cpp
    server/ui/ParticipantsWidget.ui
    server/ui/ResultsWidget.h
    server/ui/ResultsWidget.cpp
    server/ui/ResultsWidget.ui
    # Common
    common/Config.h
    common/Messages.h
    common/SharedData.h
    common/Participant.h
    common/ShuffleResult.h
)
# Лінкуємо тільки Qt6 (FIFO не потребує додаткових бібліотек)
target_link_libraries(Server PRIVATE Qt6::Widgets)

# ==========================================
# 3. Збірка CLIENT
# ==========================================
add_executable(Client
    client/main.cpp
    # Core
    client/core/ClientCore.h
    client/core/ClientCore.cpp
    client/core/IPCClient.h
    client/core/IPCClient.cpp
    client/core/SignalHandler.h
    client/core/SignalHandler.cpp
    # UI
    client/ui/ClientWindow.h
    client/ui/ClientWindow.cpp
    client/ui/ClientWindow.ui
    client/ui/JoinEventWidget.h
    client/ui/JoinEventWidget.cpp
    client/ui/JoinEventWidget.ui
    client/ui/WaitingWidget.h
    client/ui/WaitingWidget.cpp
    client/ui/WaitingWidget.ui
    client/ui/ResultWidget.h
    client/ui/ResultWidget.cpp
    client/ui/ResultWidget.ui
    # Common
    common/Config.h
    common/Messages.h
    common/SharedData.h
    common/Participant.h
    common/ShuffleResult.h
)
# Лінкуємо тільки Qt6
target_link_libraries(Client PRIVATE Qt6::Widgets) ;
