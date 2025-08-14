cmake_minimum_required(VERSION 3.11)

project(blackbox
    VERSION 0.0.1)

include(FetchContent)
#-----------------------------------------------------------------------
#
#-----------------------------------------------------------------------
FetchContent_Declare(
    spdlog
    GIT_REPOSITORY https://github.com/gabime/spdlog.git
    GIT_TAG v1.12.0
    GIT_SHALLOW ON
)
FetchContent_MakeAvailable(spdlog)
# #-----------------------------------------------------------------------
# #
# #-----------------------------------------------------------------------
# FetchContent_Declare(
#     CLI11
#     GIT_REPOSITORY https://github.com/CLIUtils/CLI11.git
#     GIT_TAG v2.5.0
#     GIT_SHALLOW ON
# )
# FetchContent_MakeAvailable(CLI11)

include_directories(
    "${spdlog_SOURCE_DIR}/include"
#     "${CLI11_SOURCE_DIR}/include"
)

file(GLOB MAIN_SOURCE "${PROJECT_SOURCE_DIR}/src/*.cpp")
message("${MAIN_SOURCE}")

add_executable(${PROJECT_NAME} ${MAIN_SOURCE})

# # 2c7c:0125
# set(VID "2c7c")
# set(PID "2c7c")
# set(ttyUSB "ttyUSB2")

# file(WRITE "${PROJECT_BINARY_DIR}/.gitignore" "# CMAKE generated file: DO NOT EDIT!\n*\n*.*")

# file(WRITE "${PROJECT_BINARY_DIR}/99-${PROJECT_NAME}.rules" 
#     "SUBSYSTEM==\"tty\", ATTRS{idVendor}==\"${VID}\", ATTRS{idProduct}==\"${PID}\","
#     " SYMLINK+=\"${ttyUSB}\", GROUP=\"dialout\", MODE=\"0666\""
# )

# install(FILES ${CMAKE_CURRENT_BINARY_DIR}/99-${PROJECT_NAME}.rules DESTINATION /etc/udev/rules.d/)

# install(TARGETS ${PROJECT_NAME} DESTINATION ${INSTALL_BINDIR})

# set(CPACK_PACKAGE_NAME ${PROJECT_NAME})
# set(CPACK_PACKAGE_VENDOR "Quectel Wireless Solution, Co., Ltd.")
# set(CPACK_DEBIAN_PACKAGE_MAINTAINER "Sam4uk")
# set(CPACK_PACKAGE_CONTACT "Sam4uk")# or CPACK_DEBIAN_PACKAGE_MAINTAINER)
# set(CPACK_DEBIAN_PACKAGE_DEPENDS "libc6 ") # (>= ${GLIBC_VERION})
# set(CPACK_PACKAGE_VERSION_MAJOR ${PROJECT_VERSION_MAJOR})
# set(CPACK_PACKAGE_VERSION_MINOR ${PROJECT_VERSION_MINOR})
# set(CPACK_PACKAGE_VERSION_PATCH ${PROJECT_VERSION_PATCH})

# # Автоматичне визначення архітектури для CPack
# if(CMAKE_SYSTEM_PROCESSOR MATCHES "aarch64|arm64|armv8|armv7")
#     set(CPACK_DEBIAN_PACKAGE_ARCHITECTURE "arm64")
# elseif(CMAKE_SYSTEM_PROCESSOR MATCHES "x86_64|amd64")
#     set(CPACK_DEBIAN_PACKAGE_ARCHITECTURE "amd64")
# endif()

# set(CPACK_PACKAGE_VERSION "${PROJECT_VERSION_MAJOR}.${PROJECT_VERSION_MINOR}.${PROJECT_VERSION_PATCH}")
# set(CPACK_PACKAGE_FILE_NAME "${CPACK_PACKAGE_NAME}-${CPACK_PACKAGE_VERSION}-${CPACK_DEBIAN_PACKAGE_ARCHITECTURE}")
# set(CPACK_PACKAGE_DESCRIPTION_SUMMARY ${PROJECT_DESCRIPTION})
# set(CPACK_PACKAGE_HOMEPAGE_URL ${PROJECT_HOMEPAGE_URL})


# include(CPack)

# sudo udevadm control --reload-rules
# sudo udevadm trigger

file(WRITE "${PROJECT_BINARY_DIR}/.gitignore" "*\n*.*\n")