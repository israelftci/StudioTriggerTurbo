// Creado por Israel Torres
// El día 26/11/2026 19:42
// alientostd@gmail.com

#include "StudioTriggerTurbo.h"

#include "clap/clap.h"

#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>

namespace alientos {

// Creado por Israel Torres
// El día 26/11/2026 19:42
// alientostd@gmail.com
static constexpr const char* kPluginId = "com.alientostudio.studiotriggerturbo";

// Creado por Israel Torres
// El día 26/11/2026 19:42
// alientostd@gmail.com
static constexpr const char* kPluginName = "Studio Trigger Turbo";

// Creado por Israel Torres
// El día 26/11/2026 19:42
// alientostd@gmail.com
static constexpr const char* kPluginVendor = "Aliento Studio";

// Creado por Israel Torres
// El día 26/11/2026 19:42
// alientostd@gmail.com
static constexpr const char* kPluginVersion = "1.0.0";

// Creado por Israel Torres
// El día 26/11/2026 19:42
// alientostd@gmail.com
static constexpr const char* kPluginDescription = "Audio to MIDI drum trigger.";

// Creado por Israel Torres
// El día 26/11/2026 19:42
// alientostd@gmail.com
struct ParamDescription
{
    // Creado por Israel Torres
    // El día 26/11/2026 19:42
    // alientostd@gmail.com
    clap_id id;

    // Creado por Israel Torres
    // El día 26/11/2026 19:42
    // alientostd@gmail.com
    const char* name;

    // Creado por Israel Torres
    // El día 26/11/2026 19:42
    // alientostd@gmail.com
    double minValue;

    // Creado por Israel Torres
    // El día 26/11/2026 19:42
    // alientostd@gmail.com
    double maxValue;

    // Creado por Israel Torres
    // El día 26/11/2026 19:42
    // alientostd@gmail.com
    double defaultValue;
};

// Creado por Israel Torres
// El día 26/11/2026 19:42
// alientostd@gmail.com
static constexpr ParamDescription kParamDescriptions[StudioTriggerTurboDSP::kParamCount] = {
    {StudioTriggerTurboDSP::kOpenThreshold, "Open Threshold (dB)", -60.0, 6.0, -17.0},
    {StudioTriggerTurboDSP::kCloseThreshold, "Close Threshold (dB)", -60.0, 6.0, -18.0},
    {StudioTriggerTurboDSP::kRetrigger, "Retrigger Interval (ms)", 0.0, 200.0, 30.0},
    {StudioTriggerTurboDSP::kOriginalMix, "Original Signal Mix (%)", 0.0, 100.0, 0.0},
    {StudioTriggerTurboDSP::kMidiChannel, "MIDI Channel", 1.0, 16.0, 10.0},
    {StudioTriggerTurboDSP::kMidiNote, "MIDI Note", 0.0, 127.0, 69.0},
    {StudioTriggerTurboDSP::kPeakInterval, "Peak Detection Interval (ms)", 1.0, 7.0, 1.0},
    {StudioTriggerTurboDSP::kTriggerAlign, "Trigger Align (ms)", -5.0, 5.0, 1.0},
    // Modificado por Israel Torres
    // El día 27/11/2026 13:35
    // alientostd@gmail.com
    {StudioTriggerTurboDSP::kMultiplier, "Multiplier", 1.0, 3.0, 1.0},
    {StudioTriggerTurboDSP::kMinVelocity, "Min Velocity", 0.0, 127.0, 0.0},
    {StudioTriggerTurboDSP::kMaxVelocity, "Max Velocity", 0.0, 127.0, 127.0}};

// Creado por Israel Torres
// El día 27/11/2026 13:35
// alientostd@gmail.com
static constexpr int kParamOrder[StudioTriggerTurboDSP::kParamCount] = {
    StudioTriggerTurboDSP::kOpenThreshold, StudioTriggerTurboDSP::kCloseThreshold,
    StudioTriggerTurboDSP::kRetrigger,     StudioTriggerTurboDSP::kOriginalMix,
    StudioTriggerTurboDSP::kMidiChannel,   StudioTriggerTurboDSP::kMidiNote,
    StudioTriggerTurboDSP::kPeakInterval,  StudioTriggerTurboDSP::kMultiplier,
    StudioTriggerTurboDSP::kMinVelocity,   StudioTriggerTurboDSP::kMaxVelocity,
    StudioTriggerTurboDSP::kTriggerAlign};

// Creado por Israel Torres
// El día 26/11/2026 19:42
// alientostd@gmail.com
static const char* const kPluginFeatures[] = {CLAP_PLUGIN_FEATURE_AUDIO_EFFECT,
                                              CLAP_PLUGIN_FEATURE_STEREO,
                                              CLAP_PLUGIN_FEATURE_UTILITY, nullptr};

// Creado por Israel Torres
// El día 26/11/2026 19:42
// alientostd@gmail.com
static const clap_plugin_descriptor_t kPluginDescriptor = {CLAP_VERSION_INIT,
                                                          kPluginId,
                                                          kPluginName,
                                                          kPluginVendor,
                                                          "",
                                                          "",
                                                          "",
                                                          kPluginVersion,
                                                          kPluginDescription,
                                                          kPluginFeatures};

// Creado por Israel Torres
// El día 27/11/2026 13:35
// alientostd@gmail.com
static bool writeExact(const clap_ostream_t* stream, const void* data, uint64_t size)
{
    const char* bytes = static_cast<const char*>(data);
    uint64_t total = 0;
    while (total < size)
    {
        const int64_t written =
            stream->write(stream, bytes + total, static_cast<uint64_t>(size - total));
        if (written <= 0)
            return false;
        total += static_cast<uint64_t>(written);
    }
    return true;
}

// Creado por Israel Torres
// El día 27/11/2026 13:35
// alientostd@gmail.com
static bool readExact(const clap_istream_t* stream, void* data, uint64_t size)
{
    char* bytes = static_cast<char*>(data);
    uint64_t total = 0;
    while (total < size)
    {
        const int64_t obtained =
            stream->read(stream, bytes + total, static_cast<uint64_t>(size - total));
        if (obtained <= 0)
            return false;
        total += static_cast<uint64_t>(obtained);
    }
    return true;
}

// Creado por Israel Torres
// El día 26/11/2026 19:42
// alientostd@gmail.com
static constexpr uint32_t kStateMagic = 0x54524754u;

// Creado por Israel Torres
// El día 26/11/2026 19:42
// alientostd@gmail.com
class StudioTriggerTurboCLAP
{
public:
    // Creado por Israel Torres
    // El día 26/11/2026 19:42
    // alientostd@gmail.com
    explicit StudioTriggerTurboCLAP(const clap_host_t* host);

    // Creado por Israel Torres
    // El día 26/11/2026 19:42
    // alientostd@gmail.com
    ~StudioTriggerTurboCLAP();

    StudioTriggerTurboCLAP(const StudioTriggerTurboCLAP&) = delete;
    StudioTriggerTurboCLAP& operator=(const StudioTriggerTurboCLAP&) = delete;

    // Creado por Israel Torres
    // El día 26/11/2026 19:42
    // alientostd@gmail.com
    const clap_plugin_t* clapPlugin() const { return &plugin_; }

private:
    // Creado por Israel Torres
    // El día 26/11/2026 19:42
    // alientostd@gmail.com
    static StudioTriggerTurboCLAP* self(const clap_plugin_t* plugin)
    {
        return static_cast<StudioTriggerTurboCLAP*>(plugin->plugin_data);
    }

    // Creado por Israel Torres
    // El día 26/11/2026 19:42
    // alientostd@gmail.com
    static bool CLAP_ABI pluginInit(const clap_plugin_t* plugin);
    static void CLAP_ABI pluginDestroy(const clap_plugin_t* plugin);
    static bool CLAP_ABI pluginActivate(const clap_plugin_t* plugin, double sampleRate,
                                        uint32_t minFrames, uint32_t maxFrames);
    static void CLAP_ABI pluginDeactivate(const clap_plugin_t* plugin);
    static bool CLAP_ABI pluginStartProcessing(const clap_plugin_t* plugin);
    static void CLAP_ABI pluginStopProcessing(const clap_plugin_t* plugin);
    static void CLAP_ABI pluginReset(const clap_plugin_t* plugin);
    static clap_process_status CLAP_ABI pluginProcess(const clap_plugin_t* plugin,
                                                      const clap_process_t* process);
    static const void* CLAP_ABI pluginGetExtension(const clap_plugin_t* plugin, const char* id);
    static void CLAP_ABI pluginOnMainThread(const clap_plugin_t* plugin);

public:
    static uint32_t CLAP_ABI paramsCount(const clap_plugin_t* plugin);
    static bool CLAP_ABI paramsGetInfo(const clap_plugin_t* plugin, uint32_t index,
                                       clap_param_info_t* info);
    static bool CLAP_ABI paramsGetValue(const clap_plugin_t* plugin, clap_id id, double* value);
    static bool CLAP_ABI paramsValueToText(const clap_plugin_t* plugin, clap_id id, double value,
                                           char* buffer, uint32_t capacity);
    static bool CLAP_ABI paramsTextToValue(const clap_plugin_t* plugin, clap_id id,
                                           const char* text, double* value);
    static void CLAP_ABI paramsFlush(const clap_plugin_t* plugin, const clap_input_events_t* in,
                                     const clap_output_events_t* out);

    static uint32_t CLAP_ABI audioPortsCount(const clap_plugin_t* plugin, bool isInput);
    static bool CLAP_ABI audioPortsGet(const clap_plugin_t* plugin, uint32_t index, bool isInput,
                                       clap_audio_port_info_t* info);

    static uint32_t CLAP_ABI notePortsCount(const clap_plugin_t* plugin, bool isInput);
    static bool CLAP_ABI notePortsGet(const clap_plugin_t* plugin, uint32_t index, bool isInput,
                                      clap_note_port_info_t* info);

    static uint32_t CLAP_ABI tailGet(const clap_plugin_t* plugin);

    static bool CLAP_ABI stateSave(const clap_plugin_t* plugin, const clap_ostream_t* stream);
    static bool CLAP_ABI stateLoad(const clap_plugin_t* plugin, const clap_istream_t* stream);

private:
    // Creado por Israel Torres
    // El día 26/11/2026 19:42
    // alientostd@gmail.com
    bool init();
    bool activate(double sampleRate, uint32_t minFrames, uint32_t maxFrames);
    void deactivate();
    bool startProcessing();
    void stopProcessing();
    void reset();
    clap_process_status process(const clap_process_t* processData);
    const void* getExtension(const char* id);
    void onMainThread();
    void requestParamRescan();

    // Creado por Israel Torres
    // El día 26/11/2026 19:42
    // alientostd@gmail.com
    void applyEvents(const clap_input_events_t* events);
    void sendMidiEvents(const clap_output_events_t* events);
    void setParamValue(int index, double value);
    double paramValue(int index) const;
    void syncDSP();

    // Creado por Israel Torres
    // El día 26/11/2026 19:42
    // alientostd@gmail.com
    clap_plugin_t plugin_;

    // Creado por Israel Torres
    // El día 26/11/2026 19:42
    // alientostd@gmail.com
    const clap_host_t* host_;

    // Creado por Israel Torres
    // El día 26/11/2026 19:42
    // alientostd@gmail.com
    StudioTriggerTurboDSP dsp_;

    // Creado por Israel Torres
    // El día 26/11/2026 19:42
    // alientostd@gmail.com
    double params_[StudioTriggerTurboDSP::kParamCount];
};

// Creado por Israel Torres
// El día 26/11/2026 19:42
// alientostd@gmail.com
static const clap_plugin_params_t kParamsExtension = {
    StudioTriggerTurboCLAP::paramsCount,    StudioTriggerTurboCLAP::paramsGetInfo,
    StudioTriggerTurboCLAP::paramsGetValue, StudioTriggerTurboCLAP::paramsValueToText,
    StudioTriggerTurboCLAP::paramsTextToValue, StudioTriggerTurboCLAP::paramsFlush};

// Creado por Israel Torres
// El día 26/11/2026 19:42
// alientostd@gmail.com
static const clap_plugin_audio_ports_t kAudioPortsExtension = {
    StudioTriggerTurboCLAP::audioPortsCount, StudioTriggerTurboCLAP::audioPortsGet};

// Creado por Israel Torres
// El día 26/11/2026 19:42
// alientostd@gmail.com
static const clap_plugin_note_ports_t kNotePortsExtension = {
    StudioTriggerTurboCLAP::notePortsCount, StudioTriggerTurboCLAP::notePortsGet};

// Creado por Israel Torres
// El día 26/11/2026 19:42
// alientostd@gmail.com
static const clap_plugin_tail_t kTailExtension = {StudioTriggerTurboCLAP::tailGet};

// Creado por Israel Torres
// El día 26/11/2026 19:42
// alientostd@gmail.com
static const clap_plugin_state_t kStateExtension = {StudioTriggerTurboCLAP::stateSave,
                                                    StudioTriggerTurboCLAP::stateLoad};

// Creado por Israel Torres
// El día 26/11/2026 19:42
// alientostd@gmail.com
StudioTriggerTurboCLAP::StudioTriggerTurboCLAP(const clap_host_t* host)
    : host_(host)
{
    plugin_.desc = &kPluginDescriptor;
    plugin_.plugin_data = this;
    plugin_.init = &StudioTriggerTurboCLAP::pluginInit;
    plugin_.destroy = &StudioTriggerTurboCLAP::pluginDestroy;
    plugin_.activate = &StudioTriggerTurboCLAP::pluginActivate;
    plugin_.deactivate = &StudioTriggerTurboCLAP::pluginDeactivate;
    plugin_.start_processing = &StudioTriggerTurboCLAP::pluginStartProcessing;
    plugin_.stop_processing = &StudioTriggerTurboCLAP::pluginStopProcessing;
    plugin_.reset = &StudioTriggerTurboCLAP::pluginReset;
    plugin_.process = &StudioTriggerTurboCLAP::pluginProcess;
    plugin_.get_extension = &StudioTriggerTurboCLAP::pluginGetExtension;
    plugin_.on_main_thread = &StudioTriggerTurboCLAP::pluginOnMainThread;

    for (int i = 0; i < StudioTriggerTurboDSP::kParamCount; ++i)
        params_[i] = kParamDescriptions[i].defaultValue;
}

// Creado por Israel Torres
// El día 26/11/2026 19:42
// alientostd@gmail.com
StudioTriggerTurboCLAP::~StudioTriggerTurboCLAP()
{
    dsp_.release();
}

// Creado por Israel Torres
// El día 26/11/2026 19:42
// alientostd@gmail.com
bool CLAP_ABI StudioTriggerTurboCLAP::pluginInit(const clap_plugin_t* plugin)
{
    return self(plugin)->init();
}

// Creado por Israel Torres
// El día 26/11/2026 19:42
// alientostd@gmail.com
void CLAP_ABI StudioTriggerTurboCLAP::pluginDestroy(const clap_plugin_t* plugin)
{
    delete self(plugin);
}

// Creado por Israel Torres
// El día 26/11/2026 19:42
// alientostd@gmail.com
bool CLAP_ABI StudioTriggerTurboCLAP::pluginActivate(const clap_plugin_t* plugin,
                                                     double sampleRate, uint32_t minFrames,
                                                     uint32_t maxFrames)
{
    return self(plugin)->activate(sampleRate, minFrames, maxFrames);
}

// Creado por Israel Torres
// El día 26/11/2026 19:42
// alientostd@gmail.com
void CLAP_ABI StudioTriggerTurboCLAP::pluginDeactivate(const clap_plugin_t* plugin)
{
    self(plugin)->deactivate();
}

// Creado por Israel Torres
// El día 26/11/2026 19:42
// alientostd@gmail.com
bool CLAP_ABI StudioTriggerTurboCLAP::pluginStartProcessing(const clap_plugin_t* plugin)
{
    return self(plugin)->startProcessing();
}

// Creado por Israel Torres
// El día 26/11/2026 19:42
// alientostd@gmail.com
void CLAP_ABI StudioTriggerTurboCLAP::pluginStopProcessing(const clap_plugin_t* plugin)
{
    self(plugin)->stopProcessing();
}

// Creado por Israel Torres
// El día 26/11/2026 19:42
// alientostd@gmail.com
void CLAP_ABI StudioTriggerTurboCLAP::pluginReset(const clap_plugin_t* plugin)
{
    self(plugin)->reset();
}

// Creado por Israel Torres
// El día 26/11/2026 19:42
// alientostd@gmail.com
clap_process_status CLAP_ABI StudioTriggerTurboCLAP::pluginProcess(
    const clap_plugin_t* plugin, const clap_process_t* process)
{
    return self(plugin)->process(process);
}

// Creado por Israel Torres
// El día 26/11/2026 19:42
// alientostd@gmail.com
const void* CLAP_ABI StudioTriggerTurboCLAP::pluginGetExtension(const clap_plugin_t* plugin,
                                                                const char* id)
{
    return self(plugin)->getExtension(id);
}

// Creado por Israel Torres
// El día 26/11/2026 19:42
// alientostd@gmail.com
void CLAP_ABI StudioTriggerTurboCLAP::pluginOnMainThread(const clap_plugin_t* plugin)
{
    self(plugin)->onMainThread();
}

// Creado por Israel Torres
// El día 26/11/2026 19:42
// alientostd@gmail.com
bool StudioTriggerTurboCLAP::init()
{
    return true;
}

// Creado por Israel Torres
// El día 26/11/2026 19:42
// alientostd@gmail.com
bool StudioTriggerTurboCLAP::activate(double sampleRate, uint32_t, uint32_t)
{
    for (int i = 0; i < StudioTriggerTurboDSP::kParamCount; ++i)
        dsp_.setParam(i, params_[i]);

    return dsp_.prepare(sampleRate);
}

// Creado por Israel Torres
// El día 26/11/2026 19:42
// alientostd@gmail.com
void StudioTriggerTurboCLAP::deactivate()
{
    dsp_.release();
}

// Creado por Israel Torres
// El día 26/11/2026 19:42
// alientostd@gmail.com
bool StudioTriggerTurboCLAP::startProcessing()
{
    return true;
}

// Creado por Israel Torres
// El día 26/11/2026 19:42
// alientostd@gmail.com
void StudioTriggerTurboCLAP::stopProcessing()
{
}

// Creado por Israel Torres
// El día 26/11/2026 19:42
// alientostd@gmail.com
void StudioTriggerTurboCLAP::reset()
{
    dsp_.reset();
}

// Creado por Israel Torres
// El día 26/11/2026 19:42
// alientostd@gmail.com
clap_process_status StudioTriggerTurboCLAP::process(const clap_process_t* processData)
{
    if (processData == nullptr)
        return CLAP_PROCESS_ERROR;

    if (processData->in_events != nullptr)
        applyEvents(processData->in_events);

    syncDSP();

    const uint32_t frames = processData->frames_count;
    if (frames == 0)
        return CLAP_PROCESS_CONTINUE;
    if (frames > 0x7FFFFFFFu)
        return CLAP_PROCESS_ERROR;

    const int sampleCount = static_cast<int>(frames);
    const clap_audio_buffer_t* input =
        (processData->audio_inputs_count > 0) ? &processData->audio_inputs[0] : nullptr;
    clap_audio_buffer_t* output =
        (processData->audio_outputs_count > 0) ? &processData->audio_outputs[0] : nullptr;

    if (output != nullptr)
        output->constant_mask = 0;

    const bool hasInput32 = (input != nullptr && input->data32 != nullptr);
    const bool hasInput64 = (input != nullptr && input->data64 != nullptr);
    const bool hasOutput32 = (output != nullptr && output->data32 != nullptr);
    const bool hasOutput64 = (output != nullptr && output->data64 != nullptr);

    const float* inputLeft32 = (hasInput32 && input->channel_count > 0) ? input->data32[0] : nullptr;
    const float* inputRight32 =
        (hasInput32 && input->channel_count > 1) ? input->data32[1] : inputLeft32;
    const double* inputLeft64 =
        (hasInput64 && input->channel_count > 0) ? input->data64[0] : nullptr;
    const double* inputRight64 =
        (hasInput64 && input->channel_count > 1) ? input->data64[1] : inputLeft64;

    float* outputLeft32 = (hasOutput32 && output->channel_count > 0) ? output->data32[0] : nullptr;
    float* outputRight32 = (hasOutput32 && output->channel_count > 1) ? output->data32[1] : nullptr;
    double* outputLeft64 =
        (hasOutput64 && output->channel_count > 0) ? output->data64[0] : nullptr;
    double* outputRight64 =
        (hasOutput64 && output->channel_count > 1) ? output->data64[1] : nullptr;

    if (hasInput32 && hasOutput32)
        dsp_.process(inputLeft32, inputRight32, outputLeft32, outputRight32, sampleCount);
    else if (hasInput64 && hasOutput64)
        dsp_.process64(inputLeft64, inputRight64, outputLeft64, outputRight64, sampleCount);
    else if (hasInput32 && hasOutput64)
        dsp_.processToDouble(inputLeft32, inputRight32, outputLeft64, outputRight64, sampleCount);
    else if (hasInput64 && hasOutput32)
        dsp_.processToFloat(inputLeft64, inputRight64, outputLeft32, outputRight32, sampleCount);
    else if (hasInput32)
        dsp_.process(inputLeft32, inputRight32, nullptr, nullptr, sampleCount);
    else if (hasInput64)
        dsp_.process64(inputLeft64, inputRight64, nullptr, nullptr, sampleCount);
    else if (hasOutput32)
        dsp_.process(nullptr, nullptr, outputLeft32, outputRight32, sampleCount);
    else if (hasOutput64)
        dsp_.process64(nullptr, nullptr, outputLeft64, outputRight64, sampleCount);
    else
        dsp_.process(nullptr, nullptr, nullptr, nullptr, sampleCount);

    if (processData->out_events != nullptr)
        sendMidiEvents(processData->out_events);

    return CLAP_PROCESS_CONTINUE;
}

// Creado por Israel Torres
// El día 26/11/2026 19:42
// alientostd@gmail.com
const void* StudioTriggerTurboCLAP::getExtension(const char* id)
{
    if (id == nullptr)
        return nullptr;

    if (std::strcmp(id, CLAP_EXT_PARAMS) == 0)
        return &kParamsExtension;
    if (std::strcmp(id, CLAP_EXT_AUDIO_PORTS) == 0)
        return &kAudioPortsExtension;
    if (std::strcmp(id, CLAP_EXT_NOTE_PORTS) == 0)
        return &kNotePortsExtension;
    if (std::strcmp(id, CLAP_EXT_TAIL) == 0)
        return &kTailExtension;
    if (std::strcmp(id, CLAP_EXT_STATE) == 0)
        return &kStateExtension;

    return nullptr;
}

// Creado por Israel Torres
// El día 26/11/2026 19:42
// alientostd@gmail.com
void StudioTriggerTurboCLAP::onMainThread()
{
}

// Creado por Israel Torres
// El día 26/11/2026 19:42
// alientostd@gmail.com
void StudioTriggerTurboCLAP::requestParamRescan()
{
    if (host_ == nullptr || host_->get_extension == nullptr)
        return;

    const auto* hostParams =
        static_cast<const clap_host_params_t*>(host_->get_extension(host_, CLAP_EXT_PARAMS));
    if (hostParams != nullptr && hostParams->rescan != nullptr)
        hostParams->rescan(host_, CLAP_PARAM_RESCAN_VALUES);
}

// Creado por Israel Torres
// El día 26/11/2026 19:42
// alientostd@gmail.com
void StudioTriggerTurboCLAP::applyEvents(const clap_input_events_t* events)
{
    if (events == nullptr || events->size == nullptr || events->get == nullptr)
        return;

    const uint32_t count = events->size(events);
    for (uint32_t i = 0; i < count; ++i)
    {
        const clap_event_header_t* header = events->get(events, i);
        if (header == nullptr)
            continue;
        if (header->space_id != CLAP_CORE_EVENT_SPACE_ID)
            continue;
        if (header->type != CLAP_EVENT_PARAM_VALUE)
            continue;

        const clap_event_param_value_t* event =
            reinterpret_cast<const clap_event_param_value_t*>(header);
        setParamValue(static_cast<int>(event->param_id), event->value);
    }
}

// Creado por Israel Torres
// El día 26/11/2026 19:42
// alientostd@gmail.com
void StudioTriggerTurboCLAP::sendMidiEvents(const clap_output_events_t* events)
{
    if (events == nullptr || events->try_push == nullptr)
        return;

    const int count = dsp_.eventCount();
    const StudioTriggerTurboDSP::MidiEvent* source = dsp_.events();
    for (int i = 0; i < count; ++i)
    {
        const StudioTriggerTurboDSP::MidiEvent& midi = source[i];

        clap_event_note_t event = {};
        event.header.size = sizeof(event);
        event.header.time = static_cast<uint32_t>(midi.offset);
        event.header.space_id = CLAP_CORE_EVENT_SPACE_ID;
        event.header.type = ((midi.status & 0xF0) == 0x90) ? CLAP_EVENT_NOTE_ON
                                                           : CLAP_EVENT_NOTE_OFF;
        event.header.flags = 0;
        event.note_id = -1;
        event.port_index = 0;
        event.channel = static_cast<int16_t>(midi.status & 0x0F);
        event.key = static_cast<int16_t>(midi.data1);
        event.velocity = static_cast<double>(midi.data2) / 127.0;

        events->try_push(events, &event.header);
    }
}

// Creado por Israel Torres
// El día 26/11/2026 19:42
// alientostd@gmail.com
void StudioTriggerTurboCLAP::setParamValue(int index, double value)
{
    if (index < 0 || index >= StudioTriggerTurboDSP::kParamCount)
        return;

    const ParamDescription& description = kParamDescriptions[index];
    if (value < description.minValue)
        value = description.minValue;
    else if (value > description.maxValue)
        value = description.maxValue;

    params_[index] = std::floor(value + 0.5);

    // Modificado por Israel Torres
    // El día 27/11/2026 13:35
    // alientostd@gmail.com
    if (index == StudioTriggerTurboDSP::kMinVelocity)
    {
        if (params_[StudioTriggerTurboDSP::kMinVelocity]
            > params_[StudioTriggerTurboDSP::kMaxVelocity])
            params_[StudioTriggerTurboDSP::kMinVelocity]
                = params_[StudioTriggerTurboDSP::kMaxVelocity];
    }
    else if (index == StudioTriggerTurboDSP::kMaxVelocity)
    {
        if (params_[StudioTriggerTurboDSP::kMaxVelocity]
            < params_[StudioTriggerTurboDSP::kMinVelocity])
            params_[StudioTriggerTurboDSP::kMaxVelocity]
                = params_[StudioTriggerTurboDSP::kMinVelocity];
    }
}

// Creado por Israel Torres
// El día 26/11/2026 19:42
// alientostd@gmail.com
double StudioTriggerTurboCLAP::paramValue(int index) const
{
    if (index < 0 || index >= StudioTriggerTurboDSP::kParamCount)
        return 0.0;

    return params_[index];
}

// Creado por Israel Torres
// El día 26/11/2026 19:42
// alientostd@gmail.com
void StudioTriggerTurboCLAP::syncDSP()
{
    for (int i = 0; i < StudioTriggerTurboDSP::kParamCount; ++i)
        dsp_.setParam(i, params_[i]);
}

// Creado por Israel Torres
// El día 26/11/2026 19:42
// alientostd@gmail.com
uint32_t CLAP_ABI StudioTriggerTurboCLAP::paramsCount(const clap_plugin_t*)
{
    return StudioTriggerTurboDSP::kParamCount;
}

// Creado por Israel Torres
// El día 26/11/2026 19:42
// alientostd@gmail.com
bool CLAP_ABI StudioTriggerTurboCLAP::paramsGetInfo(const clap_plugin_t*, uint32_t index,
                                                    clap_param_info_t* info)
{
    if (info == nullptr || index >= StudioTriggerTurboDSP::kParamCount)
        return false;

    // Modificado por Israel Torres
    // El día 27/11/2026 13:35
    // alientostd@gmail.com
    const ParamDescription& description = kParamDescriptions[kParamOrder[index]];
    std::memset(info, 0, sizeof(*info));
    info->id = description.id;
    info->flags = CLAP_PARAM_IS_AUTOMATABLE | CLAP_PARAM_IS_STEPPED;
    std::snprintf(info->name, sizeof(info->name), "%s", description.name);
    info->min_value = description.minValue;
    info->max_value = description.maxValue;
    info->default_value = description.defaultValue;
    info->cookie = nullptr;
    return true;
}

// Creado por Israel Torres
// El día 26/11/2026 19:42
// alientostd@gmail.com
bool CLAP_ABI StudioTriggerTurboCLAP::paramsGetValue(const clap_plugin_t* plugin, clap_id id,
                                                     double* value)
{
    if (value == nullptr || id >= StudioTriggerTurboDSP::kParamCount)
        return false;

    *value = self(plugin)->paramValue(static_cast<int>(id));
    return true;
}

// Creado por Israel Torres
// El día 26/11/2026 19:42
// alientostd@gmail.com
bool CLAP_ABI StudioTriggerTurboCLAP::paramsValueToText(const clap_plugin_t*, clap_id id,
                                                        double value, char* buffer,
                                                        uint32_t capacity)
{
    if (buffer == nullptr || capacity == 0 || id >= StudioTriggerTurboDSP::kParamCount)
        return false;

    const ParamDescription& description = kParamDescriptions[id];
    if (value < description.minValue)
        value = description.minValue;
    else if (value > description.maxValue)
        value = description.maxValue;

    std::snprintf(buffer, capacity, "%d", static_cast<int>(std::llround(value)));
    return true;
}

// Creado por Israel Torres
// El día 26/11/2026 19:42
// alientostd@gmail.com
bool CLAP_ABI StudioTriggerTurboCLAP::paramsTextToValue(const clap_plugin_t* plugin, clap_id id,
                                                        const char* text, double* value)
{
    if (plugin == nullptr || text == nullptr || value == nullptr
        || id >= StudioTriggerTurboDSP::kParamCount)
        return false;

    char* end = nullptr;
    const double parsed = std::strtod(text, &end);
    if (end == text)
        return false;

    const ParamDescription& description = kParamDescriptions[id];
    double result = std::floor(parsed + 0.5);
    if (result < description.minValue)
        result = description.minValue;
    else if (result > description.maxValue)
        result = description.maxValue;

    // Modificado por Israel Torres
    // El día 27/11/2026 13:35
    // alientostd@gmail.com
    const StudioTriggerTurboCLAP* object = self(plugin);
    if (id == StudioTriggerTurboDSP::kMinVelocity)
    {
        if (result > object->params_[StudioTriggerTurboDSP::kMaxVelocity])
            result = object->params_[StudioTriggerTurboDSP::kMaxVelocity];
    }
    else if (id == StudioTriggerTurboDSP::kMaxVelocity)
    {
        if (result < object->params_[StudioTriggerTurboDSP::kMinVelocity])
            result = object->params_[StudioTriggerTurboDSP::kMinVelocity];
    }

    *value = result;
    return true;
}

// Creado por Israel Torres
// El día 26/11/2026 19:42
// alientostd@gmail.com
void CLAP_ABI StudioTriggerTurboCLAP::paramsFlush(const clap_plugin_t* plugin,
                                                  const clap_input_events_t* in,
                                                  const clap_output_events_t*)
{
    self(plugin)->applyEvents(in);
}

// Creado por Israel Torres
// El día 26/11/2026 19:42
// alientostd@gmail.com
uint32_t CLAP_ABI StudioTriggerTurboCLAP::audioPortsCount(const clap_plugin_t*, bool)
{
    return 1;
}

// Creado por Israel Torres
// El día 26/11/2026 19:42
// alientostd@gmail.com
bool CLAP_ABI StudioTriggerTurboCLAP::audioPortsGet(const clap_plugin_t*, uint32_t index,
                                                    bool isInput, clap_audio_port_info_t* info)
{
    if (index != 0 || info == nullptr)
        return false;

    std::memset(info, 0, sizeof(*info));
    info->id = isInput ? 0u : 1u;
    std::snprintf(info->name, sizeof(info->name), "%s", isInput ? "Input" : "Output");
    info->flags = CLAP_AUDIO_PORT_IS_MAIN;
    info->channel_count = 2;
    info->port_type = CLAP_PORT_STEREO;
    info->in_place_pair = CLAP_INVALID_ID;
    return true;
}

// Creado por Israel Torres
// El día 26/11/2026 19:42
// alientostd@gmail.com
uint32_t CLAP_ABI StudioTriggerTurboCLAP::notePortsCount(const clap_plugin_t*, bool isInput)
{
    return isInput ? 0u : 1u;
}

// Creado por Israel Torres
// El día 26/11/2026 19:42
// alientostd@gmail.com
bool CLAP_ABI StudioTriggerTurboCLAP::notePortsGet(const clap_plugin_t*, uint32_t index,
                                                   bool isInput, clap_note_port_info_t* info)
{
    if (isInput || index != 0 || info == nullptr)
        return false;

    std::memset(info, 0, sizeof(*info));
    info->id = 0;
    info->supported_dialects = CLAP_NOTE_DIALECT_CLAP | CLAP_NOTE_DIALECT_MIDI;
    info->preferred_dialect = CLAP_NOTE_DIALECT_CLAP;
    std::snprintf(info->name, sizeof(info->name), "%s", "MIDI Out");
    return true;
}

// Creado por Israel Torres
// El día 26/11/2026 19:42
// alientostd@gmail.com
uint32_t CLAP_ABI StudioTriggerTurboCLAP::tailGet(const clap_plugin_t*)
{
    return 0;
}

// Creado por Israel Torres
// El día 26/11/2026 19:42
// alientostd@gmail.com
bool CLAP_ABI StudioTriggerTurboCLAP::stateSave(const clap_plugin_t* plugin,
                                                const clap_ostream_t* stream)
{
    if (stream == nullptr || stream->write == nullptr)
        return false;

    // Modificado por Israel Torres
    // El día 27/11/2026 13:35
    // alientostd@gmail.com
    const uint32_t magic = kStateMagic;
    const uint32_t version = 2;
    if (!writeExact(stream, &magic, sizeof(magic)))
        return false;
    if (!writeExact(stream, &version, sizeof(version)))
        return false;

    const StudioTriggerTurboCLAP* object = self(plugin);
    for (int i = 0; i < StudioTriggerTurboDSP::kParamCount; ++i)
    {
        const double value = object->paramValue(i);
        if (!writeExact(stream, &value, sizeof(value)))
            return false;
    }

    return true;
}

// Creado por Israel Torres
// El día 26/11/2026 19:42
// alientostd@gmail.com
bool CLAP_ABI StudioTriggerTurboCLAP::stateLoad(const clap_plugin_t* plugin,
                                                const clap_istream_t* stream)
{
    if (stream == nullptr || stream->read == nullptr)
        return false;

    // Modificado por Israel Torres
    // El día 27/11/2026 13:35
    // alientostd@gmail.com
    uint32_t magic = 0;
    uint32_t version = 0;
    if (!readExact(stream, &magic, sizeof(magic)))
        return false;
    if (!readExact(stream, &version, sizeof(version)))
        return false;
    if (magic != kStateMagic)
        return false;

    int count = 0;
    if (version == 1)
        count = 8;
    else if (version == 2)
        count = StudioTriggerTurboDSP::kParamCount;
    else
        return false;

    StudioTriggerTurboCLAP* object = self(plugin);
    for (int i = 0; i < count; ++i)
    {
        double value = 0.0;
        if (!readExact(stream, &value, sizeof(value)))
            return false;
        object->setParamValue(i, value);
    }

    if (version == 1)
    {
        object->setParamValue(StudioTriggerTurboDSP::kMultiplier, 1.0);
        object->setParamValue(StudioTriggerTurboDSP::kMinVelocity, 0.0);
        object->setParamValue(StudioTriggerTurboDSP::kMaxVelocity, 127.0);
    }

    object->requestParamRescan();
    return true;
}

// Creado por Israel Torres
// El día 26/11/2026 19:42
// alientostd@gmail.com
static uint32_t CLAP_ABI factoryGetPluginCount(const clap_plugin_factory_t*)
{
    return 1;
}

// Creado por Israel Torres
// El día 26/11/2026 19:42
// alientostd@gmail.com
static const clap_plugin_descriptor_t* CLAP_ABI factoryGetPluginDescriptor(
    const clap_plugin_factory_t*, uint32_t index)
{
    return (index == 0) ? &kPluginDescriptor : nullptr;
}

// Creado por Israel Torres
// El día 26/11/2026 19:42
// alientostd@gmail.com
static const clap_plugin_t* CLAP_ABI factoryCreatePlugin(const clap_plugin_factory_t*,
                                                         const clap_host_t* host,
                                                         const char* pluginId)
{
    if (pluginId == nullptr || std::strcmp(pluginId, kPluginId) != 0)
        return nullptr;

    StudioTriggerTurboCLAP* plugin = new StudioTriggerTurboCLAP(host);
    return plugin->clapPlugin();
}

// Creado por Israel Torres
// El día 26/11/2026 19:42
// alientostd@gmail.com
static const clap_plugin_factory_t kPluginFactory = {factoryGetPluginCount,
                                                     factoryGetPluginDescriptor,
                                                     factoryCreatePlugin};

// Creado por Israel Torres
// El día 26/11/2026 19:42
// alientostd@gmail.com
static bool CLAP_ABI entryInit(const char*)
{
    return true;
}

// Creado por Israel Torres
// El día 26/11/2026 19:42
// alientostd@gmail.com
static void CLAP_ABI entryDeinit()
{
}

// Creado por Israel Torres
// El día 26/11/2026 19:42
// alientostd@gmail.com
static const void* CLAP_ABI entryGetFactory(const char* factoryId)
{
    if (factoryId == nullptr)
        return nullptr;
    if (std::strcmp(factoryId, CLAP_PLUGIN_FACTORY_ID) != 0)
        return nullptr;
    return &kPluginFactory;
}

} // namespace alientos

// Creado por Israel Torres
// El día 26/11/2026 19:42
// alientostd@gmail.com
extern "C" CLAP_EXPORT const clap_plugin_entry_t clap_entry = {CLAP_VERSION_INIT,
                                                               alientos::entryInit,
                                                               alientos::entryDeinit,
                                                               alientos::entryGetFactory};
