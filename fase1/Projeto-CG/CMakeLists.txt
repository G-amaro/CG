cmake_minimum_required(VERSION 3.10)
project(ProjetoCG)

include_directories(src/common)
include_directories(src/engine)
include_directories(src/libs/tinyxml2)

find_package(OpenGL REQUIRED)
find_package(GLUT REQUIRED)

include_directories(${OpenGL_INCLUDE_DIRS} ${GLUT_INCLUDE_DIR})

add_executable(generator src/generator/main.cpp)

add_executable(engine 
    src/engine/main.cpp 
    src/engine/model.cpp 
    src/engine/parser.cpp 
    src/libs/tinyxml2/tinyxml2.cpp 
)

if(APPLE)
    target_link_libraries(engine "-framework OpenGL" "-framework GLUT")
else()
    target_link_libraries(engine ${OPENGL_LIBRARIES} ${GLUT_LIBRARIES})
endif()