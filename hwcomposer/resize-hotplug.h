// SPDX-License-Identifier: Apache-2.0
#pragma once

#include <optional>

namespace waydroid {

struct ResizeMode {
    int width;
    int height;

    constexpr bool operator==(const ResizeMode &other) const {
        return width == other.width && height == other.height;
    }
};

// Protected by the display's hotplug_mutex. Configure updates the window
// immediately, but Android must only see the immutable mode being published.
class ResizeHotplugQueue {
public:
    void initialize(ResizeMode mode) {
        if (!advertised_)
            advertised_ = mode;
    }

    void enqueue(ResizeMode mode) {
        queued_ = mode;
    }

    bool will_report(ResizeMode mode) const {
        // A queued notification may still change what Android sees, even if
        // the desired size matches the mode already advertised to Android.
        return queued_ ? *queued_ == mode : advertised_ && *advertised_ == mode;
    }

    bool publish_next() {
        if (!queued_)
            return false;
        advertised_ = queued_;
        queued_.reset();
        return true;
    }

    std::optional<ResizeMode> advertised() const { return advertised_; }

private:
    std::optional<ResizeMode> advertised_;
    std::optional<ResizeMode> queued_;
};

} // namespace waydroid
