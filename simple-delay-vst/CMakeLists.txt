cmake_minimum_required(VERSION 3.15)

project(SimpleDelayVST VERSION 1.0)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# JUCE
set(JUCE_DIR "path/to/JUCE") # Update this path to your JUCE directory
list(APPEND CMAKE_PREFIX_PATH "${JUCE_DIR}")

find_package(JUCE REQUIRED COMPONENTS
    juce_audio_basics
    juce_audio_processors
    juce_audio_utils
    juce_core
    juce_gui_basics
)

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
juce_add_plugin(SimpleDelayVST
    COMPANY_NAME "YourCompany"
    VERSION "1.0.0"
    PLUGIN_NAME "Simple Delay VST"
    PLUGIN_TYPE AudioProcessor
    FORMATS VST3
)

target_sources(SimpleDelayVST
    PRIVATE ${SOURCES} ${HEADERS}
)

# Link JUCE modules
target_link_libraries(SimpleDelayVST
    PRIVATE
        JUCE::juce_audio_basics
        JUCE::juce_audio_processors
        JUCE::juce_audio_utils
        JUCE::juce_core
        JUCE::juce_gui_basics
)

# Set the output directory for the plugin
set_target_properties(SimpleDelayVST PROPERTIES
    BUNDLE TRUE
    OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/bin"
)

# Add any additional configurations or settings as needed
