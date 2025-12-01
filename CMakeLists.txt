cmake_minimum_required(VERSION 3.15)

project(AlternaFX VERSION 1.0.0)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Add JUCE as a subdirectory
# You can either:
# 1. Clone JUCE into the project: git clone https://github.com/juce-framework/JUCE.git
# 2. Or use FetchContent to download it automatically (uncomment below)

# Option 1: Manual JUCE (assumes JUCE folder exists)
# add_subdirectory(JUCE)

# Option 2: Automatic fetch (recommended)
include(FetchContent)
FetchContent_Declare(
    JUCE
    GIT_REPOSITORY https://github.com/juce-framework/JUCE.git
    GIT_TAG 7.0.12
)
FetchContent_MakeAvailable(JUCE)

# Define the plugin
juce_add_plugin(AlternaFX
    COMPANY_NAME "YourCompany"
    IS_SYNTH FALSE
    NEEDS_MIDI_INPUT FALSE
    NEEDS_MIDI_OUTPUT FALSE
    IS_MIDI_EFFECT FALSE
    EDITOR_WANTS_KEYBOARD_FOCUS FALSE
    COPY_PLUGIN_AFTER_BUILD TRUE
    PLUGIN_MANUFACTURER_CODE Altn
    PLUGIN_CODE Alfx
    FORMATS AU VST3
    PRODUCT_NAME "AlternaFX")

# Add source files
target_sources(AlternaFX
    PRIVATE
        Source/PluginEditor.cpp
        Source/PluginProcessor.cpp
        Source/PluginEditor.h
        Source/PluginProcessor.h
        Source/FXSlot.h
        Source/PassthroughFX.h)

# Add compile definitions
target_compile_definitions(AlternaFX
    PUBLIC
        JUCE_WEB_BROWSER=0
        JUCE_USE_CURL=0
        JUCE_VST3_CAN_REPLACE_VST2=0)

# Link JUCE modules
target_link_libraries(AlternaFX
    PRIVATE
        juce::juce_audio_utils
    PUBLIC
        juce::juce_recommended_config_flags
        juce::juce_recommended_lto_flags
        juce::juce_recommended_warning_flags)
