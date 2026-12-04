add_subdirectory(common)
add_subdirectory(client)
add_subdirectory(session)

add_executable(
    aether_client
    main.cpp
)

target_link_libraries(
    aether_client
    PRIVATE
        client_session
        tcp_client   
)