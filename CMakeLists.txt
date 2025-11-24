cmake_minimum_required(VERSION 3.5)

project(OGZ LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Trouver les packages nécessaires
find_package(PkgConfig REQUIRED)
pkg_check_modules(GLFW REQUIRED glfw3)
pkg_check_modules(GLEW REQUIRED glew)

# Inclure les répertoires
include_directories(${CMAKE_CURRENT_SOURCE_DIR})
include_directories(/usr/include/glm)

# Liste des fichiers sources
set(SOURCES
    main_tetris.cpp
    tetrisgame.cpp
    vertexbuffer.cpp
    vertexarray.cpp
    shader.cpp
    renderer.cpp
    camera.cpp
    object.cpp

)

# Créer l'exécutable
add_executable(OGZ ${SOURCES}
    vertexbuffer.h vertexarray.h uvbuffer.h texture.h tetrisgame.h shader.h renderer.h object.h   camera.h

    shaders/SimpleVertexShader.vert
    shaders/SimpleFragmentShader.frag)

# Lier les bibliothèques
target_link_libraries(OGZ PRIVATE
    ${GLFW_LIBRARIES}
    ${GLEW_LIBRARIES}
    GL
    X11
    pthread
    dl
)

# Inclure les répertoires
target_include_directories(OGZ PRIVATE
    ${GLFW_INCLUDE_DIRS}
    ${GLEW_INCLUDE_DIRS}
)

# Options de compilation
target_compile_options(OGZ PRIVATE -Wall -Wextra)

# Copier les shaders
file(COPY shaders DESTINATION ${CMAKE_CURRENT_BINARY_DIR})

include(GNUInstallDirs)
install(TARGETS OGZ
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
)
