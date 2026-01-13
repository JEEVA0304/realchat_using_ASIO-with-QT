cmake_minimum_required(VERSION 3.20)
project(RealChatGUI)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED True)

# Find Qt6 packages
find_package(Qt6 REQUIRED COMPONENTS Core Widgets Network)

# Enable Qt's MOC (Meta-Object Compiler)
set(CMAKE_AUTOMOC ON)

# Source files
set(SOURCES
    main.cpp
    ChatWindow.cpp
    LoginDialog.cpp
    NetworkManager.cpp
    MessageModel.cpp
    MessageDelegate.cpp
)

set(HEADERS
    ChatWindow.h
    LoginDialog.h
    NetworkManager.h
    MessageModel.h
    MessageDelegate.h
)

# Create executable
add_executable(realchat_gui ${SOURCES} ${HEADERS})

# Link Qt libraries
target_link_libraries(realchat_gui 
    Qt6::Core 
    Qt6::Widgets 
    Qt6::Network
)

# Windows-specific settings
if(WIN32)
    set_target_properties(realchat_gui PROPERTIES
        WIN32_EXECUTABLE TRUE
    )
endif()
