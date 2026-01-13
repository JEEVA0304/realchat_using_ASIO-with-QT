cmake_minimum_required(VERSION 3.20)
project(RealChatServer)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED True)

# ASIO headers (keep your existing path)
include_directories("C:/Users/rjeev/Documents/library/asio-1.30.2/include")

# MySQL headers (keep your existing configuration)
set(MYSQL_ROOT "C:/Users/rjeev/Documents/c++/SQLC++/vcpkg/mysql-mingw/mysql-mingw64-port-master")
include_directories("${MYSQL_ROOT}/mysql-connector-c-6.1.5-src/include")
include_directories("${MYSQL_ROOT}/mysql-connector-c-6.1.5-src/build32/include")

# Define macros for Windows and ASIO
add_definitions(-D_WIN32_WINNT=0x0601)
add_definitions(-DASIO_STANDALONE)
add_definitions(-DNOMINMAX)

# Compiler flags for better error handling and optimization
set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -Wno-deprecated")

# Executables (server and console client)
add_executable(server server.cpp)
add_executable(console_client client.cpp)

# Link libraries for server (with MySQL and networking)
target_link_libraries(server
    "${MYSQL_ROOT}/lib/x64/libmysqlclient.a"
    ws2_32
    mswsock
    secur32
    crypt32
    wldap32
)

# Link libraries for console client (networking only)
target_link_libraries(console_client
    ws2_32
    mswsock
)

# Copy MySQL DLL to build directory after server build
add_custom_command(TARGET server POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_if_different
    "${MYSQL_ROOT}/lib/x64/liblibmysql.dll"
    $<TARGET_FILE_DIR:server>
)

# Print server build information
message(STATUS "RealChat Server configured successfully!")
message(STATUS "ASIO path: C:/Users/rjeev/Documents/library/asio-1.30.2/include")
message(STATUS "MySQL path: ${MYSQL_ROOT}")
message(STATUS "Building: server, console_client")
