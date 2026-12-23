cmake_minimum_required(VERSION 3.22)
project(PastelBloom VERSION 0.1.0)

# Point this at your JUCE checkout, or configure with -DJUCE_DIR=...
add_subdirectory("${JUCE_DIR}" JUCE)

juce_add_plugin(PastelBloom
    COMPANY_NAME "Shadow Cabinet Audio"
    BUNDLE_ID "audio.shadowcabinet.pastelbloom"
    PLUGIN_MANUFACTURER_CODE ShCa
    PLUGIN_CODE Pb01
    FORMATS VST3
    PRODUCT_NAME "Pastel Bloom"
    IS_SYNTH FALSE
    NEEDS_MIDI_INPUT FALSE
    NEEDS_MIDI_OUTPUT FALSE
    IS_MIDI_EFFECT FALSE
    EDITOR_WANTS_KEYBOARD_FOCUS FALSE
    COPY_PLUGIN_AFTER_BUILD TRUE
)

juce_generate_juce_header(PastelBloom)

target_sources(PastelBloom PRIVATE
    Source/PluginProcessor.cpp
    Source/PluginProcessor.h
    Source/PluginEditor.cpp
    Source/PluginEditor.h
)

target_compile_features(PastelBloom PRIVATE cxx_std_17)
target_compile_definitions(PastelBloom PUBLIC
    JUCE_WEB_BROWSER=0
    JUCE_USE_CURL=0
    JUCE_VST3_CAN_REPLACE_VST2=0
)

target_link_libraries(PastelBloom PRIVATE
    juce::juce_audio_utils
    juce::juce_dsp
    PUBLIC juce::juce_recommended_config_flags
           juce::juce_recommended_lto_flags
           juce::juce_recommended_warning_flags
)
