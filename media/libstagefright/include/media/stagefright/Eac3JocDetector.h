// SPDX-License-Identifier: Apache-2.0
#ifndef ANDROID_MEDIA_EAC3JOCDETECTOR_H
#define ANDROID_MEDIA_EAC3JOCDETECTOR_H

#include <cstddef>
#include <cstdint>

namespace android {

enum class Eac3JocResult {
    kUnknown,
    kJoc,
    kNotJoc,
};

// A complete AC-3 core can precede a dependent E-AC-3 frame in the next
// input buffer. Clear pendingCore when starting a new detection pass.
Eac3JocResult detectEac3Joc(const uint8_t* data, size_t size, bool* pendingCore = nullptr);

} // namespace android

#endif // ANDROID_MEDIA_EAC3JOCDETECTOR_H
