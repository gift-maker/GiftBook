cmake_minimum_required(VERSION 3.16)
project(GIFTBOOK)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(Qt6 REQUIRED COMPONENTS Widgets Sql)
if (NOT Qt6_FOUND)
    message(FATAL_ERROR "Qt6 未找到，请先安装 Qt6！")
endif()

set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTORCC ON)

set(SOURCES
    main.cpp
    mainwindow.cpp
    addui.cpp
    queryui.cpp
    outui.cpp
    database.cpp
    edit.cpp
)

set(UI_FILES
    mainwindow.ui
    addui.ui
    queryui.ui
    outui.ui
    edit.ui
)

# 编译资源文件
set(RESOURCES resources.qrc)
qt_add_resources(COMPILED_RESOURCES ${RESOURCES})

# 生成可执行文件（关联源文件、UI文件、编译后的资源）
qt_add_executable(GIFTBOOK
    ${SOURCES}
    ${UI_FILES}
    ${COMPILED_RESOURCES}
)

# 链接Qt库
target_link_libraries(GIFTBOOK PRIVATE
    Qt6::Widgets
    Qt6::Sql
)

# 设置可执行文件输出目录
set_target_properties(GIFTBOOK PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/bin"
)
