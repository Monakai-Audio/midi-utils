#include "midi-utils/MidiCCMapper.h"

namespace monakai::midi {

void MidiCCMapper::mapCC(std::uint8_t ccNumber,
                         int parameterId,
                         float minValue,
                         float maxValue)
{
    mappings_[ccNumber] = CCMapping{ parameterId, minValue, maxValue };
}

std::optional<CCMapping> MidiCCMapper::getMapping(std::uint8_t ccNumber) const
{
    auto it = mappings_.find(ccNumber);
    if (it != mappings_.end())
        return it->second;

    return std::nullopt;
}

void MidiCCMapper::clear()
{
    mappings_.clear();
}

} // namespace monakai::midi
