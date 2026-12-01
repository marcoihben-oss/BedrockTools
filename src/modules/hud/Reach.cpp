#include "Reach.hpp"

#include <cmath>

namespace bedrocktools::modules::hud {

float ReachCounterSetting::clampToSlider(float value) noexcept {
    if (!std::isfinite(value)) {
        return kMinRange;
    }

    value = std::clamp(value, kMinRange, kMaxRange);

    // Snap to 0.5-block increments.
    const float steps = std::round((value - kMinRange) / kStep);
    return kMinRange + steps * kStep;
}

void ReachCounterSetting::setRangeFromSlider(float value) noexcept {
    m_range = clampToSlider(value);
}

void ReachCounterSetting::updateMeasuredDistance(float distance) noexcept {
    if (!std::isfinite(distance) || distance < 0.0f) {
        m_measuredDistance.reset();
        return;
    }

    m_measuredDistance = distance;
}

void ReachCounterSetting::clearMeasuredDistance() noexcept {
    m_measuredDistance.reset();
}

bool ReachCounterSetting::isWithinSelectedRange() const noexcept {
    return m_measuredDistance.has_value()
        && *m_measuredDistance <= m_range;
}

} // namespace bedrocktools::modules::hud
