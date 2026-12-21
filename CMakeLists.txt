cmake_minimum_required(VERSION 3.16)

project(jimwas-hotkey-privacy VERSION 1.0.0 LANGUAGES C)

set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)

# Use local obs-studio headers + installed OBS.app libraries on macOS when present,
# otherwise fall back to standard CMake find_package().
set(OBS_LOCAL_HEADERS "${CMAKE_CURRENT_SOURCE_DIR}/deps/obs-studio")
set(OBS_APP_FRAMEWORKS "/Applications/OBS.app/Contents/Frameworks")

add_library(${PROJECT_NAME} MODULE
    src/plugin-main.c
)

if(APPLE AND EXISTS "${OBS_LOCAL_HEADERS}/libobs/obs-module.h"
         AND EXISTS "${OBS_LOCAL_HEADERS}/frontend/api/obs-frontend-api.h"
         AND EXISTS "${OBS_APP_FRAMEWORKS}/libobs.framework/libobs"
         AND EXISTS "${OBS_APP_FRAMEWORKS}/obs-frontend-api.dylib")
    message(STATUS "Using OBS headers from ${OBS_LOCAL_HEADERS} and libraries from ${OBS_APP_FRAMEWORKS}")
    target_include_directories(${PROJECT_NAME} PRIVATE
        "${OBS_LOCAL_HEADERS}/libobs"
        "${OBS_LOCAL_HEADERS}/frontend/api"
        "${CMAKE_CURRENT_SOURCE_DIR}/deps/obs-generated"
        "/opt/homebrew/include"
    )
    target_link_libraries(${PROJECT_NAME} PRIVATE
        "${OBS_APP_FRAMEWORKS}/libobs.framework/libobs"
        "${OBS_APP_FRAMEWORKS}/obs-frontend-api.dylib"
    )
else()
    find_package(libobs REQUIRED)
    find_package(obs-frontend-api REQUIRED)
    target_link_libraries(${PROJECT_NAME} PRIVATE
        OBS::libobs
        OBS::obs-frontend-api
    )
endif()

target_compile_definitions(${PROJECT_NAME}
    PRIVATE
        PLUGIN_NAME="${PROJECT_NAME}"
        PLUGIN_VERSION="${PROJECT_VERSION}"
)

if(APPLE)
    set_target_properties(${PROJECT_NAME} PROPERTIES
        BUNDLE TRUE
        BUNDLE_EXTENSION "plugin"
        PREFIX ""
        MACOSX_BUNDLE_BUNDLE_NAME "${PROJECT_NAME}"
        MACOSX_BUNDLE_GUI_IDENTIFIER "com.jimwas.obs.hotkey-privacy"
        MACOSX_BUNDLE_BUNDLE_VERSION "${PROJECT_VERSION}"
        MACOSX_BUNDLE_SHORT_VERSION_STRING "${PROJECT_VERSION}"
        MACOSX_BUNDLE_INFO_STRING "Toggle macOS Screen Capture visibility with a hotkey"
    )

    # Copy locale files into the macOS .plugin bundle Resources/locale directory.
    add_custom_command(TARGET ${PROJECT_NAME} POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_directory
            "${CMAKE_CURRENT_SOURCE_DIR}/data"
            "$<TARGET_BUNDLE_CONTENT_DIR:${PROJECT_NAME}>/Resources"
        COMMENT "Copying plugin data/locale files into bundle"
    )
endif()

# Install target (macOS user plugins directory by default when installing locally).
if(APPLE)
    install(TARGETS ${PROJECT_NAME}
        LIBRARY DESTINATION "$ENV{HOME}/Library/Application Support/obs-studio/plugins"
        BUNDLE DESTINATION "$ENV{HOME}/Library/Application Support/obs-studio/plugins"
    )
endif()
