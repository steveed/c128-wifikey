cmake_minimum_required(VERSION 3.16)
include($ENV{IDF_PATH}/tools/cmake/project.cmake)
# the project name is in every app image, and an update refuses any other (main/ota.c): the
# board build has its own, so neither build can be updated with the other's app
if(BOARD STREQUAL "wifikey")
    project(c128-wifikey-board)
else()
    project(c128-wifikey)
endif()
