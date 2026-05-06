/*
  ==============================================================================

    This file contains the basic framework code for a JUCE plugin processor.

  ==============================================================================
*/

#pragma once

#include <JuceHeader.h>
#include <random>     // For std::random_device, std::mt19937, etc.
#include <cmath>      // For std::tanh, std::log, std::exp
#include <mutex>

//==============================================================================
/**
*/
class NewProjectAudioProcessor  : public juce::AudioProcessor
{
public:
    //==============================================================================
    NewProjectAudioProcessor();
    ~NewProjectAudioProcessor() override;

    static juce::AudioProcessorValueTreeState::ParameterLayout createParameterLayout();

    //==============================================================================
    void prepareToPlay (double sampleRate, int samplesPerBlock) override;
    void releaseResources() override;

   #ifndef JucePlugin_PreferredChannelConfigurations
    bool isBusesLayoutSupported (const BusesLayout& layouts) const override;
   #endif

    void processBlock (juce::AudioBuffer<float>&, juce::MidiBuffer&) override;

    //==============================================================================
    juce::AudioProcessorEditor* createEditor() override;
    bool hasEditor() const override;

    //==============================================================================
    const juce::String getName() const override;

    bool acceptsMidi() const override;
    bool producesMidi() const override;
    bool isMidiEffect() const override;
    double getTailLengthSeconds() const override;

    //==============================================================================
    int getNumPrograms() override;
    int getCurrentProgram() override;
    void setCurrentProgram (int index) override;
    const juce::String getProgramName (int index) override;
    void changeProgramName (int index, const juce::String& newName) override;

    //==============================================================================
    void getStateInformation (juce::MemoryBlock& destData) override;
    void setStateInformation (const void* data, int sizeInBytes) override;

    // Snapshot API
    void saveSnapshotA();
    void saveSnapshotB();
    void loadSnapshotA();
    void loadSnapshotB();

private:
    //==============================================================================
    void updateToneFilter();

    juce::AudioProcessorValueTreeState apvts;

public:
    juce::AudioProcessorValueTreeState& getValueTreeState() { return apvts; }

private:
    std::atomic<float>* driveParam;
    std::atomic<float>* feelParam;
    std::atomic<float>* driftParam;
    std::atomic<float>* memoryParam;
    std::atomic<float>* toneParam;
    std::atomic<float>* mixParam;
    std::atomic<float>* outputGainParam;

    juce::SmoothedValue<float, juce::ValueSmoothingTypes::Linear> driveSmoothed;
    juce::SmoothedValue<float, juce::ValueSmoothingTypes::Linear> toneSmoothed;
    juce::SmoothedValue<float, juce::ValueSmoothingTypes::Linear> mixSmoothed;
    juce::SmoothedValue<float, juce::ValueSmoothingTypes::Multiplicative> outputGainSmoothed;

    // Envelope follower (fast attack, moderate release)
    float envelope = 0.0f;
    float attackCoeff = 0.0f;
    float releaseCoeff = 0.0f;

    // Memory envelope follower (fast attack, slow release)
    float memoryEnvelope = 0.0f;
    float memoryAttackCoeff = 0.0f;
    float memoryReleaseCoeff = 0.0f;

    // Slow random drift modulation (0.5–2 seconds per target update)
    float driftModulation = 0.0f;
    float driftTarget = 0.0f;
    float driftLerpFactor = 0.0f;
    int driftSampleCounter = 0;
    int driftUpdateIntervalSamples = 0;

    // Modulated drive value (computed per sample)
    float modulatedDrive = 0.0f;

    // Tone control filter
    juce::dsp::IIR::Filter<float> toneFilter;
    double currentSampleRate = 0.0;

    // Dry/wet mix: reusable dry input copy buffer to avoid allocations in processBlock
    juce::AudioBuffer<float> dryBuffer;

    // A/B snapshot storage (parameterID -> normalized value)
    juce::HashMap<juce::String, float> snapshotA;
    juce::HashMap<juce::String, float> snapshotB;
    std::mutex snapshotMutex;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (NewProjectAudioProcessor)
};
