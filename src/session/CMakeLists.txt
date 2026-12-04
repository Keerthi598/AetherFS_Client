add_library(
    client_session
    ClientSession.cpp
)

target_include_directories(
    client_session
    PUBLIC
        ${CMAKE_SOURCE_DIR}/include/session
)

target_link_libraries(
    client_session
    PUBLIC
        tcp_client   
        protocol_lib
)