add_library(ipc_lib
    socket/Socket.cpp
    poll/PollManager.cpp
    PacketIO.cpp
)

target_include_directories(ipc_lib PUBLIC
    ${PROJECT_SOURCE_DIR}/include
    ${PROJECT_SOURCE_DIR}/src
    ${CMAKE_CURRENT_SOURCE_DIR}
)

target_compile_options(ipc_lib PRIVATE
    -W
    -Wall
    -Wextra
)
