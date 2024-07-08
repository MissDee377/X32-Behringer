cmake_minimum_required(VERSION 3.5.0)
project(X32-Behringer VERSION 0.1.0 LANGUAGES C)

# Search all .c files within src - recursive!
# You can add all source files by hand here too
file(GLOB_RECURSE SRCS "*.c")

# setup typical make values

link_libraries( m ws2_32 wsock32 netapi32)  # order is important!

add_library(X32Lib SHARED ${SRCS})
target_compile_definitions(X32Lib PRIVATE BUILD_X32LIB INTERFACE USING_X32LIB)

include(CTest)

enable_testing()
