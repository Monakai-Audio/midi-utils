#include "midi-utils/MidiNoteProcessor.h"
#include <algorithm>
#include <cmath>

namespace monakai::midi {

void MidiNoteProcessor::setOutputCallback(OutputCallback callback)
{
    callback_ = std::move(callback);
}

void MidiNoteProcessor::processNoteOn(int channel, int noteNumber, float velocity)
{
    if (callback_)
    {
        callback_({ true,
                    channel,
                    noteNumber,
                    applyVelocityCurve(velocity) });
    }
}

void MidiNoteProcessor::processNoteOff(int channel, int noteNumber)
{
    if (callback_)
    {
        callback_({ false, channel, noteNumber, 0.0f });
    }
}

void MidiNoteProcessor::setVelocityCurve(float exponent)
{
    velocityExponent_ = std::max(0.1f, exponent);
}

float MidiNoteProcessor::applyVelocityCurve(float velocity) const
{
    velocity = std::clamp(velocity, 0.0f, 1.0f);
    return std::pow(velocity, velocityExponent_);
}

} // namespace monakai::midi
