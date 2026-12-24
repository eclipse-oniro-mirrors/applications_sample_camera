/*
 * Copyright (c) 2020 Huawei Device Co., Ltd.
 * Licensed under the Apache License, Version 2.0 (the "License");
 * you may not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 *
 *     http://www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 */

#ifndef OHOS_XCOMPONENT_CAMERA_MANAGER_H
#define OHOS_XCOMPONENT_CAMERA_MANAGER_H

#include <memory>
#include <string>
#include "camera_kit.h"
#include "camera_state_callback.h"
#include "event_handler.h"
#include "surface.h"

namespace OHOS {
namespace ACELite {
class XComponentCameraManager final {
public:
    XComponentCameraManager();
    ~XComponentCameraManager();

    bool StartPreview(Surface *surface);
    bool StopPreview();
    bool IsStarted() const { return started_; }

private:
    static constexpr uint32_t previewWidth = 1920;
    static constexpr uint32_t previewHeight = 1080;

    Media::CameraKit *cameraKit_ { nullptr };
    std::unique_ptr<Media::CameraStateCallback> callback_ { nullptr };
    std::unique_ptr<Media::EventHandler> eventHandler_ { nullptr };
    bool started_ { false };
};
}
}

#endif // OHOS_XCOMPONENT_CAMERA_MANAGER_H
