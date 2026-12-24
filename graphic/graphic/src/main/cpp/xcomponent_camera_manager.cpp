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

#include "xcomponent_camera_manager.h"
#include <cstdio>
#include <unistd.h>

namespace OHOS {
namespace ACELite {

namespace {
constexpr uint32_t STOP_PREVIEW_DELAY_US = 500000; // 500ms, wait for capture loop to stop
}

class XComponentCameraStateCallback : public Media::CameraStateCallback {
public:
    XComponentCameraStateCallback() = default;
    ~XComponentCameraStateCallback() override
    {
        camera_ = nullptr;
        previewSurface_ = nullptr;
        eventHandler_ = nullptr;
        if (frameConfig_ != nullptr) {
            delete frameConfig_;
            frameConfig_ = nullptr;
        }
    }

    void SetPreviewSurface(Surface *surface)
    {
        previewSurface_ = surface;
    }

    void SetEventHandler(Media::EventHandler *handler)
    {
        eventHandler_ = handler;
    }

    Media::Camera *GetCamera() const
    {
        return camera_;
    }

protected:
    void OnCreated(Media::Camera &camera) override
    {
        printf("[XComponentCppDemo] OnCreated\n");
        camera_ = &camera;
        Media::CameraConfig *config = Media::CameraConfig::CreateCameraConfig();
        if (config == nullptr) {
            printf("[XComponentCppDemo] OnCreated: CreateCameraConfig failed\n");
            return;
        }
        config->SetFrameStateCallback(&frameCb_, eventHandler_);
        camera.Configure(*config);
        printf("[XComponentCppDemo] OnCreated: Configure done (config owned by CameraImpl)\n");
    }

    void OnCreateFailed(const std::string cameraId, int32_t errorCode) override
    {
        printf("[XComponentCppDemo] OnCreateFailed: %s, code=%d\n", cameraId.c_str(), errorCode);
    }

    void OnConfigured(Media::Camera &camera) override
    {
        printf("[XComponentCppDemo] OnConfigured\n");
        if (previewSurface_ == nullptr) {
            printf("[XComponentCppDemo] OnConfigured: previewSurface is null\n");
            return;
        }
        if (frameConfig_ != nullptr) {
            printf("[XComponentCppDemo] OnConfigured: already has frameConfig\n");
            return;
        }
        Media::FrameConfig *fc = new Media::FrameConfig(Media::FRAME_CONFIG_PREVIEW);
        fc->AddSurface(*previewSurface_);
        camera.TriggerLoopingCapture(*fc);
        frameConfig_ = fc;
        printf("[XComponentCppDemo] TriggerLoopingCapture done\n");
    }

    void OnReleased(Media::Camera &camera) override
    {
        printf("[XComponentCppDemo] OnReleased\n");
        camera_ = nullptr;
    }

private:
    Media::Camera *camera_ { nullptr };
    Surface *previewSurface_ { nullptr };
    Media::EventHandler *eventHandler_ { nullptr };
    Media::FrameStateCallback frameCb_;
    Media::FrameConfig *frameConfig_ { nullptr };
};

XComponentCameraManager::XComponentCameraManager()
{
    printf("[XComponentCppDemo] XComponentCameraManager constructor\n");
}

XComponentCameraManager::~XComponentCameraManager()
{
    printf("[XComponentCppDemo] XComponentCameraManager destructor\n");
    StopPreview();
}

bool XComponentCameraManager::StartPreview(Surface *surface)
{
    if (started_) {
        printf("[XComponentCppDemo] StartPreview: already started\n");
        return true;
    }
    if (surface == nullptr) {
        printf("[XComponentCppDemo] StartPreview: surface is null\n");
        return false;
    }

    surface->SetWidthAndHeight(previewWidth, previewHeight);
    surface->SetUsage(BUFFER_CONSUMER_USAGE_HARDWARE);
    surface->SetFormat(IMAGE_PIXEL_FORMAT_ARGB8888);
    surface->SetUserData("region_position_x", "0");
    surface->SetUserData("region_position_y", "0");
    surface->SetUserData("region_width", "1920");
    surface->SetUserData("region_height", "1080");

    cameraKit_ = Media::CameraKit::GetInstance();
    if (cameraKit_ == nullptr) {
        printf("[XComponentCppDemo] StartPreview: CameraKit is null\n");
        return false;
    }

    std::list<std::string> camList = cameraKit_->GetCameraIds();
    if (camList.empty()) {
        printf("[XComponentCppDemo] StartPreview: no camera\n");
        return false;
    }
    std::string cameraId = camList.front();
    printf("[XComponentCppDemo] StartPreview: cameraId=%s\n", cameraId.c_str());

    auto ability = cameraKit_->GetCameraAbility(cameraId);
    if (ability == nullptr) {
        printf("[XComponentCppDemo] StartPreview: GetCameraAbility failed\n");
        return false;
    }

    auto *cb = new XComponentCameraStateCallback();
    cb->SetPreviewSurface(surface);
    eventHandler_.reset(new Media::EventHandler());
    cb->SetEventHandler(eventHandler_.get());
    callback_.reset(cb);
    cameraKit_->CreateCamera(cameraId, *callback_, *eventHandler_);
    started_ = true;
    printf("[XComponentCppDemo] StartPreview: CreateCamera called\n");
    return true;
}

bool XComponentCameraManager::StopPreview()
{
    if (!started_) {
        printf("[XComponentCppDemo] StopPreview: not started\n");
        return true;
    }

    auto *cb = static_cast<XComponentCameraStateCallback *>(callback_.get());
    if (cb != nullptr && cb->GetCamera() != nullptr) {
        printf("[XComponentCppDemo] StopPreview: StopLoopingCapture\n");
        cb->GetCamera()->StopLoopingCapture(-1);
        printf("[XComponentCppDemo] StopPreview: StopLoopingCapture done\n");
    }
    printf("[XComponentCppDemo] StopPreview: usleep 500ms\n");
    usleep(STOP_PREVIEW_DELAY_US);
    printf("[XComponentCppDemo] StopPreview: callback_.reset\n");
    callback_.reset();
    printf("[XComponentCppDemo] StopPreview: eventHandler_.reset\n");
    eventHandler_.reset();
    cameraKit_ = nullptr;
    started_ = false;
    printf("[XComponentCppDemo] StopPreview done\n");
    return true;
}

}
}
