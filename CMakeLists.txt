cmake_minimum_required(VERSION 3.20)
project(TreeDatabase)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)
set(CMAKE_AUTOUIC ON)

# Поиск Qt6 без проверки версии
find_package(Qt6 REQUIRED COMPONENTS Core Gui Widgets)

set(SOURCES
    src/main.cpp
    src/mainwindow.cpp
    src/treeitem.cpp
    src/database.cpp
)

set(HEADERS
    src/mainwindow.h
    src/treeitem.h
    src/database.h
    src/cache.h
)

add_executable(TreeDatabase ${SOURCES} ${HEADERS})

# Линковка с Qt6
target_link_libraries(TreeDatabase
    Qt6::Core
    Qt6::Gui
    Qt6::Widgets
)
