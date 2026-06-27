#pragma once

#include <cstdint>
#include <optional>
#include <unordered_map>

namespace monakai::midi {

/**
 * Maps a MIDI Continuous Controller number to a parameter ID and value range.
 */
struct CCMapping
{
    int parameterId = -1;
    float minValue = 0.0f;
    float maxValue = 1.0f;
};

class MidiCCMapper
{
public:
    void mapCC(std::uint8_t ccNumber,
               int parameterId,
               float minValue = 0.0f,
               float maxValue = 1.0f);

    std::optional<CCMapping> getMapping(std::uint8_t ccNumber) const;
    void clear();

private:
    std::unordered_map<std::uint8_t, CCMapping> mappings_;
};

} // namespace monakai::midi
