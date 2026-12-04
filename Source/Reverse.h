#pragma once
#include <algorithm>
#include <array>
#include <cmath>
#include <vector>

namespace undertow
{
class Reverse
{
public:
    void prepare(double rate)
    {
        sampleRate = rate;
        capacity = static_cast<int>(std::ceil(3.0 * rate)) + 8;
        for (auto& channel : ring)
            channel.assign(static_cast<std::size_t>(capacity), 0.0f);
        reset();
    }

    void reset() noexcept
    {
        write = available = remaining = total = read = 0;
        beatStarted = -1.0e30;
    }

    void process(float* const* audio, int channels, int i, double ppq, double quarterStep,
                 float pull, float length, float wet, bool playing) noexcept
    {
        const auto beat = std::floor(ppq);
        const auto window = 0.125 + 0.75 * static_cast<double>(length);
        const auto beatsLeft = beat + 1.0 - ppq;
        if (!playing)
            remaining = 0;
        if (playing && beat != beatStarted && beatsLeft <= window)
        {
            beatStarted = beat;
            total = static_cast<int>(std::round(beatsLeft / quarterStep));
            if (total > 1 && total <= available)
            {
                remaining = total;
                read = (write + capacity - 1) % capacity;
            }
        }

        float amount = 0.0f;
        if (remaining > 0)
        {
            const auto elapsed = total - remaining;
            const auto position = static_cast<float>(elapsed) / static_cast<float>(total - 1);
            const auto edge = std::max(1.0f, std::min(static_cast<float>(total) * 0.15f,
                                                      static_cast<float>(sampleRate * 0.008)));
            const auto fade = std::clamp(std::min(static_cast<float>(elapsed),
                                                  static_cast<float>(remaining - 1)) / edge, 0.0f, 1.0f);
            const auto swell = position * (1.0f + pull * (position - 1.0f));
            amount = wet * fade * swell;
        }

        for (int c = 0; c < channels; ++c)
        {
            auto& history = ring[static_cast<std::size_t>(c)];
            const auto dry = audio[c][i];
            if (remaining > 0)
                audio[c][i] = dry + amount * (history[static_cast<std::size_t>(read)] - dry);
            history[static_cast<std::size_t>(write)] = dry;
        }

        if (remaining > 0)
        {
            --remaining;
            read = (read + capacity - 1) % capacity;
        }
        if (++write == capacity)
            write = 0;
        available = std::min(available + 1, capacity / 2);
    }

private:
    std::array<std::vector<float>, 2> ring;
    double sampleRate = 48000.0;
    double beatStarted = -1.0e30;
    int capacity = 0, write = 0, available = 0, remaining = 0, total = 0, read = 0;
};
}
