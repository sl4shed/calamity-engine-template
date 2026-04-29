cmake_minimum_required(VERSION 3.11)

project(template-project)

set(BUILD_TARGET "NATIVE" CACHE STRING "Build target: NATIVE | PSP | EMSCRIPTEN")
set_property(CACHE BUILD_TARGET PROPERTY STRINGS NATIVE PSP EMSCRIPTEN)

add_executable(${PROJECT_NAME}
        main.cpp
)

# Link Calamity Engine
include(FetchContent)
target_include_directories(${PROJECT_NAME} PUBLIC
        $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}>
        $<INSTALL_INTERFACE:include>
)

FetchContent_Declare(
    calamity
    GIT_REPOSITORY https://github.com/sl4shed/calamity-engine.git
    GIT_TAG main   # To freeze your project to a specific version of Calamity Engine, modify the GIT_TAG to a specific commit or release tag.
)

FetchContent_MakeAvailable(calamity)
target_link_libraries(${PROJECT_NAME} PRIVATE calamity)

# Copy the assets folder to the build folder
add_custom_target(copy_assets
        COMMAND ${CMAKE_COMMAND} -E copy_directory ${CMAKE_CURRENT_LIST_DIR}/assets ${CMAKE_CURRENT_BINARY_DIR}/assets
)
add_dependencies(${PROJECT_NAME} copy_assets)

# Copy required Calamity Engine assets such as the default font.
calamity_apply_assets(${PROJECT_NAME})

# Platform specific outputs and settings
if(BUILD_TARGET STREQUAL "EMSCRIPTEN")
    set(CMAKE_RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/$<CONFIGURATION>")
    set(CMAKE_LIBRARY_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/$<CONFIGURATION>")

    target_compile_options(${PROJECT_NAME} PRIVATE -sUSE_SDL=3)
    target_link_options(${PROJECT_NAME} PRIVATE
            -sUSE_SDL=3
            -sALLOW_MEMORY_GROWTH=1
    )

    set_target_properties(${PROJECT_NAME} PROPERTIES
            OUTPUT_NAME "index"
            SUFFIX ".html"
    )
    target_link_options(${PROJECT_NAME} PRIVATE --embed-file ./assets/)
elseif(BUILD_TARGET STREQUAL "PSP")
    create_pbp_file(
            TARGET ${PROJECT_NAME}
            ICON_PATH NULL
            BACKGROUND_PATH NULL
            PREVIEW_PATH NULL
            TITLE ${PROJECT_NAME}
            VERSION 01.00
    )
endif()