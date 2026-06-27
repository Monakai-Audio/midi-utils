#include "midi-utils/MidiHandler.h"

namespace monakai::midi {

void MidiHandler::addCallback(Callback callback)
{
    std::lock_guard<std::mutex> lock(mutex_);
    callbacks_.push_back(std::move(callback));
}

void MidiHandler::removeAllCallbacks()
{
    std::lock_guard<std::mutex> lock(mutex_);
    callbacks_.clear();
}

void MidiHandler::dispatch(const MidiMessage& message)
{
    std::vector<Callback> callbacksCopy;
    {
        std::lock_guard<std::mutex> lock(mutex_);
        callbacksCopy = callbacks_;
    }

    for (const auto& callback : callbacksCopy)
    {
        if (callback)
            callback(message);
    }
}

} // namespace monakai::midi
