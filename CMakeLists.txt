cmake_minimum_required(VERSION 3.15...4.00)
project(WIFEY 
	VERSION 1.0
	DESCRIPTION "CLI 802.11 network sniffer"
	LANGUAGES C)
set(SRC "${CMAKE_CURRENT_SOURCE_DIR}/src/main")
set(HDRS "${CMAKE_CURRENT_SOURCE_DIR}/src/include")
set(DEPS "${CMAKE_CURRENT_SOURCE_DIR}/vendors")
add_subdirectory(${DEPS}/ptools ${DEPS}/ptools/build)
add_executable(WIFEY 
        ${SRC}/pilot.c
        ${SRC}/nl.c)
target_include_directories(WIFEY PRIVATE ${HDRS})
target_link_libraries(WIFEY ptools)
