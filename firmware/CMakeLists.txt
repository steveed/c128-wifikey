cmake_minimum_required(VERSION 3.16)
include($ENV{IDF_PATH}/tools/cmake/project.cmake)
# the project name is in every app image, and an update refuses any other (main/ota.c)
project(c128-wifikey)
