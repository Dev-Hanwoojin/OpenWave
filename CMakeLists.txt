cmake_minimum_required(VERSION 3.22)

project(Openwave VERSION 0.2.0)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include(FetchContent)
FetchContent_Declare(
    JUCE
    GIT_REPOSITORY https://github.com/juce-framework/JUCE.git
    GIT_TAG        8.0.14
    GIT_SHALLOW    TRUE
)
FetchContent_MakeAvailable(JUCE)

juce_add_plugin(Openwave
    COMPANY_NAME "WooJin Han"
    IS_SYNTH TRUE
    NEEDS_MIDI_INPUT TRUE
    NEEDS_MIDI_OUTPUT FALSE
    IS_MIDI_EFFECT FALSE
    EDITOR_WANTS_KEYBOARD_FOCUS FALSE
    COPY_PLUGIN_AFTER_BUILD TRUE
    PLUGIN_MANUFACTURER_CODE Mcmp
    PLUGIN_CODE Opwv
    FORMATS AU VST3 Standalone
    PRODUCT_NAME "Openwave")

target_sources(Openwave
    PRIVATE
        Source/PluginProcessor.cpp
        Source/PluginEditor.cpp
        Source/LfoShapeEditor.cpp
        Source/EnvelopeEditor.cpp
        Source/PresetManager.cpp
        Source/FxSlotComponent.cpp)

target_compile_definitions(Openwave
    PUBLIC
        JUCE_WEB_BROWSER=0
        JUCE_USE_CURL=0
        JUCE_VST3_CAN_REPLACE_VST2=0
        JUCE_DISPLAY_SPLASH_SCREEN=0)

target_link_libraries(Openwave
    PRIVATE
        juce::juce_audio_utils
        juce::juce_audio_formats
        juce::juce_dsp
    PUBLIC
        juce::juce_recommended_config_flags
        juce::juce_recommended_lto_flags
        juce::juce_recommended_warning_flags)

# Steinberg's ASIO SDK can't be redistributed in this repo (separate license from
# steinberg.net), so ASIO support is optional: point ASIO_SDK_DIR at a local copy to
# enable it. Without it, the Standalone app falls back to WASAPI/DirectSound.
set(ASIO_SDK_DIR "${CMAKE_CURRENT_SOURCE_DIR}/ASIO-SDK_2.3.4_2025-10-15/ASIOSDK" CACHE PATH
    "Path to a local Steinberg ASIO SDK checkout (optional)")

if(EXISTS "${ASIO_SDK_DIR}/common/iasiodrv.h")
    message(STATUS "ASIO SDK found at ${ASIO_SDK_DIR} - enabling ASIO support")
    target_compile_definitions(Openwave PUBLIC JUCE_ASIO=1)
    target_include_directories(Openwave PRIVATE "${ASIO_SDK_DIR}/common")
else()
    message(STATUS "ASIO SDK not found at ${ASIO_SDK_DIR} - building without ASIO support")
endif()
