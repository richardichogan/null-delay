cmake_minimum_required(VERSION 3.15)

project(SimpleDelayVST VERSION 1.0.0)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Add JUCE
# Option 1: If JUCE is installed via FetchContent or as a submodule
# Uncomment and adjust the following if using FetchContent:
# include(FetchContent)
# FetchContent_Declare(
#     JUCE
#     GIT_REPOSITORY https://github.com/juce-framework/JUCE.git
#     GIT_TAG 7.0.9
# )
# FetchContent_MakeAvailable(JUCE)

# Option 2: If JUCE is installed locally, set JUCE_DIR
# Example: set(JUCE_DIR "/path/to/JUCE")
# add_subdirectory(${JUCE_DIR} JUCE)

# For now, assume JUCE is in a subdirectory called "JUCE"
if(EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/JUCE/CMakeLists.txt")
    add_subdirectory(JUCE)
else()
    message(FATAL_ERROR "JUCE not found. Please download JUCE and place it in the JUCE subdirectory, or adjust the path in CMakeLists.txt")
endif()

# Plugin settings
set(PLUGIN_NAME "SimpleDelay")
set(PLUGIN_CODE "Sdly")  # 4-character unique identifier
set(PLUGIN_MANUFACTURER_CODE "RHog")  # 4-character manufacturer code
set(COMPANY_NAME "Your Company")
set(COMPANY_WEBSITE "www.yourcompany.com")

# Source files
set(SOURCES
    Source/PluginProcessor.cpp
    Source/PluginEditor.cpp
    Source/DSP/DelayLine.cpp
)

set(HEADERS
    Source/PluginProcessor.h
    Source/PluginEditor.h
    Source/DSP/DelayLine.h
)

# Create the plugin target
juce_add_plugin(${PROJECT_NAME}
    COMPANY_NAME "${COMPANY_NAME}"
    IS_SYNTH FALSE
    NEEDS_MIDI_INPUT FALSE
    NEEDS_MIDI_OUTPUT FALSE
    IS_MIDI_EFFECT FALSE
    EDITOR_WANTS_KEYBOARD_FOCUS FALSE
    COPY_PLUGIN_AFTER_BUILD TRUE
    PLUGIN_MANUFACTURER_CODE ${PLUGIN_MANUFACTURER_CODE}
    PLUGIN_CODE ${PLUGIN_CODE}
    FORMATS VST3 AU Standalone
    PRODUCT_NAME "${PLUGIN_NAME}"
    COMPANY_WEBSITE "${COMPANY_WEBSITE}"
    BUNDLE_ID "com.yourcompany.simpledelay"
)

# Add source files to target
target_sources(${PROJECT_NAME}
    PRIVATE
        ${SOURCES}
        ${HEADERS}
)

# Compiler definitions
target_compile_definitions(${PROJECT_NAME}
    PUBLIC
        JUCE_WEB_BROWSER=0
        JUCE_USE_CURL=0
        JUCE_VST3_CAN_REPLACE_VST2=0
        JUCE_DISPLAY_SPLASH_SCREEN=0
        JUCE_REPORT_APP_USAGE=0
)

# Link JUCE modules
target_link_libraries(${PROJECT_NAME}
    PRIVATE
        juce::juce_audio_basics
        juce::juce_audio_devices
        juce::juce_audio_formats
        juce::juce_audio_plugin_client
        juce::juce_audio_processors
        juce::juce_audio_utils
        juce::juce_core
        juce::juce_data_structures
        juce::juce_dsp
        juce::juce_events
        juce::juce_graphics
        juce::juce_gui_basics
        juce::juce_gui_extra
    PUBLIC
        juce::juce_recommended_config_flags
        juce::juce_recommended_lto_flags
        juce::juce_recommended_warning_flags
)
