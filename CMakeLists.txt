cmake_minimum_required(VERSION 3.14)

project(learn_opengl)

file(GLOB SOUCRE_FILE
  ${CMAKE_CURRENT_SOURCE_DIR}/src/*.cpp
)

file(GLOB OTHER_SOUCRE_FILE
  ${CMAKE_CURRENT_SOURCE_DIR}/3rd_src/*.cpp
  ${CMAKE_CURRENT_SOURCE_DIR}/3rd_src/*.c
)

add_executable(${PROJECT_NAME}
${SOUCRE_FILE}
${OTHER_SOUCRE_FILE}
)

target_include_directories(${PROJECT_NAME} PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/inc)

target_link_directories(${PROJECT_NAME} PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/lib/)

target_link_libraries(${PROJECT_NAME}
glfw3
)