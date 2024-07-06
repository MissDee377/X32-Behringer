cmake_minimum_required(VERSION 3.5.0)
project(X32-Behringer VERSION 0.1.0 LANGUAGES C)

# Search all .c files within src - recursive!
# You can add all source files by hand here too
file(GLOB_RECURSE SRCS "*.c")

include(TestBigEndian)

# this should build libX32Lib.a
add_subdirectory(X32Lib)

# setup typical make values
# include_directories(./X32Lib)
link_libraries(m X32Lib ws2_32 wsock32 netapi32) # order is important!

# these are all standalone source files
add_compile_definitions(STANDALONE_BUILD)

add_executable(X32UDP WIN32 X32UDP.c)
# target_link_directories(X32UDP PUBLIC X32Lib)
# add_executable(X32_Command WIN32 X32_Command.c)


include(CTest)
enable_testing()

