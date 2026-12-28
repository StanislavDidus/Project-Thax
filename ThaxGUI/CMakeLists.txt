cmake_minimum_required(VERSION 4.2)

project(ThaxGUI)

set(CMAKE_CXX_STANDARD 23)
set(BUILD_SHARED_LIBS OFF CACHE BOOL "Don't build shared libraries." FORCE)

add_subdirectory(externals)

set(HEADER_FILES
        src/Graphics/Graphics.hpp
        src/UI/UI.hpp
        src/Input/Input.hpp
        src/Data/Data.hpp
        src/UI/UIAssets.hpp
        src/UI/FileBrowser.hpp
        src/UI/Styles.hpp
        src/GUISink.hpp
        src/Audio/Audio.hpp
        src/GUIMixer.hpp
)

set(SOURCE_FILES
        src/main.cpp
        src/UI/VRAMViewer.cpp
        src/UI/CoreInfo.cpp
        src/UI/MemoryLayout.cpp
        src/UI/Logs.cpp
        src/UI/Control.cpp
        src/UI/UI.cpp
        src/UI/Styles.cpp
        src/UI/SoundDebug.cpp
)

set(GLAD_FILES
        externals/glad/src/glad.c
)

set(ALL_FILES
        ${HEADER_FILES}
        ${SOURCE_FILES}
        ${GLAD_FILES}
)

add_executable(ThaxGUI ${ALL_FILES})

target_include_directories(ThaxGUI PRIVATE
        src
        externals/glad/include
)

target_link_libraries(ThaxGUI PRIVATE ThaxCore glfw imgui stb_img miniaudio)
