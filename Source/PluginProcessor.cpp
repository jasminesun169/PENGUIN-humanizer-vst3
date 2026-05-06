/*
  ==============================================================================

    This file contains the basic framework code for a JUCE plugin processor.

  ==============================================================================
*/

#include "PluginProcessor.h"
#include "PluginEditor.h"
#include <random>

//==============================================================================
NewProjectAudioProcessor::NewProjectAudioProcessor()
#ifndef JucePlugin_PreferredChannelConfigurations
     : AudioProcessor (BusesProperties()
                     #if ! JucePlugin_IsMidiEffect
                      #if ! JucePlugin_IsSynth
                       .withInput  ("Input",  juce::AudioChannelSet::stereo(), true)
                      #endif
                       .withOutput ("Output", juce::AudioChannelSet::stereo(), true)
                     #endif
                       )
#endif
     , apvts(*this, nullptr, "PARAMETERS", createParameterLayout())
{
    driveParam = apvts.getRawParameterValue("drive");
    feelParam = apvts.getRawParameterValue("feel");
    driftParam = apvts.getRawParameterValue("drift");
    memoryParam = apvts.getRawParameterValue("memory");
    toneParam = apvts.getRawParameterValue("tone");
    mixParam = apvts.getRawParameterValue("mix");
    outputGainParam = apvts.getRawParameterValue("outputGain");
}

NewProjectAudioProcessor::~NewProjectAudioProcessor()
{
}

//==============================================================================
const juce::String NewProjectAudioProcessor::getName() const
{
    return JucePlugin_Name;
}

bool NewProjectAudioProcessor::acceptsMidi() const
{
   #if JucePlugin_WantsMidiInput
    return true;
   #else
    return false;
   #endif
}

bool NewProjectAudioProcessor::producesMidi() const
{
   #if JucePlugin_ProducesMidiOutput
    return true;
   #else
    return false;
   #endif
}

bool NewProjectAudioProcessor::isMidiEffect() const
{
   #if JucePlugin_IsMidiEffect
    return true;
   #else
    return false;
   #endif
}

double NewProjectAudioProcessor::getTailLengthSeconds() const
{
    return 0.0;
}

int NewProjectAudioProcessor::getNumPrograms()
{
    return 1;   // NB: some hosts don't cope very well if you tell them there are 0 programs,
                // so this should be at least 1, even if you're not really implementing programs.
}

int NewProjectAudioProcessor::getCurrentProgram()
{
    return 0;
}

void NewProjectAudioProcessor::setCurrentProgram (int index)
{
    (void)index;
}

const juce::String NewProjectAudioProcessor::getProgramName (int index)
{
    (void)index;
    return {};
}

void NewProjectAudioProcessor::changeProgramName (int index, const juce::String& newName)
{
    (void)index;
    (void)newName;
}

//==============================================================================
void NewProjectAudioProcessor::prepareToPlay (double sampleRate, int samplesPerBlock)
{
    // Initialize smoothed values
    driveSmoothed.setCurrentAndTargetValue(driveParam->load());
    driveSmoothed.reset(sampleRate, 0.05);

    toneSmoothed.setCurrentAndTargetValue(toneParam->load());
    toneSmoothed.reset(sampleRate, 0.05);

    mixSmoothed.setCurrentAndTargetValue(mixParam->load());
    mixSmoothed.reset(sampleRate, 0.05);

    outputGainSmoothed.setCurrentAndTargetValue(outputGainParam->load());
    outputGainSmoothed.reset(sampleRate, 0.05);

    // Initialize envelope follower coefficients
    // Attack: 5 ms, Release: 50 ms
    const float attackTime = 0.005f;  // 5 ms
    const float releaseTime = 0.05f;  // 50 ms
    attackCoeff = 1.0f - std::exp(-1.0f / (attackTime * static_cast<float>(sampleRate)));
    releaseCoeff = 1.0f - std::exp(-1.0f / (releaseTime * static_cast<float>(sampleRate)));

    // Reset envelope
    envelope = 0.0f;

    // Initialize memory envelope follower coefficients
    // Attack: 5 ms (fast to track), Release: 150 ms (slow decay)
    const float memoryAttackTime = 0.005f;   // 5 ms
    const float memoryReleaseTime = 0.15f;   // 150 ms
    memoryAttackCoeff = 1.0f - std::exp(-1.0f / (memoryAttackTime * static_cast<float>(sampleRate)));
    memoryReleaseCoeff = 1.0f - std::exp(-1.0f / (memoryReleaseTime * static_cast<float>(sampleRate)));

    // Reset memory envelope
    memoryEnvelope = 0.0f;

    // Initialize drift modulation
    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_real_distribution<> dis(-1.0, 1.0);
    std::uniform_real_distribution<> timeDis(0.5, 2.0);

    // Generate initial random target
    driftTarget = static_cast<float>(dis(gen));
    driftModulation = driftTarget;

    // Set initial update interval (0.5-2 seconds)
    double updateIntervalSeconds = timeDis(gen);
    driftUpdateIntervalSamples = static_cast<int>(sampleRate * updateIntervalSeconds);
    driftSampleCounter = driftUpdateIntervalSamples;
    driftLerpFactor = 1.0f / static_cast<float>(driftUpdateIntervalSamples);

    // Initialize tone control filter
    currentSampleRate = sampleRate;
    updateToneFilter();
}

void NewProjectAudioProcessor::updateToneFilter()
{
    // Map tone parameter (-1 to 1) to cutoff frequency
    // -1.0 (warm) = 200 Hz, 0.0 (neutral) = 2000 Hz, 1.0 (bright) = 12000 Hz
    float toneValue = toneSmoothed.getCurrentValue();
    float normalizedTone = (toneValue + 1.0f) * 0.5f;  // Map -1..1 to 0..1
    
    // Exponential mapping for more natural tone control
    float logMin = std::log(200.0f);
    float logMax = std::log(12000.0f);
    float cutoffFrequency = std::exp(logMin + (logMax - logMin) * normalizedTone);
    
    // Update filter coefficients for lowpass
    *toneFilter.coefficients = *juce::dsp::IIR::Coefficients<float>::makeLowPass(
        currentSampleRate,
        cutoffFrequency
    );
}

static const juce::StringArray abSnapshotParameterIDs = {
    "drive",
    "feel",
    "drift",
    "memory",
    "tone",
    "mix",
    "outputGain"
};

void NewProjectAudioProcessor::saveSnapshotA()
{
    std::lock_guard<std::mutex> lock(snapshotMutex);
    snapshotA.clear();

    for (int i = 0; i < abSnapshotParameterIDs.size(); ++i)
    {
        auto id = abSnapshotParameterIDs[i];
        if (auto* param = apvts.getParameter(id))
            snapshotA.set(id, param->getValue());
    }
}

void NewProjectAudioProcessor::saveSnapshotB()
{
    std::lock_guard<std::mutex> lock(snapshotMutex);
    snapshotB.clear();

    for (int i = 0; i < abSnapshotParameterIDs.size(); ++i)
    {
        auto id = abSnapshotParameterIDs[i];
        if (auto* param = apvts.getParameter(id))
            snapshotB.set(id, param->getValue());
    }
}

void NewProjectAudioProcessor::loadSnapshotA()
{
    std::lock_guard<std::mutex> lock(snapshotMutex);

    for (int i = 0; i < abSnapshotParameterIDs.size(); ++i)
    {
        auto parameterID = abSnapshotParameterIDs[i];
        if (! snapshotA.contains(parameterID))
            continue;

        float value = snapshotA[parameterID];
        if (auto* param = apvts.getParameter(parameterID))
            param->setValueNotifyingHost(value);
    }
}

void NewProjectAudioProcessor::loadSnapshotB()
{
    std::lock_guard<std::mutex> lock(snapshotMutex);

    for (int i = 0; i < abSnapshotParameterIDs.size(); ++i)
    {
        auto parameterID = abSnapshotParameterIDs[i];
        if (! snapshotB.contains(parameterID))
            continue;

        float value = snapshotB[parameterID];
        if (auto* param = apvts.getParameter(parameterID))
            param->setValueNotifyingHost(value);
    }
}

void NewProjectAudioProcessor::releaseResources()
{
    // When playback stops, you can use this as an opportunity to free up any
    // spare memory, etc.
}

#ifndef JucePlugin_PreferredChannelConfigurations
bool NewProjectAudioProcessor::isBusesLayoutSupported (const BusesLayout& layouts) const
{
  #if JucePlugin_IsMidiEffect
    juce::ignoreUnused (layouts);
    return true;
  #else
    // This is the place where you check if the layout is supported.
    // In this template code we only support mono or stereo.
    // Some plugin hosts, such as certain GarageBand versions, will only
    // load plugins that support stereo bus layouts.
    if (layouts.getMainOutputChannelSet() != juce::AudioChannelSet::mono()
     && layouts.getMainOutputChannelSet() != juce::AudioChannelSet::stereo())
        return false;

    // This checks if the input layout matches the output layout
   #if ! JucePlugin_IsSynth
    if (layouts.getMainOutputChannelSet() != layouts.getMainInputChannelSet())
        return false;
   #endif

    return true;
  #endif
}
#endif

void NewProjectAudioProcessor::processBlock (juce::AudioBuffer<float>& buffer, juce::MidiBuffer& midiMessages)
{
    juce::ScopedNoDenormals noDenormals;
    auto totalNumInputChannels  = getTotalNumInputChannels();
    auto totalNumOutputChannels = getTotalNumOutputChannels();

    // In case we have more outputs than inputs, this code clears any output
    // channels that didn't contain input data, (because these aren't
    // guaranteed to be empty - they may contain garbage).
    // This is here to avoid people getting screaming feedback
    // when they first compile a plugin, but obviously you don't need to keep
    // this code if your algorithm always overwrites all the output channels.
    for (auto i = totalNumInputChannels; i < totalNumOutputChannels; ++i)
        buffer.clear (i, 0, buffer.getNumSamples());

    // Update smoothed values
    driveSmoothed.setTargetValue(*driveParam);
    toneSmoothed.setTargetValue(*toneParam);
    mixSmoothed.setTargetValue(*mixParam);
    outputGainSmoothed.setTargetValue(*outputGainParam);

    // Update tone filter cutoff frequency
    updateToneFilter();

    // Prepare dry buffer without per-block heap allocations (reuse)
    const int numSamples = buffer.getNumSamples();
    if (dryBuffer.getNumChannels() != totalNumInputChannels || dryBuffer.getNumSamples() != numSamples)
        dryBuffer.setSize (static_cast<int>(totalNumInputChannels), numSamples, false, false, true);

    dryBuffer.makeCopyOf (buffer);

    static thread_local std::mt19937 randomEngine { std::random_device{}() };
    std::uniform_real_distribution<float> driftDist(-1.0f, 1.0f);
    std::uniform_real_distribution<float> driftTimeDist(0.5f, 2.0f);

    for (int channel = 0; channel < totalNumInputChannels; ++channel)
    {
        auto* channelData = buffer.getWritePointer (channel);
        auto* dryData = dryBuffer.getReadPointer (channel);

        // Get next smoothed parameter values once per channel (conserves filter/drive stability per original design)
        const float drive = driveSmoothed.getNextValue();
        const float tone = toneSmoothed.getNextValue();
        const float mix = mixSmoothed.getNextValue();
        const float outputGain = outputGainSmoothed.getNextValue();

        const float invMix = 1.0f - mix;
        const float releaseScale = 1.0f - releaseCoeff;
        const float memoryReleaseScale = 1.0f - memoryReleaseCoeff;

        const float drift = driftParam->load();
        const float memory = memoryParam->load();

        float env = envelope;
        float memEnv = memoryEnvelope;
        float localDriftMod = driftModulation;
        float localDriftTarget = driftTarget;
        int localDriftCounter = driftSampleCounter;
        int localDriftInterval = driftUpdateIntervalSamples;
        float localDriftLerp = driftLerpFactor;

        for (int sample = 0; sample < numSamples; ++sample)
        {
            float inputSample = std::abs(channelData[sample]);

            float t = (localDriftInterval - localDriftCounter) * localDriftLerp;
            localDriftMod = juce::jlimit(-1.0f, 1.0f, localDriftTarget * t + localDriftMod * (1.0f - t));

            --localDriftCounter;
            if (localDriftCounter <= 0)
            {
                localDriftTarget = driftDist(randomEngine);
                double updateSeconds = driftTimeDist(randomEngine);
                localDriftInterval = static_cast<int>(currentSampleRate * updateSeconds);
                localDriftCounter = localDriftInterval;
                localDriftLerp = 1.0f / static_cast<float>(localDriftInterval);
            }

            if (inputSample > env)
                env = env + attackCoeff * (inputSample - env);
            else
                env = env * releaseScale;

            if (env > memEnv)
                memEnv = memEnv + memoryAttackCoeff * (env - memEnv);
            else
                memEnv = memEnv * memoryReleaseScale;

            float driftContribution = localDriftMod * 0.1f;
            float envelopeInfluence = 0.5f + (env + memEnv) * 0.5f;
            float modulatedDriveLocal = juce::jlimit(0.0f, 2.0f, (drive + driftContribution) * envelopeInfluence);

            float shapedSample = std::tanh(channelData[sample] * modulatedDriveLocal);
            shapedSample = shapedSample * (1.0f / (modulatedDriveLocal * 0.5f + 0.5f));

            float blendedSample = dryData[sample] * invMix + shapedSample * mix;
            channelData[sample] = blendedSample;
        }

        envelope = env;
        memoryEnvelope = memEnv;
        driftModulation = localDriftMod;
        driftTarget = localDriftTarget;
        driftSampleCounter = localDriftCounter;
        driftUpdateIntervalSamples = localDriftInterval;
        driftLerpFactor = localDriftLerp;

        (void) tone; // tone placeholder so code keeps semantics (unused variable)
        (void) outputGain;
    }
}

//==============================================================================
bool NewProjectAudioProcessor::hasEditor() const
{
    return true; // (change this to false if you choose to not supply an editor)
}

juce::AudioProcessorEditor* NewProjectAudioProcessor::createEditor()
{
    return new NewProjectAudioProcessorEditor (*this);
}

//==============================================================================
void NewProjectAudioProcessor::getStateInformation (juce::MemoryBlock& destData)
{
    // You should use this method to store your parameters in the memory block.
    // You could do that either as raw data, or use the XML or ValueTree classes
    // as intermediaries to make it easy to save and load complex data.
}

void NewProjectAudioProcessor::setStateInformation (const void* data, int sizeInBytes)
{
    // You should use this method to restore your parameters from this memory block,
    // whose contents will have been created by the getStateInformation() call.
}

//==============================================================================
// This creates new instances of the plugin..
juce::AudioProcessorValueTreeState::ParameterLayout NewProjectAudioProcessor::createParameterLayout()
{
    juce::AudioProcessorValueTreeState::ParameterLayout layout;

    layout.add(std::make_unique<juce::AudioParameterFloat>("drive", "Drive",
        juce::NormalisableRange<float>(0.0f, 1.0f, 0.01f, 0.4f), 0.25f));
    layout.add(std::make_unique<juce::AudioParameterFloat>("feel", "Feel", 0.0f, 1.0f, 0.4f));
    layout.add(std::make_unique<juce::AudioParameterFloat>("drift", "Drift",
        juce::NormalisableRange<float>(0.0f, 1.0f, 0.01f, 0.3f), 0.15f));
    layout.add(std::make_unique<juce::AudioParameterFloat>("memory", "Memory", 0.0f, 1.0f, 0.2f));
    layout.add(std::make_unique<juce::AudioParameterFloat>("tone", "Tone", -1.0f, 1.0f, 0.0f));
    layout.add(std::make_unique<juce::AudioParameterFloat>("mix", "Mix", 0.0f, 1.0f, 0.5f));
    layout.add(std::make_unique<juce::AudioParameterFloat>("outputGain", "Output Gain",
        juce::NormalisableRange<float>(-24.0f, 6.0f, 0.1f, 0.15f), 0.0f));

    return layout;
}

juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter()
{
    return new NewProjectAudioProcessor();
}
