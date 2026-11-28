/*
 * Copyright (C) 2024 The Android Open Source Project
 *
 * Licensed under the Apache License, Version 2.0 (the "License");
 * you may not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 *
 *      http://www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 */

#pragma once

#include "media/AudioContainers.h"
#include <cutils/properties.h>
#include <system/audio_effects/effect_spatializer.h>

namespace android {

class SpatializerHelper {

private:

    static const std::map<audio_devices_t, spatialization_mode_t> sDeviceModeMap;

    static bool isModeCompatibleWithDevices(spatialization_mode_t mode,
              DeviceTypeSet devices);
public:
    static bool isBluetoothHeadphoneRoute(const DeviceTypeSet& devices);

    /**
     * Whether stereo tracks can be spatialized for the given output device types.
     * The feature flag is required. Bluetooth headphone routes are eligible;
     * other routes and queries without device types follow the product properties.
     */
    static bool isStereoSpatializationFeatureEnabled(DeviceTypeSet devices);
};

} // namespace android
