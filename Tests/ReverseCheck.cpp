#include "../Source/Reverse.h"
#include <iostream>

bool check(int rate)
{
    undertow::Reverse effect, dry, mono;
    effect.prepare(rate);
    dry.prepare(rate);
    mono.prepare(rate);

    const double step = 2.0 / rate;
    const auto firstSwell = static_cast<int>(std::ceil(0.875 / step));
    const auto source = firstSwell - rate / 48;
    const auto beat = rate / 2;
    bool heardReverse = false;
    for (int i = 0; i <= beat; ++i)
    {
        const auto impulse = i == source ? 0.75f : 0.0f;
        float l = impulse, r = -impulse, d = impulse, m = impulse;
        float* stereo[] { &l, &r };
        float* bypass[] { &d };
        float* single[] { &m };
        const auto ppq = i * step;
        effect.process(stereo, 2, 0, ppq, step, 0, 0, 1, true);
        dry.process(bypass, 1, 0, ppq, step, 1, 0, 0, true);
        mono.process(single, 1, 0, ppq, step, 0, 0, 1, true);
        if (!std::isfinite(l) || d != impulse || std::abs(l + r) > 0.00001f
            || std::abs(l - m) > 0.00001f)
            return false;
        if ((i < firstSwell || i == beat) && l != impulse)
            return false;
        if (i >= firstSwell && i < beat && l > 0.01f)
        {
            if (std::abs(i - (2 * firstSwell - 1 - source)) > 2)
                return false;
            heardReverse = true;
        }
    }

    effect.reset();
    float left = 0.19f, right = -0.07f;
    float* samples[] { &left, &right };
    effect.process(samples, 2, 0, 1.99, step, 1, 1, 1, false);
    return heardReverse && left == 0.19f && right == -0.07f;
}

int main()
{
    for (const int rate : { 44100, 48000, 96000, 192000 })
        if (!check(rate))
        {
            std::cerr << "Reverse check failed at " << rate << " Hz\n";
            return 1;
        }
    return 0;
}
