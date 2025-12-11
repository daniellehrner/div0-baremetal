cmake_minimum_required(VERSION 4.0)
project(div0_baremetal LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Use ccache if available
find_program(CCACHE_PROGRAM ccache)
if(CCACHE_PROGRAM)
  set(CMAKE_CXX_COMPILER_LAUNCHER ${CCACHE_PROGRAM})
  set(CMAKE_C_COMPILER_LAUNCHER ${CCACHE_PROGRAM})
endif()

include(FetchContent)

# Fetch div0 in bare-metal mode
set(DIV0_BARE_METAL ON CACHE BOOL "" FORCE)
FetchContent_Declare(
  div0
  GIT_REPOSITORY https://github.com/daniellehrner/div0.git
  GIT_TAG 0d7848b
)
FetchContent_MakeAvailable(div0)

add_executable(div0_baremetal src/main.cpp)
target_link_libraries(div0_baremetal PRIVATE div0_evm)

# Match div0's stdlib settings (libc++ on Linux, system default on macOS)
if(CMAKE_SYSTEM_NAME STREQUAL "Linux")
  target_compile_options(div0_baremetal PRIVATE -stdlib=libc++)
  target_link_options(div0_baremetal PRIVATE -stdlib=libc++ -lc++abi)
endif()
