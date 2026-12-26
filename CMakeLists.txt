cmake_minimum_required(VERSION 3.22)
project(MelodyPro VERSION 0.1.0 LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
# Runtime estático: el usuario final no necesita instalar el redistribuible de Visual C++.
set(CMAKE_MSVC_RUNTIME_LIBRARY "MultiThreaded$<$<CONFIG:Debug>:Debug>")

option(MELODYPRO_TESTS "Compilar las pruebas automáticas" ON)
set(MELODYPRO_JUCE_DIR "" CACHE PATH "Carpeta local de JUCE (vacío = descargar)")

if(MELODYPRO_JUCE_DIR)
    add_subdirectory("${MELODYPRO_JUCE_DIR}" juce EXCLUDE_FROM_ALL)
else()
    include(FetchContent)
    FetchContent_Declare(JUCE
        GIT_REPOSITORY https://github.com/juce-framework/JUCE.git
        GIT_TAG 9.0.7
        GIT_SHALLOW TRUE)
    FetchContent_MakeAvailable(JUCE)
endif()

juce_add_plugin(MelodyPro
    PRODUCT_NAME "MelodyPro"
    COMPANY_NAME "MelodyPro Audio"
    BUNDLE_ID com.melodypro.instrument
    PLUGIN_MANUFACTURER_CODE Mdyp
    PLUGIN_CODE Mpro
    FORMATS VST3 Standalone
    IS_SYNTH TRUE
    NEEDS_MIDI_INPUT TRUE
    NEEDS_MIDI_OUTPUT FALSE
    VST3_CATEGORIES Instrument Sampler
    COPY_PLUGIN_AFTER_BUILD FALSE)

target_sources(MelodyPro PRIVATE
    Source/Plugin/PluginProcessor.cpp
    Source/Plugin/PluginEditor.cpp
    Source/Engine/TestToneEngine.cpp
    Source/UserInterface/LookAndFeel.cpp
    Source/UserInterface/Panels.cpp)

target_include_directories(MelodyPro PUBLIC Source)

target_compile_definitions(MelodyPro PUBLIC
    JUCE_WEB_BROWSER=0
    JUCE_USE_CURL=0
    JUCE_VST3_CAN_REPLACE_VST2=0
    JUCE_DISPLAY_SPLASH_SCREEN=0
    $<$<PLATFORM_ID:Linux>:JUCE_ALSA=0 JUCE_USE_XRANDR=0 JUCE_USE_XINERAMA=0 JUCE_USE_XCURSOR=0 JUCE_USE_XINPUT=0 JUCE_USE_XRENDER=0>)

target_link_libraries(MelodyPro
    PRIVATE juce::juce_audio_utils juce::juce_dsp
    PUBLIC juce::juce_recommended_config_flags juce::juce_recommended_warning_flags)

if(MSVC)
    target_compile_options(MelodyPro PUBLIC /utf-8)
endif()

if(MELODYPRO_TESTS)
    enable_testing()
    juce_add_console_app(MelodyProTests)
    target_sources(MelodyProTests PRIVATE Tests/ProcessorTests.cpp)
    target_link_libraries(MelodyProTests PRIVATE MelodyPro juce::juce_audio_utils juce::juce_dsp)
    target_include_directories(MelodyProTests PRIVATE $<TARGET_PROPERTY:MelodyPro,INCLUDE_DIRECTORIES>)
    target_compile_definitions(MelodyProTests PRIVATE $<TARGET_PROPERTY:MelodyPro,COMPILE_DEFINITIONS>)
    add_test(NAME processor COMMAND MelodyProTests)
endif()
