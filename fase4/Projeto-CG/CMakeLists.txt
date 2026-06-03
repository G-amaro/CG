cmake_minimum_required(VERSION 3.10)
project(ProjetoCG)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

include_directories(src/include)
include_directories(src/engine)
include_directories(src/libs/tinyxml2)

find_package(OpenGL REQUIRED)
find_package(GLUT REQUIRED)

if(APPLE)
    include_directories(/opt/homebrew/include)
    link_directories(/opt/homebrew/lib)
    set(DEVIL_LIBRARIES IL ILU)

else()
    find_package(GLEW REQUIRED)
    include_directories(${GLEW_INCLUDE_DIRS})

    find_library(IL_LIBRARY   NAMES IL   REQUIRED)
    find_library(ILU_LIBRARY  NAMES ILU)
    find_path(IL_INCLUDE_DIR  IL/il.h    REQUIRED)
    include_directories(${IL_INCLUDE_DIR})

    set(DEVIL_LIBRARIES ${IL_LIBRARY} ${ILU_LIBRARY})
endif()

include_directories(${OpenGL_INCLUDE_DIRS} ${GLUT_INCLUDE_DIR})

# --- Generator ---
add_executable(generator src/generator/main.cpp)

# --- Engine ---
add_executable(engine
    src/engine/main.cpp
    src/engine/model.cpp
    src/engine/parser.cpp
    src/libs/tinyxml2/tinyxml2.cpp
)

if(APPLE)
    # No GLEW no macOS com OpenGL moderno — usa GLEW do Homebrew se precisares
    find_library(GLEW_LIBRARY NAMES GLEW PATHS /opt/homebrew/lib REQUIRED)

    target_link_libraries(generator
        "-framework OpenGL"
        "-framework GLUT"
    )

    target_link_libraries(engine
        "-framework OpenGL"
        "-framework GLUT"
        ${GLEW_LIBRARY}
        ${DEVIL_LIBRARIES}
    )

else()
    target_link_libraries(generator
        ${OPENGL_LIBRARIES}
        ${GLUT_LIBRARIES}
    )

    target_link_libraries(engine
        ${OPENGL_LIBRARIES}
        ${GLUT_LIBRARIES}
        ${GLEW_LIBRARIES}
        ${DEVIL_LIBRARIES}
    )
endif()

# --- Suprimir warnings de deprecated no macOS (OpenGL/GLUT são deprecated desde 10.14) ---
if(APPLE)
    target_compile_definitions(engine  PRIVATE GL_SILENCE_DEPRECATION)
    target_compile_definitions(generator PRIVATE GL_SILENCE_DEPRECATION)
endif()