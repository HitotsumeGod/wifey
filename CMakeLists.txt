cmake_minimum_required(VERSION 3.15...4.00)
project(WIFEY 
	VERSION 1.0
	DESCRIPTION "CLI 802.11 network sniffer"
	LANGUAGES C)
set(SRC "src/main")
set(DEPS "src/include")
add_executable(wifey
	${SRC}/pilot.c
target_include_directories(wifey PRIVATE ${DEPS})
