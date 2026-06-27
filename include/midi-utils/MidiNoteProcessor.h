#pragma once

#include <cstdint>
#include <functional>

namespace monakai::midi {

/**
 * A normalized note event independent of any particular framework.
 */
struct NoteEvent
{
    bool isNoteOn = false;
    int channel = 1;
    int noteNumber = 0;
    float velocity = 0.0f;
};

/**
 * Processes note-on / note-off events and applies a simple velocity curve.
 *
 * No proprietary DSP is performed; this is purely a utility for normalizing
 * incoming note data.
 */
class MidiNoteProcessor
{
public:
    using OutputCallback = std::function<void(const NoteEvent&)>;

    void setOutputCallback(OutputCallback callback);

    void processNoteOn(int channel, int noteNumber, float velocity);
    void processNoteOff(int channel, int noteNumber);

    /**
     * Sets the velocity shaping exponent.
     * 1.0 = linear, >1.0 = louder at low velocities, <1.0 = softer.
     */
    void setVelocityCurve(float exponent);

private:
    OutputCallback callback_;
    float velocityExponent_ = 1.0f;

    float applyVelocityCurve(float velocity) const;
};

} // namespace monakai::midi
