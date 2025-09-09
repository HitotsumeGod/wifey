cmake_minimum_required(VERSION 3.15...4.00)
project(WIFEY 
	VERSION 1.0
	DESCRIPTION "CLI 802.11 network sniffer"
	LANGUAGES C)
set(SRC "src/main")
set(DEPS "src/include")
add_executable(wifey
        ${SRC}/pilot.c
        ${SRC}/wifey.c
		${SRC}/wifey_print.c
		${SRC}/wiferror.c)
find_library(LIBPCAP libpcap.so)
find_path(SYSDEPS pcap.h)
message(STATUS "pcap library: ${LIBPCAP}")
message(STATUS "pcap headers: ${SYSDEPS}")
target_link_libraries(wifey PUBLIC ${LIBPCAP})
target_include_directories(wifey PRIVATE ${SYSDEPS})
target_include_directories(wifey PRIVATE ${DEPS})