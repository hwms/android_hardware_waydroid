// SPDX-License-Identifier: Apache-2.0
#include "../hwcomposer/resize-hotplug.h"

#include <cassert>
#include <iostream>

using waydroid::ResizeHotplugQueue;
using waydroid::ResizeMode;

constexpr ResizeMode initial{960, 980};
constexpr ResizeMode a{820, 880};
constexpr ResizeMode b{1080, 900};

static void reversal_before_timer_expiry() {
    ResizeHotplugQueue queue;
    queue.initialize(initial);
    queue.enqueue(a);

    // The host configures B before the A hotplug reaches the next present.
    assert(!queue.will_report(b));
    assert(queue.advertised() == initial);
    assert(queue.publish_next());
    // The synchronous Android callback queries the marked snapshot, not B.
    assert(queue.advertised() == a);

    // Back to A just before the timer expires: omitting the trailing hotplug
    // is now safe, because Android was told A rather than B.
    assert(queue.will_report(a));
    assert(!queue.publish_next());
    assert(queue.advertised() == a);
}

static void reversal_before_first_present() {
    ResizeHotplugQueue queue;
    queue.initialize(initial);
    queue.enqueue(a);
    // Don't drop the reversal just because Android has `initial` now. A
    // different queued hotplug would still change its size on the next frame.
    assert(!queue.will_report(initial));
    queue.enqueue(initial);
    assert(queue.publish_next());
    assert(queue.advertised() == initial);
}

static void timer_before_present_uses_latest_mode() {
    ResizeHotplugQueue queue;
    queue.initialize(initial);
    queue.enqueue(a);
    assert(!queue.will_report(b));
    queue.enqueue(b);
    assert(queue.will_report(b));
    assert(queue.publish_next());
    assert(queue.advertised() == b);
    assert(!queue.publish_next());
}

static void configure_during_hotplug_callback_is_not_lost() {
    ResizeHotplugQueue queue;
    queue.initialize(initial);
    queue.enqueue(a);
    assert(queue.publish_next());
    queue.enqueue(b);
    // Reading the mode during the callback still returns both dimensions of A.
    assert(queue.advertised() == a);
    // There is no post-callback clear of the pending event for B.
    assert(queue.publish_next());
    assert(queue.advertised() == b);
    assert(!queue.publish_next());
}

static void recalibration_does_not_replace_published_mode() {
    ResizeHotplugQueue queue;
    queue.initialize(initial);
    queue.enqueue(a);
    assert(queue.publish_next());
    queue.initialize(b);
    assert(queue.advertised() == a);
}

int main() {
    reversal_before_timer_expiry();
    reversal_before_first_present();
    timer_before_present_uses_latest_mode();
    configure_during_hotplug_callback_is_not_lost();
    recalibration_does_not_replace_published_mode();
    std::cout << "resize hotplug queue: 5 cases passed\n";
}
