/*
 * Copyright (c) 2026 Huawei Device Co., Ltd.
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

#include "xcomponent_demo_slice.h"
#include <cstdio>
#include "ability_loader.h"
#include "common/screen.h"
#include "graphic_utils.h"
#include "securec.h"

namespace OHOS {
REGISTER_AS(XComponentDemoSlice)

static constexpr uint8_t FONT_SIZE = 18;
static constexpr int16_t BUTTON_HEIGHT = 50;
static constexpr int16_t BUTTON_GAP = 8;
static constexpr int16_t SURFACE_ASPECT_NUM = 2;
static constexpr int16_t SURFACE_ASPECT_DEN = 3;
static constexpr int16_t VERTICAL_MARGIN = 20;
static constexpr int16_t HORIZONTAL_GAP = 20;
static constexpr int16_t COLUMN_GAP = 10;
static constexpr int16_t MIN_SURFACE_HEIGHT = 150;
static constexpr int16_t MIN_RIGHT_COL_WIDTH = 120;
static constexpr int16_t VIEW_PADDING = 10;
static constexpr int16_t LOG_LABEL_HEIGHT = 60;
static constexpr int16_t BUTTON_START_Y = 80;
static constexpr uint32_t LOG_BUF_SIZE = 64;

XComponentDemoSlice::~XComponentDemoSlice()
{
    if (cameraManager_ != nullptr) {
        cameraManager_->StopPreview();
        delete cameraManager_;
        cameraManager_ = nullptr;
    }
    if (buttonListener_ != nullptr) {
        delete buttonListener_;
        buttonListener_ = nullptr;
    }
}

void XComponentDemoSlice::GoBack()
{
    if (cameraManager_ != nullptr) {
        cameraManager_->StopPreview();
    }
    ComponentDemoSlice::GoBack();
}

void XComponentDemoSlice::SetLogText(const char *text)
{
    if (logLabel_ != nullptr) {
        logLabel_->SetText(text);
        logLabel_->Invalidate();
    }
    printf("[XComponentDemo] %s\n", text);
}

void XComponentDemoSlice::ComputeLayout()
{
    int16_t contentWidth = Screen::GetInstance().GetWidth();
    int16_t contentHeight = Screen::GetInstance().GetHeight() - headHeight;

    surfaceWidth_ = contentWidth * SURFACE_ASPECT_NUM / SURFACE_ASPECT_DEN;
    surfaceHeight_ = contentHeight - VERTICAL_MARGIN;
    if (surfaceHeight_ < MIN_SURFACE_HEIGHT) {
        surfaceHeight_ = MIN_SURFACE_HEIGHT;
    }

    rightColX_ = surfaceWidth_ + HORIZONTAL_GAP;
    rightColWidth_ = contentWidth - rightColX_ - COLUMN_GAP;
    if (rightColWidth_ < MIN_RIGHT_COL_WIDTH) {
        rightColWidth_ = MIN_RIGHT_COL_WIDTH;
    }
}

bool XComponentDemoSlice::SetupSurfaceView(UIViewGroup* content)
{
    surfaceView_ = GraphicCreateView<UIXComponentView>(content);
    if (surfaceView_ == nullptr || !surfaceView_->IsReady()) {
        printf("[XComponentDemo] UIXComponentView create failed\n");
        return false;
    }
    surfaceView_->SetPosition(VIEW_PADDING, VIEW_PADDING, surfaceWidth_, surfaceHeight_);
    surfaceId_ = surfaceView_->GetSurfaceId();
    printf("[XComponentDemo] surfaceId=%llu\n", static_cast<unsigned long long>(surfaceId_));
    return true;
}

void XComponentDemoSlice::SetupLogLabel(UIViewGroup* content)
{
    logLabel_ = GraphicCreateView<UILabel>(content);
    if (logLabel_ == nullptr) {
        return;
    }
    logLabel_->SetPosition(rightColX_, VIEW_PADDING, rightColWidth_, LOG_LABEL_HEIGHT);
    logLabel_->SetText("ready");
    logLabel_->SetFont(DEFAULT_VECTOR_FONT_FILENAME, FONT_SIZE);
    logLabel_->SetStyle(STYLE_TEXT_COLOR, Color::ColorTo32(Color::White()));
    logLabel_->SetStyle(STYLE_BACKGROUND_COLOR, Color::ColorTo32(Color::GetColorFromRGB(0x33, 0x33, 0x33)));
}

void XComponentDemoSlice::SetupButtons(UIViewGroup* content)
{
    int16_t btnY = BUTTON_START_Y;
    showBtn_ = GraphicCreateView<UILabelButton>(content);
    if (showBtn_ != nullptr) {
        showBtn_->SetPosition(rightColX_, btnY, rightColWidth_, BUTTON_HEIGHT);
        showBtn_->SetText("Show");
        showBtn_->SetFont(DEFAULT_VECTOR_FONT_FILENAME, FONT_SIZE);
        btnY += BUTTON_HEIGHT + BUTTON_GAP;
    }

    closeBtn_ = GraphicCreateView<UILabelButton>(content);
    if (closeBtn_ != nullptr) {
        closeBtn_->SetPosition(rightColX_, btnY, rightColWidth_, BUTTON_HEIGHT);
        closeBtn_->SetText("Close");
        closeBtn_->SetFont(DEFAULT_VECTOR_FONT_FILENAME, FONT_SIZE);
    }
}

void XComponentDemoSlice::OnShowClicked()
{
    if (surfaceId_ == 0) {
        SetLogText("surfaceId is 0");
        return;
    }
    Surface *surface = SurfaceUtils::GetInstance()->GetSurface(surfaceId_);
    if (surface == nullptr) {
        SetLogText("GetSurface fail");
        return;
    }
    if (cameraManager_ != nullptr && cameraManager_->StartPreview(surface)) {
        SetLogText("Show ok");
    } else {
        SetLogText("Show fail");
    }
}

void XComponentDemoSlice::OnCloseClicked()
{
    if (cameraManager_ != nullptr && cameraManager_->StopPreview()) {
        SetLogText("Close ok");
    } else {
        SetLogText("Close fail");
    }
}

void XComponentDemoSlice::BindButtonListeners()
{
    auto onClick = [this](UIView& view, const Event& event) -> bool {
        (void)event;
        if (&view == showBtn_) {
            OnShowClicked();
            return true;
        }
        if (&view == closeBtn_) {
            OnCloseClicked();
            return true;
        }
        return false;
    };
    buttonListener_ = new EventListener(onClick, nullptr);
    if (showBtn_ != nullptr) {
        showBtn_->SetOnClickListener(buttonListener_);
    }
    if (closeBtn_ != nullptr) {
        closeBtn_->SetOnClickListener(buttonListener_);
    }
}

void XComponentDemoSlice::UpdateSurfaceIdText()
{
    char logBuf[LOG_BUF_SIZE] = { 0 };
    int ret = snprintf_s(logBuf, sizeof(logBuf), sizeof(logBuf) - 1, "sid=%llu",
                         static_cast<unsigned long long>(surfaceId_));
    if (ret > 0) {
        SetLogText(logBuf);
    }
}

void XComponentDemoSlice::SetupContent(UIViewGroup* content)
{
    ComputeLayout();
    cameraManager_ = new ACELite::XComponentCameraManager();
    if (!SetupSurfaceView(content)) {
        return;
    }
    SetupLogLabel(content);
    SetupButtons(content);
    BindButtonListeners();
    UpdateSurfaceIdText();
}
} // namespace OHOS
