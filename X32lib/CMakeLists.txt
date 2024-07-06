cmake_minimum_required(VERSION 3.5.0)
project(X32-Behringer VERSION 0.1.0 LANGUAGES C)

# Search all .c files within src - recursive!
# You can add all source files by hand here too
file(GLOB_RECURSE SRCS "*.c")

# setup typical make values

#add_library(X32Lib STATIC ${SRCS})

add_library(X32Lib STATIC X32Connect.c X32logf.c Xcparse.c Xdump.c Xscene2x.c Xsprint.c)
target_compile_definitions(X32Lib PRIVATE BUILD_X32LIB INTERFACE USING_X32LIB)

include(CTest)
enable_testing()

