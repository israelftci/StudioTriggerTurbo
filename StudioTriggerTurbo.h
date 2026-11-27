// Creado por Israel Torres
// El día 26/11/2026 19:42
// alientostd@gmail.com

#pragma once

namespace alientos {

// Creado por Israel Torres
// El día 26/11/2026 19:42
// alientostd@gmail.com
class StudioTriggerTurboDSP
{
public:
    // Creado por Israel Torres
    // El día 26/11/2026 19:42
    // alientostd@gmail.com
    // Modificado por Israel Torres
    // El día 27/11/2026 13:35
    // alientostd@gmail.com
    enum ParamId
    {
        kOpenThreshold = 0,
        kCloseThreshold = 1,
        kRetrigger = 2,
        kOriginalMix = 3,
        kMidiChannel = 4,
        kMidiNote = 5,
        kPeakInterval = 6,
        kTriggerAlign = 7,
        kMultiplier = 8,
        kMinVelocity = 9,
        kMaxVelocity = 10,
        kParamCount = 11
    };

    // Creado por Israel Torres
    // El día 26/11/2026 19:42
    // alientostd@gmail.com
    struct MidiEvent
    {
        // Creado por Israel Torres
        // El día 26/11/2026 19:42
        // alientostd@gmail.com
        int offset;

        // Creado por Israel Torres
        // El día 26/11/2026 19:42
        // alientostd@gmail.com
        int status;

        // Creado por Israel Torres
        // El día 26/11/2026 19:42
        // alientostd@gmail.com
        int data1;

        // Creado por Israel Torres
        // El día 26/11/2026 19:42
        // alientostd@gmail.com
        int data2;
    };

    // Creado por Israel Torres
    // El día 26/11/2026 19:42
    // alientostd@gmail.com
    // Modificado por Israel Torres
    // El día 26/11/2026 20:01
    // alientostd@gmail.com
    static constexpr int kMaxEvents = 8192;

    // Creado por Israel Torres
    // El día 26/11/2026 19:42
    // alientostd@gmail.com
    StudioTriggerTurboDSP();

    // Creado por Israel Torres
    // El día 26/11/2026 19:42
    // alientostd@gmail.com
    ~StudioTriggerTurboDSP();

    StudioTriggerTurboDSP(const StudioTriggerTurboDSP&) = delete;
    StudioTriggerTurboDSP& operator=(const StudioTriggerTurboDSP&) = delete;

    // Creado por Israel Torres
    // El día 26/11/2026 19:42
    // alientostd@gmail.com
    bool prepare(double sampleRate);

    // Creado por Israel Torres
    // El día 26/11/2026 19:42
    // alientostd@gmail.com
    void release();

    // Creado por Israel Torres
    // El día 26/11/2026 19:42
    // alientostd@gmail.com
    void reset();

    // Creado por Israel Torres
    // El día 26/11/2026 19:42
    // alientostd@gmail.com
    void setParam(int index, double value);

    // Creado por Israel Torres
    // El día 26/11/2026 19:42
    // alientostd@gmail.com
    double param(int index) const;

    // Creado por Israel Torres
    // El día 26/11/2026 19:42
    // alientostd@gmail.com
    bool isPrepared() const;

    // Creado por Israel Torres
    // El día 26/11/2026 19:42
    // alientostd@gmail.com
    double sampleRate() const;

    // Creado por Israel Torres
    // El día 26/11/2026 19:42
    // alientostd@gmail.com
    int tailFrames() const;

    // Creado por Israel Torres
    // El día 26/11/2026 19:42
    // alientostd@gmail.com
    void process(const float* inL, const float* inR, float* outL, float* outR, int frames);

    // Creado por Israel Torres
    // El día 26/11/2026 19:42
    // alientostd@gmail.com
    void process64(const double* inL, const double* inR, double* outL, double* outR, int frames);

    // Creado por Israel Torres
    // El día 26/11/2026 19:42
    // alientostd@gmail.com
    void processToDouble(const float* inL, const float* inR, double* outL, double* outR, int frames);

    // Creado por Israel Torres
    // El día 26/11/2026 19:42
    // alientostd@gmail.com
    void processToFloat(const double* inL, const double* inR, float* outL, float* outR, int frames);

    // Creado por Israel Torres
    // El día 26/11/2026 19:42
    // alientostd@gmail.com
    int eventCount() const;

    // Creado por Israel Torres
    // El día 26/11/2026 19:42
    // alientostd@gmail.com
    const MidiEvent* events() const;

    // Creado por Israel Torres
    // El día 26/11/2026 19:42
    // alientostd@gmail.com
    void clearEvents();

private:
    // Creado por Israel Torres
    // El día 26/11/2026 19:42
    // alientostd@gmail.com
    void updateDerived();

    // Creado por Israel Torres
    // El día 26/11/2026 19:42
    // alientostd@gmail.com
    void addEvent(int offset, int status, int data1, int data2);

    // Creado por Israel Torres
    // El día 26/11/2026 19:42
    // alientostd@gmail.com
    int alignedOffset(double triggerPos, int frames) const;

    // Creado por Israel Torres
    // El día 27/11/2026 13:35
    // alientostd@gmail.com
    void applyVelocityRange(int changedIndex);

    // Creado por Israel Torres
    // El día 26/11/2026 19:42
    // alientostd@gmail.com
    template <typename TIn, typename TOut>
    void processTyped(const TIn* inL, const TIn* inR, TOut* outL, TOut* outR, int frames);

    // Creado por Israel Torres
    // El día 26/11/2026 19:42
    // alientostd@gmail.com
    double params_[kParamCount];

    // Creado por Israel Torres
    // El día 26/11/2026 19:42
    // alientostd@gmail.com
    double sampleRate_;

    // Creado por Israel Torres
    // El día 26/11/2026 19:42
    // alientostd@gmail.com
    bool prepared_;

    // Creado por Israel Torres
    // El día 26/11/2026 19:42
    // alientostd@gmail.com
    double openThreshold_;

    // Creado por Israel Torres
    // El día 26/11/2026 19:42
    // alientostd@gmail.com
    double closeThreshold_;

    // Creado por Israel Torres
    // El día 26/11/2026 19:42
    // alientostd@gmail.com
    double retriggerSamples_;

    // Creado por Israel Torres
    // El día 26/11/2026 19:42
    // alientostd@gmail.com
    double mix_;

    // Creado por Israel Torres
    // El día 26/11/2026 19:42
    // alientostd@gmail.com
    double velPeriod_;

    // Creado por Israel Torres
    // El día 26/11/2026 19:42
    // alientostd@gmail.com
    double threshLat_;

    // Creado por Israel Torres
    // El día 27/11/2026 13:35
    // alientostd@gmail.com
    double velocityMultiplier_;

    // Creado por Israel Torres
    // El día 27/11/2026 13:35
    // alientostd@gmail.com
    double minVelocity_;

    // Creado por Israel Torres
    // El día 27/11/2026 13:35
    // alientostd@gmail.com
    double maxVelocity_;

    // Creado por Israel Torres
    // El día 26/11/2026 19:42
    // alientostd@gmail.com
    int channel_;

    // Creado por Israel Torres
    // El día 26/11/2026 19:42
    // alientostd@gmail.com
    int note_;

    // Creado por Israel Torres
    // El día 26/11/2026 19:42
    // alientostd@gmail.com
    int onCmd_;

    // Creado por Israel Torres
    // El día 26/11/2026 19:42
    // alientostd@gmail.com
    int offCmd_;

    // Creado por Israel Torres
    // El día 26/11/2026 19:42
    // alientostd@gmail.com
    double trigWait_;

    // Creado por Israel Torres
    // El día 26/11/2026 19:42
    // alientostd@gmail.com
    int sent_;

    // Creado por Israel Torres
    // El día 26/11/2026 19:42
    // alientostd@gmail.com
    int sending_;

    // Creado por Israel Torres
    // El día 26/11/2026 19:42
    // alientostd@gmail.com
    int measuring_;

    // Creado por Israel Torres
    // El día 26/11/2026 19:42
    // alientostd@gmail.com
    double measCnt_;

    // Creado por Israel Torres
    // El día 26/11/2026 19:42
    // alientostd@gmail.com
    double maxVel_;

    // Creado por Israel Torres
    // El día 26/11/2026 19:42
    // alientostd@gmail.com
    MidiEvent events_[kMaxEvents];

    // Creado por Israel Torres
    // El día 26/11/2026 19:42
    // alientostd@gmail.com
    int eventCount_;
};

} // namespace alientos
