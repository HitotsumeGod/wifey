cmake_minimum_required(VERSION 3.10)
project(WIFEY VERSION 1.0)
set(SRC "src/main")
set(DEPS "src/include")
add_executable(wifey
        ${SRC}/pilot.c
        ${SRC}/wifey.c
)
find_library(LIBPCAP libpcap.so)
find_path(SYSDEPS pcap.h)
message(STATUS "pcap library: ${LIBPCAP}")
message(STATUS "pcap headers: ${SYSDEPS}")
target_link_libraries(wifey ${LIBPCAP})
target_include_directories(wifey PRIVATE ${SYSDEPS})
target_include_directories(wifey PRIVATE ${DEPS})