// SPDX-License-Identifier: Apache-2.0

#include <media/stagefright/Eac3JocDetector.h>

#include <gtest/gtest.h>

#include <vector>

#include "Eac3JocDetectorTestData.h"

namespace android {
namespace {

TEST(Eac3JocDetectorTest, DetectsJocExtensionTypeA) {
    EXPECT_EQ(detectEac3Joc(kJocFrames, sizeof(kJocFrames)), Eac3JocResult::kJoc);
}

TEST(Eac3JocDetectorTest, PlainEac3IsNotJoc) {
    EXPECT_EQ(detectEac3Joc(kPlain51Frames, sizeof(kPlain51Frames)),
              Eac3JocResult::kNotJoc);
}

TEST(Eac3JocDetectorTest, Ac3IsNotJoc) {
    EXPECT_EQ(detectEac3Joc(kAc3Frames, sizeof(kAc3Frames)), Eac3JocResult::kNotJoc);
}

// One 48 kHz AC-3 core, followed by substream D0 with chanmap and addbsi 01 10.
constexpr size_t kCoreSize = sizeof(kAc3Frames) / 2;
constexpr uint8_t kDependent[16] = {
    0x0b, 0x77, 0x40, 0x07, 0x3f, 0x80, 0x10, 0x20, 0x02, 0x08, 0x08, 0x80,
};

TEST(Eac3JocDetectorTest, ChecksDependentFrameAfterCore) {
    std::vector<uint8_t> au(kAc3Frames, kAc3Frames + kCoreSize);
    au.insert(au.end(), kDependent, kDependent + sizeof(kDependent));
    EXPECT_EQ(detectEac3Joc(au.data(), au.size()), Eac3JocResult::kJoc);
    EXPECT_EQ(detectEac3Joc(au.data(), au.size() - 1), Eac3JocResult::kUnknown);
    au[kCoreSize + 8] = 0; // addbsie = 0
    EXPECT_EQ(detectEac3Joc(au.data(), au.size()), Eac3JocResult::kNotJoc);
}

TEST(Eac3JocDetectorTest, CarriesCoreAcrossBuffersOnlyOnce) {
    bool pending = false;
    EXPECT_EQ(detectEac3Joc(kAc3Frames, kCoreSize, &pending), Eac3JocResult::kUnknown);
    EXPECT_TRUE(pending);
    EXPECT_EQ(detectEac3Joc(kDependent, sizeof(kDependent), &pending), Eac3JocResult::kJoc);
    EXPECT_FALSE(pending);
    EXPECT_EQ(detectEac3Joc(kDependent, sizeof(kDependent), &pending), Eac3JocResult::kUnknown);
    EXPECT_EQ(detectEac3Joc(kAc3Frames, kCoreSize, &pending), Eac3JocResult::kUnknown);
    EXPECT_EQ(detectEac3Joc(kAc3Frames, kCoreSize, &pending), Eac3JocResult::kNotJoc);
}

TEST(Eac3JocDetectorTest, TruncatedFrameIsUnknown) {
    EXPECT_EQ(detectEac3Joc(kJocFrames, kJocFrameSize / 2), Eac3JocResult::kUnknown);
}

TEST(Eac3JocDetectorTest, ResyncsWhenBufferStartsInsideAFrame) {
    // A buffer cut inside the first frame must still find the next frame.
    EXPECT_EQ(detectEac3Joc(kJocFrames + 7, sizeof(kJocFrames) - 7), Eac3JocResult::kJoc);
    EXPECT_EQ(detectEac3Joc(kPlain51Frames + 7, sizeof(kPlain51Frames) - 7),
              Eac3JocResult::kNotJoc);
}

TEST(Eac3JocDetectorTest, GarbageAndEmptyAreUnknown) {
    EXPECT_EQ(detectEac3Joc(kGarbage, sizeof(kGarbage)), Eac3JocResult::kUnknown);
    EXPECT_EQ(detectEac3Joc(kGarbage, 0), Eac3JocResult::kUnknown);
    EXPECT_EQ(detectEac3Joc(nullptr, 0), Eac3JocResult::kUnknown);
    EXPECT_EQ(detectEac3Joc(nullptr, 1024), Eac3JocResult::kUnknown);
}

} // namespace
} // namespace android
