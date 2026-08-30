// Copyright (C) 2026 CVA Labs. SPDX-License-Identifier: AGPL-3.0-only
#pragma once

#include <JuceHeader.h>
#include <vector>

class AudioEngine final : public juce::AudioSource
{
public:
    // Keep the existing values stable because presets store this selection by ID.
    enum class ChannelInput { off, player, liveLeft, liveRight, liveStereo, midiInput };
    static constexpr int numChannels = 3;
    static constexpr int insertsPerChannel = 4;
    static constexpr int masterInserts = 4;
    static constexpr int numInserts = numChannels * insertsPerChannel + masterInserts;

    static constexpr int channelInsertSlot(int channel, int insert)
    { return channel * insertsPerChannel + insert; }
    static constexpr int masterInsertSlot(int insert)
    { return numChannels * insertsPerChannel + insert; }

    AudioEngine();
    ~AudioEngine() override;

    void prepareToPlay(int samplesPerBlockExpected, double sampleRate) override;
    void releaseResources() override;
    void getNextAudioBlock(const juce::AudioSourceChannelInfo&) override;

    bool loadAudioFile(const juce::File&, juce::String& error);
    bool loadMidiFile(const juce::File&, juce::String& error);
    juce::File getLoadedAudioFile() const;
    juce::File getLoadedMidiFile() const;
    void play();
    void pause();
    void stop();
    void setPosition(double seconds);
    double getPosition() const;
    double getLength() const;
    bool isPlaying() const;
    void setGain(float linearGain);
    void setLooping(bool shouldLoop);
    bool isLooping() const;
    void setLiveInput(bool shouldUseLiveInput);
    bool isUsingLiveInput() const;
    void setMonoInput(bool shouldUseMonoInput);
    bool isUsingMonoInput() const;
    float consumeInputPeak(int channel);
    float consumeOutputPeak(int channel);
    bool hasInputOverload() const;
    bool hasOutputOverload() const;
    void clearMeterOverloads();
    void setChannelInput(int channel, ChannelInput input);
    ChannelInput getChannelInput(int channel) const;
    void setChannelInputGain(int channel, float decibels);
    void setChannelEq(int channel, float lowDb, float midDb, float highDb);
    void setChannelVolume(int channel, float decibels);
    void setChannelMuted(int channel, bool muted);
    bool isChannelMuted(int channel) const;
    void setMasterVolume(float decibels);
    void setMasterMono(bool mono);
    float consumeChannelPeak(int channel);
    void setMidiKeyboardState(juce::MidiKeyboardState* state) { midiKeyboardState = state; }
    void addIncomingMidiMessage(const juce::MidiMessage& message) { midiCollector.addMessageToQueue(message); }

    void loadPlugin(int slot, const juce::File&, std::function<void(juce::String)> completion);
    void loadPlugin(int slot, const juce::PluginDescription&, std::function<void(juce::String)> completion);
    void clearPlugin(int slot);
    void setPluginBypassed(int slot, bool);
    bool isPluginBypassed(int slot) const;
    juce::String getPluginName(int slot) const;
    juce::AudioProcessor* getPlugin(int slot) const;
    juce::var createRackPreset() const;
    bool restorePluginState(int slot, const juce::String& base64State, bool bypassed);
    void swapInserts(int firstSlot, int secondSlot);

private:
    class HostPlayHead final : public juce::AudioPlayHead
    {
    public:
        explicit HostPlayHead(AudioEngine& engine) : owner(engine) {}
        juce::Optional<PositionInfo> getPosition() const override;
    private:
        AudioEngine& owner;
    };

    struct Insert
    {
        std::unique_ptr<juce::AudioPluginInstance> plugin;
        bool bypassed = false;
        bool firstProcessPending = false;
    };

    juce::AudioFormatManager formatManager;
    juce::AudioPluginFormatManager pluginFormats;
    std::unique_ptr<juce::AudioFormatReaderSource> readerSource;
    juce::File currentAudioFile;
    juce::AudioTransportSource transport;
    Insert inserts[numInserts];
    std::vector<std::unique_ptr<juce::AudioPluginInstance>> retiredPlugins;
    mutable juce::CriticalSection processLock;
    juce::AudioBuffer<float> workBuffer;
    juce::AudioBuffer<float> playerBuffer, liveBuffer, masterBuffer;
    juce::AudioBuffer<float> channelBuffers[numChannels];
    juce::MidiBuffer liveMidi, playerMidi, emptyMidi;
    juce::MidiMessageCollector midiCollector;
    HostPlayHead hostPlayHead { *this };
    juce::MidiKeyboardState* midiKeyboardState = nullptr;
    juce::MidiMessageSequence midiSequence;
    juce::File currentMidiFile;
    double midiPosition = 0.0, midiLength = 0.0;
    int nextMidiEvent = 0;
    bool midiFileLoaded = false, midiPlaying = false, midiLooping = false;
    double hostPositionSeconds = 0.0;
    double hostTempoBpm = 120.0;
    int hostTimeSigNumerator = 4, hostTimeSigDenominator = 4;
    bool hostIsPlaying = false;
    double currentSampleRate = 44100.0;
    int currentBlockSize = 512;
    std::atomic<bool> useLiveInput { false };
    std::atomic<bool> useMonoInput { false };
    std::atomic<float> inputPeaks[2] {};
    std::atomic<float> channelPeaks[numChannels] {};
    std::atomic<float> outputPeaks[2] {};
    std::atomic<bool> inputOverload { false };
    std::atomic<bool> outputOverload { false };
    std::atomic<int> channelInputs[numChannels] {
        (int) ChannelInput::player, (int) ChannelInput::liveLeft, (int) ChannelInput::liveRight
    };
    std::atomic<float> channelInputGainDb[numChannels] {};
    std::atomic<float> channelLowDb[numChannels] {};
    std::atomic<float> channelMidDb[numChannels] {};
    std::atomic<float> channelHighDb[numChannels] {};
    std::atomic<bool> channelEqDirty[numChannels] { true, true, true };
    std::atomic<float> channelVolumeDb[numChannels] {};
    std::atomic<bool> channelMuted[numChannels] {};
    std::atomic<float> masterVolumeDb { 0.0f };
    std::atomic<bool> masterMono { false };
    juce::IIRFilter channelEqFilters[numChannels][2][3];

    static void updatePeak(std::atomic<float>& destination, float value);

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(AudioEngine)
};
