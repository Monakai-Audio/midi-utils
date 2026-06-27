#pragma once

#include <cstdint>
#include <functional>
#include <mutex>
#include <vector>

namespace monakai::midi {

/**
 * A simple, thread-safe MIDI message dispatcher.
 *
 * The message data is intentionally generic (raw bytes + timestamp) so this
 * class can be used with or without JUCE.
 */
struct MidiMessage
{
    double timestamp = 0.0;
    std::vector<std::uint8_t> data;
};

class MidiHandler
{
public:
    using Callback = std::function<void(const MidiMessage&)>;

    void addCallback(Callback callback);
    void removeAllCallbacks();
    void dispatch(const MidiMessage& message);

private:
    std::vector<Callback> callbacks_;
    mutable std::mutex mutex_;
};

} // namespace monakai::midi
