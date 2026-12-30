cmake_minimum_required(VERSION 3.15)

project(NullDelay VERSION 1.1.0)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

if(NOT EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/JUCE/CMakeLists.txt")
    message(FATAL_ERROR "JUCE is missing. Run: git submodule update --init")
endif()
add_subdirectory(JUCE)

juce_add_plugin(NullDelay
    COMPANY_NAME "Null Invocation"
    BUNDLE_ID "com.nullinvocation.nulldelay"
    PLUGIN_MANUFACTURER_CODE RHog
    PLUGIN_CODE Sdly
    FORMATS AU VST3 Standalone
    PRODUCT_NAME "Null Delay"
    COPY_PLUGIN_AFTER_BUILD TRUE
    VST3_CATEGORIES "Fx" "Delay"
)

juce_add_binary_data(NullFonts
    HEADER_NAME NullFonts.h
    NAMESPACE NullFonts
    SOURCES
        Source/look/fonts/HankenLight.ttf
        Source/look/fonts/HankenRegular.ttf
        Source/look/fonts/HankenMedium.ttf
)

target_sources(NullDelay
    PRIVATE
        Source/PluginProcessor.cpp
        Source/PluginEditor.cpp
        Source/DSP/DelayEngine.cpp
)

target_compile_definitions(NullDelay
    PUBLIC
        JUCE_WEB_BROWSER=0
        JUCE_USE_CURL=0
        JUCE_VST3_CAN_REPLACE_VST2=0
)

target_link_libraries(NullDelay
    PRIVATE
        juce::juce_audio_utils
        NullFonts
    PUBLIC
        juce::juce_recommended_config_flags
        juce::juce_recommended_lto_flags
        juce::juce_recommended_warning_flags
)

# Measures the sound: build this, then run it
add_executable(DelayEngineTest EXCLUDE_FROM_ALL tests/DelayEngineTest.cpp Source/DSP/DelayEngine.cpp)
target_compile_definitions(DelayEngineTest PRIVATE JUCE_STANDALONE_APPLICATION=1 JUCE_WEB_BROWSER=0 JUCE_USE_CURL=0)
target_link_libraries(DelayEngineTest PRIVATE juce::juce_audio_basics)
