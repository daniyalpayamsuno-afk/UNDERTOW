cmake_minimum_required(VERSION 3.22)
project(Undertow VERSION 1.0.0 LANGUAGES C CXX)

include(CTest)
option(UNDERTOW_DSP_ONLY "Configure only the dependency-free DSP check" OFF)
if(BUILD_TESTING)
    add_executable(UndertowDSPCheck Tests/ReverseCheck.cpp)
    target_compile_features(UndertowDSPCheck PRIVATE cxx_std_17)
    add_test(NAME UndertowDSPCheck COMMAND UndertowDSPCheck)
endif()
if(UNDERTOW_DSP_ONLY)
    return()
endif()

include(FetchContent)
FetchContent_Declare(JUCE
    GIT_REPOSITORY https://github.com/juce-framework/JUCE.git
    GIT_TAG 8.0.12
    GIT_SHALLOW TRUE)
FetchContent_MakeAvailable(JUCE)

set(formats VST3)
if(APPLE)
    list(APPEND formats AU)
endif()
juce_add_plugin(Undertow
    COMPANY_NAME "D.A PRODUCTION"
    BUNDLE_ID com.daproduction.undertow
    PLUGIN_MANUFACTURER_CODE DaPr
    PLUGIN_CODE Undt
    PRODUCT_NAME "UNDERTOW"
    FORMATS ${formats}
    VST3_CATEGORIES Fx Delay
    AU_MAIN_TYPE kAudioUnitType_Effect
    COPY_PLUGIN_AFTER_BUILD FALSE)

juce_add_binary_data(VortexArt SOURCES
    Assets/panel.png Assets/knob.png Assets/socket.png
    Assets/smallsocket.png Assets/smallknob.png Assets/button.png)
set_target_properties(VortexArt PROPERTIES POSITION_INDEPENDENT_CODE ON)
target_sources(Undertow PRIVATE Source/Undertow.cpp)
target_compile_features(Undertow PRIVATE cxx_std_17)
target_compile_definitions(Undertow PRIVATE
    JUCE_WEB_BROWSER=0 JUCE_USE_CURL=0 JUCE_VST3_CAN_REPLACE_VST2=0)
target_link_libraries(Undertow PRIVATE VortexArt juce::juce_audio_utils
    juce::juce_recommended_config_flags juce::juce_recommended_warning_flags)

