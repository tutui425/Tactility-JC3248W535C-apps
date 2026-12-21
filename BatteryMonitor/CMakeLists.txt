cmake_minimum_required(VERSION 3.20)

include($ENV{IDF_PATH}/tools/cmake/project.cmake)

if (DEFINED ENV{TACTILITY_SDK_PATH})
    set(TACTILITY_SDK_PATH $ENV{TACTILITY_SDK_PATH})
else()
    message(FATAL_ERROR "TACTILITY_SDK_PATH must point to the Tactility v0.7.0 SDK")
endif()

include("${TACTILITY_SDK_PATH}/TactilitySDK.cmake")
set(EXTRA_COMPONENT_DIRS
    ${TACTILITY_SDK_PATH}
    ${TACTILITY_SDK_PATH}/Modules
    ${TACTILITY_SDK_PATH}/Drivers
)

project(BatteryMonitor)
tactility_project(BatteryMonitor)
