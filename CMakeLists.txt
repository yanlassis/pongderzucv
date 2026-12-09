cmake_minimum_required(VERSION 3.16)
project(PingPongCV CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
if(NOT CMAKE_BUILD_TYPE)
  set(CMAKE_BUILD_TYPE Release)
endif()

find_package(OpenCV REQUIRED)
find_package(Threads REQUIRED)

add_executable(pingpong
  src/main.cpp
  src/Camera.cpp
  src/DetectorFace.cpp
  src/Raquete.cpp
  src/Bola.cpp
  src/Placar.cpp
  src/Record.cpp
  src/Sprite.cpp
  src/Som.cpp
  src/Jogo.cpp
  src/Menu.cpp
)
target_include_directories(pingpong PRIVATE src ${OpenCV_INCLUDE_DIRS})
target_include_directories(pingpong SYSTEM PRIVATE third_party)
target_link_libraries(pingpong PRIVATE ${OpenCV_LIBS} Threads::Threads ${CMAKE_DL_LIBS})
target_compile_definitions(pingpong PRIVATE
  ASSETS_DIR="${CMAKE_SOURCE_DIR}/assets"
  DADOS_DIR="${CMAKE_SOURCE_DIR}")
target_compile_options(pingpong PRIVATE -Wall -Wextra)
