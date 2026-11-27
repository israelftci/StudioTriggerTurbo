// Creado por Israel Torres
// El día 26/11/2026 19:42
// alientostd@gmail.com

// El encabezado de componente único debe incluirse antes que cualquier otro del SDK.
#include "public.sdk/source/vst/vstsinglecomponenteffect.h"

#include "StudioTriggerTurbo.h"

#include "base/source/fstreamer.h"
#include "pluginterfaces/vst/ivstevents.h"
#include "pluginterfaces/vst/ivstparameterchanges.h"
#include "pluginterfaces/vst/vstspeaker.h"
#include "public.sdk/source/main/pluginfactory.h"

namespace alientos {

using namespace Steinberg;
using namespace Steinberg::Vst;

// Creado por Israel Torres
// El día 26/11/2026 19:42
// alientostd@gmail.com
static const FUID kStudioTriggerTurboUID(0x414C5354, 0x41535454, 0x54524947, 0x5455424F);

// Creado por Israel Torres
// El día 26/11/2026 19:42
// alientostd@gmail.com
class StudioTriggerTurboVST3 : public SingleComponentEffect
{
public:
    // Creado por Israel Torres
    // El día 26/11/2026 19:42
    // alientostd@gmail.com
    StudioTriggerTurboVST3();

    // Creado por Israel Torres
    // El día 26/11/2026 19:42
    // alientostd@gmail.com
    ~StudioTriggerTurboVST3() override;

    // Creado por Israel Torres
    // El día 26/11/2026 19:42
    // alientostd@gmail.com
    static FUnknown* createInstance(void* context);

    // Creado por Israel Torres
    // El día 26/11/2026 19:42
    // alientostd@gmail.com
    tresult PLUGIN_API initialize(FUnknown* context) override;

    // Creado por Israel Torres
    // El día 26/11/2026 19:42
    // alientostd@gmail.com
    tresult PLUGIN_API terminate() override;

    // Creado por Israel Torres
    // El día 26/11/2026 19:42
    // alientostd@gmail.com
    tresult PLUGIN_API setActive(TBool state) override;

    // Creado por Israel Torres
    // El día 26/11/2026 19:42
    // alientostd@gmail.com
    tresult PLUGIN_API setupProcessing(ProcessSetup& newSetup) override;

    // Creado por Israel Torres
    // El día 26/11/2026 19:42
    // alientostd@gmail.com
    tresult PLUGIN_API setBusArrangements(SpeakerArrangement* inputs, int32 numIns,
                                          SpeakerArrangement* outputs, int32 numOuts) override;

    // Creado por Israel Torres
    // El día 26/11/2026 19:42
    // alientostd@gmail.com
    tresult PLUGIN_API canProcessSampleSize(int32 symbolicSampleSize) override;

    // Creado por Israel Torres
    // El día 26/11/2026 19:42
    // alientostd@gmail.com
    uint32 PLUGIN_API getTailSamples() override;

    // Creado por Israel Torres
    // El día 26/11/2026 19:42
    // alientostd@gmail.com
    tresult PLUGIN_API process(ProcessData& data) override;

    // Creado por Israel Torres
    // El día 26/11/2026 19:42
    // alientostd@gmail.com
    tresult PLUGIN_API setState(IBStream* state) override;

    // Creado por Israel Torres
    // El día 26/11/2026 19:42
    // alientostd@gmail.com
    tresult PLUGIN_API getState(IBStream* state) override;

    // Creado por Israel Torres
    // El día 26/11/2026 19:42
    // alientostd@gmail.com
    tresult PLUGIN_API setEditorState(IBStream* state) override;

    // Creado por Israel Torres
    // El día 26/11/2026 19:42
    // alientostd@gmail.com
    tresult PLUGIN_API getEditorState(IBStream* state) override;

    // Creado por Israel Torres
    // El día 26/11/2026 19:42
    // alientostd@gmail.com
    tresult PLUGIN_API setParamNormalized(ParamID tag, ParamValue value) override;

private:
    // Creado por Israel Torres
    // El día 26/11/2026 19:42
    // alientostd@gmail.com
    tresult saveState(IBStream* state);

    // Creado por Israel Torres
    // El día 26/11/2026 19:42
    // alientostd@gmail.com
    tresult loadState(IBStream* state);

    // Creado por Israel Torres
    // El día 26/11/2026 19:42
    // alientostd@gmail.com
    void syncDSPParameters();

    // Creado por Israel Torres
    // El día 26/11/2026 19:42
    // alientostd@gmail.com
    // Modificado por Israel Torres
    // El día 26/11/2026 20:01
    // alientostd@gmail.com
    void sendMidiEvents(IEventList* outputEvents);

    // Creado por Israel Torres
    // El día 26/11/2026 19:42
    // alientostd@gmail.com
    StudioTriggerTurboDSP dsp_;

    // Creado por Israel Torres
    // El día 26/11/2026 19:42
    // alientostd@gmail.com
    RangeParameter* parameters_[StudioTriggerTurboDSP::kParamCount];
};

// Creado por Israel Torres
// El día 26/11/2026 19:42
// alientostd@gmail.com
StudioTriggerTurboVST3::StudioTriggerTurboVST3()
{
    for (int i = 0; i < StudioTriggerTurboDSP::kParamCount; ++i)
        parameters_[i] = nullptr;
}

// Creado por Israel Torres
// El día 26/11/2026 19:42
// alientostd@gmail.com
StudioTriggerTurboVST3::~StudioTriggerTurboVST3()
{
    dsp_.release();
}

// Creado por Israel Torres
// El día 26/11/2026 19:42
// alientostd@gmail.com
FUnknown* StudioTriggerTurboVST3::createInstance(void*)
{
    return static_cast<IAudioProcessor*>(new StudioTriggerTurboVST3());
}

// Creado por Israel Torres
// El día 26/11/2026 19:42
// alientostd@gmail.com
tresult PLUGIN_API StudioTriggerTurboVST3::initialize(FUnknown* context)
{
    if (parameters_[0] != nullptr)
        return kResultOk;

    const tresult result = SingleComponentEffect::initialize(context);
    if (result != kResultOk)
        return result;

    if (addAudioInput(STR16("Input"), SpeakerArr::kStereo) == nullptr)
        return kResultFalse;
    if (addAudioOutput(STR16("Output"), SpeakerArr::kStereo) == nullptr)
        return kResultFalse;
    if (addEventOutput(STR16("MIDI Out"), 16) == nullptr)
        return kResultFalse;

    RangeParameter* openThreshold = new RangeParameter(
        STR16("Open Threshold (dB)"), StudioTriggerTurboDSP::kOpenThreshold, STR16("dB"), -60.0,
        6.0, -17.0, 66, ParameterInfo::kCanAutomate);
    openThreshold->setPrecision(0);
    parameters.addParameter(openThreshold);
    parameters_[StudioTriggerTurboDSP::kOpenThreshold] = openThreshold;

    RangeParameter* closeThreshold = new RangeParameter(
        STR16("Close Threshold (dB)"), StudioTriggerTurboDSP::kCloseThreshold, STR16("dB"), -60.0,
        6.0, -18.0, 66, ParameterInfo::kCanAutomate);
    closeThreshold->setPrecision(0);
    parameters.addParameter(closeThreshold);
    parameters_[StudioTriggerTurboDSP::kCloseThreshold] = closeThreshold;

    RangeParameter* retrigger = new RangeParameter(
        STR16("Retrigger Interval (ms)"), StudioTriggerTurboDSP::kRetrigger, STR16("ms"), 0.0,
        200.0, 30.0, 200, ParameterInfo::kCanAutomate);
    retrigger->setPrecision(0);
    parameters.addParameter(retrigger);
    parameters_[StudioTriggerTurboDSP::kRetrigger] = retrigger;

    RangeParameter* mix = new RangeParameter(
        STR16("Original Signal Mix (%)"), StudioTriggerTurboDSP::kOriginalMix, STR16("%"), 0.0,
        100.0, 0.0, 100, ParameterInfo::kCanAutomate);
    mix->setPrecision(0);
    parameters.addParameter(mix);
    parameters_[StudioTriggerTurboDSP::kOriginalMix] = mix;

    RangeParameter* channel = new RangeParameter(
        STR16("MIDI Channel"), StudioTriggerTurboDSP::kMidiChannel, STR16(""), 1.0, 16.0, 10.0,
        15, ParameterInfo::kCanAutomate);
    channel->setPrecision(0);
    parameters.addParameter(channel);
    parameters_[StudioTriggerTurboDSP::kMidiChannel] = channel;

    RangeParameter* note = new RangeParameter(
        STR16("MIDI Note"), StudioTriggerTurboDSP::kMidiNote, STR16(""), 0.0, 127.0, 69.0, 127,
        ParameterInfo::kCanAutomate);
    note->setPrecision(0);
    parameters.addParameter(note);
    parameters_[StudioTriggerTurboDSP::kMidiNote] = note;

    RangeParameter* peak = new RangeParameter(
        STR16("Peak Detection Interval (ms)"), StudioTriggerTurboDSP::kPeakInterval, STR16("ms"),
        1.0, 7.0, 1.0, 6, ParameterInfo::kCanAutomate);
    peak->setPrecision(0);
    parameters.addParameter(peak);
    parameters_[StudioTriggerTurboDSP::kPeakInterval] = peak;

    // Modificado por Israel Torres
    // El día 27/11/2026 13:35
    // alientostd@gmail.com
    RangeParameter* multiplier = new RangeParameter(
        STR16("Multiplier"), StudioTriggerTurboDSP::kMultiplier, STR16(""), 1.0, 3.0, 1.0, 2,
        ParameterInfo::kCanAutomate);
    multiplier->setPrecision(0);
    parameters.addParameter(multiplier);
    parameters_[StudioTriggerTurboDSP::kMultiplier] = multiplier;

    RangeParameter* minVelocity = new RangeParameter(
        STR16("Min Velocity"), StudioTriggerTurboDSP::kMinVelocity, STR16(""), 0.0, 127.0, 0.0,
        127, ParameterInfo::kCanAutomate);
    minVelocity->setPrecision(0);
    parameters.addParameter(minVelocity);
    parameters_[StudioTriggerTurboDSP::kMinVelocity] = minVelocity;

    RangeParameter* maxVelocity = new RangeParameter(
        STR16("Max Velocity"), StudioTriggerTurboDSP::kMaxVelocity, STR16(""), 0.0, 127.0, 127.0,
        127, ParameterInfo::kCanAutomate);
    maxVelocity->setPrecision(0);
    parameters.addParameter(maxVelocity);
    parameters_[StudioTriggerTurboDSP::kMaxVelocity] = maxVelocity;

    RangeParameter* align = new RangeParameter(
        STR16("Trigger Align (ms)"), StudioTriggerTurboDSP::kTriggerAlign, STR16("ms"), -5.0,
        5.0, 1.0, 10, ParameterInfo::kCanAutomate);
    align->setPrecision(0);
    parameters.addParameter(align);
    parameters_[StudioTriggerTurboDSP::kTriggerAlign] = align;

    syncDSPParameters();
    return kResultOk;
}

// Creado por Israel Torres
// El día 26/11/2026 19:42
// alientostd@gmail.com
tresult PLUGIN_API StudioTriggerTurboVST3::terminate()
{
    dsp_.release();

    for (int i = 0; i < StudioTriggerTurboDSP::kParamCount; ++i)
        parameters_[i] = nullptr;

    return SingleComponentEffect::terminate();
}

// Creado por Israel Torres
// El día 26/11/2026 19:42
// alientostd@gmail.com
tresult PLUGIN_API StudioTriggerTurboVST3::setActive(TBool state)
{
    if (state)
    {
        double sampleRate = processSetup.sampleRate;
        if (!(sampleRate > 0.0))
            sampleRate = 44100.0;
        if (!dsp_.prepare(sampleRate))
            return kResultFalse;
    }
    else
    {
        dsp_.release();
    }

    return SingleComponentEffect::setActive(state);
}

// Creado por Israel Torres
// El día 26/11/2026 19:42
// alientostd@gmail.com
tresult PLUGIN_API StudioTriggerTurboVST3::setupProcessing(ProcessSetup& newSetup)
{
    const tresult result = SingleComponentEffect::setupProcessing(newSetup);
    if (result != kResultOk)
        return result;

    if (!dsp_.prepare(newSetup.sampleRate))
        return kResultFalse;

    return kResultOk;
}

// Creado por Israel Torres
// El día 26/11/2026 19:42
// alientostd@gmail.com
tresult PLUGIN_API StudioTriggerTurboVST3::setBusArrangements(SpeakerArrangement* inputs,
                                                              int32 numIns,
                                                              SpeakerArrangement* outputs,
                                                              int32 numOuts)
{
    if (numIns != 1 || numOuts != 1 || inputs == nullptr || outputs == nullptr)
        return kResultFalse;

    if (outputs[0] != SpeakerArr::kStereo)
        return kResultFalse;

    if (inputs[0] != SpeakerArr::kMono && inputs[0] != SpeakerArr::kStereo)
        return kResultFalse;

    return SingleComponentEffect::setBusArrangements(inputs, numIns, outputs, numOuts);
}

// Creado por Israel Torres
// El día 26/11/2026 19:42
// alientostd@gmail.com
tresult PLUGIN_API StudioTriggerTurboVST3::canProcessSampleSize(int32 symbolicSampleSize)
{
    if (symbolicSampleSize == kSample32 || symbolicSampleSize == kSample64)
        return kResultTrue;
    return kResultFalse;
}

// Creado por Israel Torres
// El día 26/11/2026 19:42
// alientostd@gmail.com
uint32 PLUGIN_API StudioTriggerTurboVST3::getTailSamples()
{
    return 0;
}

// Creado por Israel Torres
// El día 26/11/2026 19:42
// alientostd@gmail.com
tresult PLUGIN_API StudioTriggerTurboVST3::process(ProcessData& data)
{
    if (data.symbolicSampleSize != kSample32 && data.symbolicSampleSize != kSample64)
        return kResultFalse;

    if (data.numSamples <= 0)
        return kResultOk;

    if (data.inputParameterChanges != nullptr)
    {
        const int32 parameterCount = data.inputParameterChanges->getParameterCount();
        for (int32 i = 0; i < parameterCount; ++i)
        {
            IParamValueQueue* queue = data.inputParameterChanges->getParameterData(i);
            if (queue == nullptr)
                continue;

            const int32 pointCount = queue->getPointCount();
            if (pointCount <= 0)
                continue;

            int32 sampleOffset = 0;
            ParamValue value = 0.0;
            if (queue->getPoint(pointCount - 1, sampleOffset, value) == kResultTrue)
            {
                const ParamID id = queue->getParameterId();
                if (id < static_cast<ParamID>(StudioTriggerTurboDSP::kParamCount))
                    setParamNormalized(id, value);
            }
        }
    }

    syncDSPParameters();

    if (data.symbolicSampleSize == kSample32)
    {
        const float* inputLeft = nullptr;
        const float* inputRight = nullptr;
        if (data.numInputs > 0 && data.inputs != nullptr)
        {
            const AudioBusBuffers& inputBus = data.inputs[0];
            if (inputBus.channelBuffers32 != nullptr && inputBus.numChannels > 0)
            {
                inputLeft = inputBus.channelBuffers32[0];
                if (inputBus.numChannels > 1)
                    inputRight = inputBus.channelBuffers32[1];
                if (inputRight == nullptr)
                    inputRight = inputLeft;
            }
        }

        float* outputLeft = nullptr;
        float* outputRight = nullptr;
        if (data.numOutputs > 0 && data.outputs != nullptr)
        {
            AudioBusBuffers& outputBus = data.outputs[0];
            if (outputBus.channelBuffers32 != nullptr && outputBus.numChannels > 0)
            {
                outputLeft = outputBus.channelBuffers32[0];
                if (outputBus.numChannels > 1)
                    outputRight = outputBus.channelBuffers32[1];
            }
            outputBus.silenceFlags = 0;
        }

        dsp_.process(inputLeft, inputRight, outputLeft, outputRight, data.numSamples);
        sendMidiEvents(data.outputEvents);
        return kResultOk;
    }

    const double* inputLeft = nullptr;
    const double* inputRight = nullptr;
    if (data.numInputs > 0 && data.inputs != nullptr)
    {
        const AudioBusBuffers& inputBus = data.inputs[0];
        if (inputBus.channelBuffers64 != nullptr && inputBus.numChannels > 0)
        {
            inputLeft = inputBus.channelBuffers64[0];
            if (inputBus.numChannels > 1)
                inputRight = inputBus.channelBuffers64[1];
            if (inputRight == nullptr)
                inputRight = inputLeft;
        }
    }

    double* outputLeft = nullptr;
    double* outputRight = nullptr;
    if (data.numOutputs > 0 && data.outputs != nullptr)
    {
        AudioBusBuffers& outputBus = data.outputs[0];
        if (outputBus.channelBuffers64 != nullptr && outputBus.numChannels > 0)
        {
            outputLeft = outputBus.channelBuffers64[0];
            if (outputBus.numChannels > 1)
                outputRight = outputBus.channelBuffers64[1];
        }
        outputBus.silenceFlags = 0;
    }

    dsp_.process64(inputLeft, inputRight, outputLeft, outputRight, data.numSamples);
    sendMidiEvents(data.outputEvents);
    return kResultOk;
}

// Creado por Israel Torres
// El día 26/11/2026 19:42
// alientostd@gmail.com
// Modificado por Israel Torres
// El día 26/11/2026 20:01
// alientostd@gmail.com
void StudioTriggerTurboVST3::sendMidiEvents(IEventList* outputEvents)
{
    if (outputEvents == nullptr)
        return;

    const int count = dsp_.eventCount();
    const StudioTriggerTurboDSP::MidiEvent* events = dsp_.events();
    for (int i = 0; i < count; ++i)
    {
        const StudioTriggerTurboDSP::MidiEvent& source = events[i];

        Event event = {};
        event.busIndex = 0;
        event.sampleOffset = source.offset;

        const int status = source.status & 0xF0;
        const float velocity = static_cast<float>(source.data2) / 127.0f;

        if (status == 0x90)
        {
            event.type = Event::kNoteOnEvent;
            event.noteOn.channel = static_cast<int16>(source.status & 0x0F);
            event.noteOn.pitch = static_cast<int16>(source.data1);
            event.noteOn.tuning = 0.0f;
            event.noteOn.velocity = velocity;
            event.noteOn.length = -1;
            event.noteOn.noteId = -1;
        }
        else
        {
            event.type = Event::kNoteOffEvent;
            event.noteOff.channel = static_cast<int16>(source.status & 0x0F);
            event.noteOff.pitch = static_cast<int16>(source.data1);
            event.noteOff.velocity = velocity;
            event.noteOff.noteId = -1;
            event.noteOff.tuning = 0.0f;
        }

        outputEvents->addEvent(event);
    }
}

// Creado por Israel Torres
// El día 26/11/2026 19:42
// alientostd@gmail.com
tresult PLUGIN_API StudioTriggerTurboVST3::setState(IBStream* state)
{
    return loadState(state);
}

// Creado por Israel Torres
// El día 26/11/2026 19:42
// alientostd@gmail.com
tresult PLUGIN_API StudioTriggerTurboVST3::getState(IBStream* state)
{
    return saveState(state);
}

// Creado por Israel Torres
// El día 26/11/2026 19:42
// alientostd@gmail.com
tresult PLUGIN_API StudioTriggerTurboVST3::setEditorState(IBStream* state)
{
    return loadState(state);
}

// Creado por Israel Torres
// El día 26/11/2026 19:42
// alientostd@gmail.com
tresult PLUGIN_API StudioTriggerTurboVST3::getEditorState(IBStream* state)
{
    return saveState(state);
}

// Creado por Israel Torres
// El día 26/11/2026 19:42
// alientostd@gmail.com
tresult PLUGIN_API StudioTriggerTurboVST3::setParamNormalized(ParamID tag, ParamValue value)
{
    if (tag >= static_cast<ParamID>(StudioTriggerTurboDSP::kParamCount))
        return kResultFalse;

    RangeParameter* parameter = parameters_[tag];
    if (parameter == nullptr)
        return kResultFalse;

    double plainValue = parameter->toPlain(value);

    // Modificado por Israel Torres
    // El día 27/11/2026 13:35
    // alientostd@gmail.com
    if (tag == static_cast<ParamID>(StudioTriggerTurboDSP::kMinVelocity)
        && parameters_[StudioTriggerTurboDSP::kMaxVelocity] != nullptr)
    {
        RangeParameter* maxParameter = parameters_[StudioTriggerTurboDSP::kMaxVelocity];
        const double maxPlain = maxParameter->toPlain(maxParameter->getNormalized());
        if (plainValue > maxPlain)
            plainValue = maxPlain;
    }
    else if (tag == static_cast<ParamID>(StudioTriggerTurboDSP::kMaxVelocity)
             && parameters_[StudioTriggerTurboDSP::kMinVelocity] != nullptr)
    {
        RangeParameter* minParameter = parameters_[StudioTriggerTurboDSP::kMinVelocity];
        const double minPlain = minParameter->toPlain(minParameter->getNormalized());
        if (plainValue < minPlain)
            plainValue = minPlain;
    }

    const ParamValue normalizedValue = parameter->toNormalized(plainValue);
    return SingleComponentEffect::setParamNormalized(tag, normalizedValue);
}

// Creado por Israel Torres
// El día 26/11/2026 19:42
// alientostd@gmail.com
tresult StudioTriggerTurboVST3::saveState(IBStream* state)
{
    if (state == nullptr)
        return kResultFalse;

    IBStreamer streamer(state, kLittleEndian);
    // Modificado por Israel Torres
    // El día 27/11/2026 13:35
    // alientostd@gmail.com
    if (!streamer.writeInt32(2))
        return kResultFalse;

    for (int i = 0; i < StudioTriggerTurboDSP::kParamCount; ++i)
    {
        const ParamValue value = (parameters_[i] != nullptr) ? parameters_[i]->getNormalized() : 0.0;
        if (!streamer.writeDouble(value))
            return kResultFalse;
    }

    return kResultTrue;
}

// Creado por Israel Torres
// El día 26/11/2026 19:42
// alientostd@gmail.com
tresult StudioTriggerTurboVST3::loadState(IBStream* state)
{
    if (state == nullptr)
        return kResultFalse;

    IBStreamer streamer(state, kLittleEndian);
    int32 version = 0;
    if (!streamer.readInt32(version))
        return kResultFalse;
    // Modificado por Israel Torres
    // El día 27/11/2026 13:35
    // alientostd@gmail.com
    if (version != 1 && version != 2)
        return kResultFalse;

    const int parameterCount =
        (version == 1) ? 8 : StudioTriggerTurboDSP::kParamCount;

    for (int i = 0; i < parameterCount; ++i)
    {
        double value = 0.0;
        if (!streamer.readDouble(value))
            return kResultFalse;
        if (parameters_[i] != nullptr)
            setParamNormalized(static_cast<ParamID>(i), value);
    }

    if (version == 1)
    {
        if (parameters_[StudioTriggerTurboDSP::kMultiplier] != nullptr)
            setParamNormalized(StudioTriggerTurboDSP::kMultiplier,
                               parameters_[StudioTriggerTurboDSP::kMultiplier]->toNormalized(1.0));
        if (parameters_[StudioTriggerTurboDSP::kMinVelocity] != nullptr)
            setParamNormalized(StudioTriggerTurboDSP::kMinVelocity,
                               parameters_[StudioTriggerTurboDSP::kMinVelocity]->toNormalized(0.0));
        if (parameters_[StudioTriggerTurboDSP::kMaxVelocity] != nullptr)
            setParamNormalized(
                StudioTriggerTurboDSP::kMaxVelocity,
                parameters_[StudioTriggerTurboDSP::kMaxVelocity]->toNormalized(127.0));
    }

    syncDSPParameters();
    return kResultTrue;
}

// Creado por Israel Torres
// El día 26/11/2026 19:42
// alientostd@gmail.com
void StudioTriggerTurboVST3::syncDSPParameters()
{
    for (int i = 0; i < StudioTriggerTurboDSP::kParamCount; ++i)
    {
        if (parameters_[i] != nullptr)
        {
            const double plainValue = parameters_[i]->toPlain(parameters_[i]->getNormalized());
            dsp_.setParam(i, plainValue);

            // Modificado por Israel Torres
            // El día 27/11/2026 13:35
            // alientostd@gmail.com
            const double correctedValue = dsp_.param(i);
            if (correctedValue != plainValue)
                parameters_[i]->setNormalized(parameters_[i]->toNormalized(correctedValue));
        }
    }
}

} // namespace alientos

using namespace Steinberg::Vst;

// Creado por Israel Torres
// El día 26/11/2026 19:42
// alientostd@gmail.com
bool InitModule()
{
    return true;
}

// Creado por Israel Torres
// El día 26/11/2026 19:42
// alientostd@gmail.com
bool DeinitModule()
{
    return true;
}

// Creado por Israel Torres
// El día 26/11/2026 19:42
// alientostd@gmail.com
BEGIN_FACTORY_DEF("Aliento Studio", "", "")
    DEF_CLASS2(INLINE_UID_FROM_FUID(alientos::kStudioTriggerTurboUID), PClassInfo::kManyInstances,
               kVstAudioEffectClass, "Studio Trigger Turbo", 0, "Fx", "1.0.0", kVstVersionString,
               alientos::StudioTriggerTurboVST3::createInstance)
END_FACTORY
