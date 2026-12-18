cmake_minimum_required(VERSION 3.16)
project(FigureCanvasLab LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)
set(CMAKE_AUTOUIC ON)

set(CMAKE_PREFIX_PATH "D:/qt_me/5.14.2/mingw73_64")
find_package(Qt5 REQUIRED COMPONENTS Core Gui Widgets Sql)

add_executable(FigureCanvasLab
    main.cpp
    storage/StorageManager.cpp
    canvas/FigureCanvasScene.cpp
    canvas/GraphicFigure.cpp
    app/FigureAppWindow.cpp
    view/FigureCountDelegate.cpp
)

target_include_directories(FigureCanvasLab PRIVATE ${CMAKE_SOURCE_DIR})
target_link_libraries(FigureCanvasLab PRIVATE Qt5::Core Qt5::Gui Qt5::Widgets Qt5::Sql)