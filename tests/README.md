## Host-side resize regression test

From the repository root, build and run the test using any C++17 compiler:

```sh
c++ -std=c++17 -Wall -Wextra -Werror tests/resize-hotplug-queue.cpp \
  -o /tmp/waydroid-resize-hotplug-test
/tmp/waydroid-resize-hotplug-test
```

The test uses the same mode queue as the HWC. It covers the timer's deduplication
decision, late presentation, and a configure arriving during a hotplug callback.
It does not start Android or exercise Wayland rendering.
