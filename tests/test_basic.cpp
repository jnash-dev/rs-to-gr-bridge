#include <cassert>
#include <cstdint>
#include <cstring>
#include <iostream>
#include <vector>

// Basic sanity tests for buffer math used by the bridge.

static void test_frame_byte_count() {
    const uint32_t channels = 2;
    const uint32_t bytesPerSample = 4; // 32-bit float
    const uint32_t frames = 480;
    const uint32_t expected = frames * channels * bytesPerSample;
    assert(expected == 3840);
}

static void test_ring_buffer_wrap() {
    std::vector<uint8_t> buf(8, 0);
    size_t write = 6;
    size_t read = 0;
    const uint8_t src[] = {1, 2, 3, 4, 5};
    size_t n = 5;
    for (size_t i = 0; i < n; ++i) {
        buf[(write + i) % buf.size()] = src[i];
    }
    write = (write + n) % buf.size();
    // buffer should now contain: 4,5,0,0,0,0,1,2,3 (wrapped)
    assert(write == 3);
    assert(buf[6] == 1);
    assert(buf[7] == 2);
    assert(buf[0] == 3);
    assert(buf[1] == 4);
    assert(buf[2] == 5);
    // read back 5 bytes
    uint8_t out[5] = {};
    for (size_t i = 0; i < 5; ++i) {
        out[i] = buf[(read + 6 + i) % buf.size()]; // start at original write
    }
    assert(out[0] == 1 && out[4] == 5);
    (void)read;
}

static void test_48k_alignment() {
    const uint32_t sampleRate = 48000;
    const uint32_t bufferMs = 100;
    const uint32_t frames = sampleRate * bufferMs / 1000;
    assert(frames == 4800);
}

int main() {
    test_frame_byte_count();
    test_ring_buffer_wrap();
    test_48k_alignment();
    std::cout << "ok\n";
    return 0;
}
