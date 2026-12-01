#pragma once

#include <algorithm>
#include <optional>

namespace bedrocktools::modules::hud {

/**
 * Small reusable model for a Reach Counter / range-preview setting.
 *
 * This does NOT change Minecraft attack reach. It only stores a UI range
 * and accepts a measured distance for a HUD/preview to display.
 *
 * Bind your project's slider to setRangeFromSlider(), with min=3.0f,
 * max=10.0f, and step=0.5f.
 */
class ReachCounterSetting {
public:
    static constexpr float kMinRange = 3.0f;
    static constexpr float kMaxRange = 10.0f;
    static constexpr float kStep = 0.5f;

    ReachCounterSetting() = default;

    void setRangeFromSlider(float value) noexcept;
    [[nodiscard]] float range() const noexcept { return m_range; }

    // Supply a distance measured by your existing/legitimate target HUD.
    void updateMeasuredDistance(float distance) noexcept;
    void clearMeasuredDistance() noexcept;

    [[nodiscard]] std::optional<float> measuredDistance() const noexcept {
        return m_measuredDistance;
    }

    // True when a measured distance is within the selected display range.
    [[nodiscard]] bool isWithinSelectedRange() const noexcept;

private:
    static float clampToSlider(float value) noexcept;

    float m_range = kMinRange;
    std::optional<float> m_measuredDistance;
};

} // namespace bedrocktools::modules::hud
