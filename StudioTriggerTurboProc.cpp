// Creado por Israel Torres
// El día 26/11/2026 19:42
// alientostd@gmail.com

#include "StudioTriggerTurbo.h"

#include <cmath>

namespace alientos {

// Creado por Israel Torres
// El día 26/11/2026 19:42
// alientostd@gmail.com
StudioTriggerTurboDSP::StudioTriggerTurboDSP()
    : sampleRate_(44100.0)
    , prepared_(false)
    , openThreshold_(0.0)
    , closeThreshold_(0.0)
    , retriggerSamples_(0.0)
    , mix_(0.0)
    , velPeriod_(0.0)
    , threshLat_(0.0)
    , velocityMultiplier_(1.0)
    , minVelocity_(0.0)
    , maxVelocity_(127.0)
    , channel_(9)
    , note_(69)
    , onCmd_(0x99)
    , offCmd_(0x89)
    , trigWait_(0.0)
    , sent_(0)
    , sending_(0)
    , measuring_(0)
    , measCnt_(0.0)
    , maxVel_(0.0)
    , eventCount_(0)
{
    params_[kOpenThreshold] = -17.0;
    params_[kCloseThreshold] = -18.0;
    params_[kRetrigger] = 30.0;
    params_[kOriginalMix] = 0.0;
    params_[kMidiChannel] = 10.0;
    params_[kMidiNote] = 69.0;
    params_[kPeakInterval] = 1.0;
    params_[kTriggerAlign] = 1.0;
    params_[kMultiplier] = 1.0;
    params_[kMinVelocity] = 0.0;
    params_[kMaxVelocity] = 127.0;

    updateDerived();
}

// Creado por Israel Torres
// El día 26/11/2026 19:42
// alientostd@gmail.com
StudioTriggerTurboDSP::~StudioTriggerTurboDSP()
{
    release();
}

// Creado por Israel Torres
// El día 26/11/2026 19:42
// alientostd@gmail.com
bool StudioTriggerTurboDSP::prepare(double sampleRate)
{
    if (!(sampleRate > 0.0))
        return false;

    sampleRate_ = sampleRate;
    prepared_ = true;
    updateDerived();
    reset();
    return true;
}

// Creado por Israel Torres
// El día 26/11/2026 19:42
// alientostd@gmail.com
void StudioTriggerTurboDSP::release()
{
    prepared_ = false;
    reset();
}

// Creado por Israel Torres
// El día 26/11/2026 19:42
// alientostd@gmail.com
void StudioTriggerTurboDSP::reset()
{
    trigWait_ = 0.0;
    sent_ = 0;
    sending_ = 0;
    measuring_ = 0;
    measCnt_ = 0.0;
    maxVel_ = 0.0;
    eventCount_ = 0;
}

// Creado por Israel Torres
// El día 26/11/2026 19:42
// alientostd@gmail.com
void StudioTriggerTurboDSP::setParam(int index, double value)
{
    if (index < 0 || index >= kParamCount)
        return;

    double minimum = 0.0;
    double maximum = 0.0;

    switch (index)
    {
        case kOpenThreshold:
            minimum = -60.0;
            maximum = 6.0;
            break;
        case kCloseThreshold:
            minimum = -60.0;
            maximum = 6.0;
            break;
        case kRetrigger:
            minimum = 0.0;
            maximum = 200.0;
            break;
        case kOriginalMix:
            minimum = 0.0;
            maximum = 100.0;
            break;
        case kMidiChannel:
            minimum = 1.0;
            maximum = 16.0;
            break;
        case kMidiNote:
            minimum = 0.0;
            maximum = 127.0;
            break;
        case kPeakInterval:
            minimum = 1.0;
            maximum = 7.0;
            break;
        case kTriggerAlign:
            minimum = -5.0;
            maximum = 5.0;
            break;
        case kMultiplier:
            minimum = 1.0;
            maximum = 3.0;
            break;
        case kMinVelocity:
            minimum = 0.0;
            maximum = 127.0;
            break;
        case kMaxVelocity:
            minimum = 0.0;
            maximum = 127.0;
            break;
        default:
            return;
    }

    if (value < minimum)
        value = minimum;
    else if (value > maximum)
        value = maximum;

    // Modificado por Israel Torres
    // El día 26/11/2026 20:03
    // alientostd@gmail.com
    // El control se guarda como entero. Los calculos internos conservan decimales.
    const double rounded = std::floor(value + 0.5);
    if (params_[index] == rounded)
        return;

    params_[index] = rounded;

    // Modificado por Israel Torres
    // El día 27/11/2026 13:35
    // alientostd@gmail.com
    if (index == kMinVelocity || index == kMaxVelocity)
        applyVelocityRange(index);

    updateDerived();
}

// Creado por Israel Torres
// El día 26/11/2026 19:42
// alientostd@gmail.com
double StudioTriggerTurboDSP::param(int index) const
{
    if (index < 0 || index >= kParamCount)
        return 0.0;

    return params_[index];
}

// Creado por Israel Torres
// El día 26/11/2026 19:42
// alientostd@gmail.com
bool StudioTriggerTurboDSP::isPrepared() const
{
    return prepared_;
}

// Creado por Israel Torres
// El día 26/11/2026 19:42
// alientostd@gmail.com
double StudioTriggerTurboDSP::sampleRate() const
{
    return sampleRate_;
}

// Creado por Israel Torres
// El día 26/11/2026 19:42
// alientostd@gmail.com
int StudioTriggerTurboDSP::tailFrames() const
{
    return 0;
}

// Creado por Israel Torres
// El día 26/11/2026 19:42
// alientostd@gmail.com
void StudioTriggerTurboDSP::updateDerived()
{
    openThreshold_ = std::pow(2.0, params_[kOpenThreshold] / 6.0);
    closeThreshold_ = std::pow(2.0, params_[kCloseThreshold] / 6.0);
    retriggerSamples_ = (params_[kRetrigger] / 1000.0) * sampleRate_;
    mix_ = params_[kOriginalMix] / 100.0;
    velPeriod_ = (params_[kPeakInterval] / 1000.0) * sampleRate_;
    threshLat_ = (params_[kTriggerAlign] / 1000.0) * sampleRate_;

    // Modificado por Israel Torres
    // El día 27/11/2026 13:35
    // alientostd@gmail.com
    velocityMultiplier_ = params_[kMultiplier];
    minVelocity_ = params_[kMinVelocity];
    maxVelocity_ = params_[kMaxVelocity];
    if (maxVelocity_ < minVelocity_)
        maxVelocity_ = minVelocity_;

    channel_ = static_cast<int>(params_[kMidiChannel]) - 1;
    if (channel_ < 0)
        channel_ = 0;
    else if (channel_ > 15)
        channel_ = 15;

    note_ = static_cast<int>(params_[kMidiNote]);
    if (note_ < 0)
        note_ = 0;
    else if (note_ > 127)
        note_ = 127;

    onCmd_ = 0x90 | channel_;
    offCmd_ = 0x80 | channel_;
}

// Creado por Israel Torres
// El día 26/11/2026 19:42
// alientostd@gmail.com
void StudioTriggerTurboDSP::addEvent(int offset, int status, int data1, int data2)
{
    if (eventCount_ >= kMaxEvents)
        return;

    MidiEvent& event = events_[eventCount_];
    event.offset = offset;
    event.status = status;
    event.data1 = data1;
    event.data2 = data2;
    ++eventCount_;
}

// Creado por Israel Torres
// El día 26/11/2026 19:42
// alientostd@gmail.com
int StudioTriggerTurboDSP::alignedOffset(double triggerPos, int frames) const
{
    if (frames <= 0)
        return 0;

    double position = triggerPos - threshLat_;
    if (position < 0.0)
        position = 0.0;

    int offset = static_cast<int>(position);
    if (offset >= frames)
        offset = frames - 1;

    return offset;
}

// Creado por Israel Torres
// El día 27/11/2026 13:35
// alientostd@gmail.com
void StudioTriggerTurboDSP::applyVelocityRange(int changedIndex)
{
    if (changedIndex == kMinVelocity)
    {
        if (params_[kMinVelocity] > params_[kMaxVelocity])
            params_[kMinVelocity] = params_[kMaxVelocity];
    }
    else if (changedIndex == kMaxVelocity)
    {
        if (params_[kMaxVelocity] < params_[kMinVelocity])
            params_[kMaxVelocity] = params_[kMinVelocity];
    }
}

// Creado por Israel Torres
// El día 26/11/2026 19:42
// alientostd@gmail.com
int StudioTriggerTurboDSP::eventCount() const
{
    return eventCount_;
}

// Creado por Israel Torres
// El día 26/11/2026 19:42
// alientostd@gmail.com
const StudioTriggerTurboDSP::MidiEvent* StudioTriggerTurboDSP::events() const
{
    return events_;
}

// Creado por Israel Torres
// El día 26/11/2026 19:42
// alientostd@gmail.com
void StudioTriggerTurboDSP::clearEvents()
{
    eventCount_ = 0;
}

// Creado por Israel Torres
// El día 26/11/2026 19:42
// alientostd@gmail.com
template <typename TIn, typename TOut>
void StudioTriggerTurboDSP::processTyped(const TIn* inL, const TIn* inR, TOut* outL, TOut* outR,
                                         int frames)
{
    if (frames <= 0)
    {
        eventCount_ = 0;
        return;
    }

    if (!prepared_)
    {
        for (int i = 0; i < frames; ++i)
        {
            if (outL != nullptr)
                outL[i] = static_cast<TOut>(0.0);
            if (outR != nullptr)
                outR[i] = static_cast<TOut>(0.0);
        }
        eventCount_ = 0;
        return;
    }

    eventCount_ = 0;

    double pos = 0.0;
    double triggerPos = 0.0;

    for (int i = 0; i < frames; ++i)
    {
        pos += 1.0;
        trigWait_ += 1.0;

        const double leftIn = (inL != nullptr) ? static_cast<double>(inL[i]) : 0.0;
        const double rightIn = (inR != nullptr) ? static_cast<double>(inR[i]) : leftIn;

        // Modificado por Israel Torres
        // El día 26/11/2026 20:03
        // alientostd@gmail.com
        const double absLeft = std::fabs(leftIn);
        const double absRight = std::fabs(rightIn);
        const double level = absLeft > absRight ? absLeft : absRight;
        const double linvel = level < 1.0 ? level : 1.0;
        // Modificado por Israel Torres
        // El día 27/11/2026 13:35
        // alientostd@gmail.com
        double velocity = std::floor(maxVel_ * 127.0);
        velocity *= velocityMultiplier_;
        if (velocity < minVelocity_)
            velocity = minVelocity_;
        else if (velocity > maxVelocity_)
            velocity = maxVelocity_;

        if (linvel >= openThreshold_ && sent_ == 0 && sending_ == 0 && measuring_ == 0
            && trigWait_ >= retriggerSamples_)
        {
            measuring_ = 1;
            maxVel_ = linvel;
            measCnt_ = 0.0;
            triggerPos = pos;
        }

        if (measuring_ == 1)
        {
            measCnt_ += 1.0;
            if (measCnt_ >= velPeriod_)
            {
                measuring_ = 0;
                sending_ = 1;
                measCnt_ = 0.0;
            }
            else
            {
                maxVel_ = maxVel_ > linvel ? maxVel_ : linvel;
            }
        }

        if (sent_ == 0 && sending_ == 1)
        {
            sent_ = 1;
            sending_ = 0;
            trigWait_ = 0.0;

            double clampedVelocity = velocity;
            if (clampedVelocity < 0.0)
                clampedVelocity = 0.0;
            else if (clampedVelocity > 127.0)
                clampedVelocity = 127.0;

            addEvent(alignedOffset(triggerPos, frames), onCmd_, note_,
                     static_cast<int>(clampedVelocity));
        }

        if (linvel <= closeThreshold_ && sent_ == 1 && trigWait_ >= retriggerSamples_)
        {
            sent_ = 0;
            trigWait_ = 0.0;
            maxVel_ = 0.0;
            addEvent(alignedOffset(triggerPos, frames), offCmd_, note_, 0);
        }

        if (outL != nullptr)
            outL[i] = static_cast<TOut>(leftIn * mix_);
        if (outR != nullptr)
            outR[i] = static_cast<TOut>(rightIn * mix_);
    }
}

// Creado por Israel Torres
// El día 26/11/2026 19:42
// alientostd@gmail.com
void StudioTriggerTurboDSP::process(const float* inL, const float* inR, float* outL, float* outR,
                                    int frames)
{
    processTyped<float, float>(inL, inR, outL, outR, frames);
}

// Creado por Israel Torres
// El día 26/11/2026 19:42
// alientostd@gmail.com
void StudioTriggerTurboDSP::process64(const double* inL, const double* inR, double* outL,
                                      double* outR, int frames)
{
    processTyped<double, double>(inL, inR, outL, outR, frames);
}

// Creado por Israel Torres
// El día 26/11/2026 19:42
// alientostd@gmail.com
void StudioTriggerTurboDSP::processToDouble(const float* inL, const float* inR, double* outL,
                                            double* outR, int frames)
{
    processTyped<float, double>(inL, inR, outL, outR, frames);
}

// Creado por Israel Torres
// El día 26/11/2026 19:42
// alientostd@gmail.com
void StudioTriggerTurboDSP::processToFloat(const double* inL, const double* inR, float* outL,
                                           float* outR, int frames)
{
    processTyped<double, float>(inL, inR, outL, outR, frames);
}

} // namespace alientos
