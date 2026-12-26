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

#ifndef GRAPHIC_XCOMPONENT_DEMO_SLICE_H
#define GRAPHIC_XCOMPONENT_DEMO_SLICE_H

#include "component_demo_slice.h"
#include "components/ui_label_button.h"
#include "components/ui_xcomponent_view.h"
#include "ibuffer_consumer_listener.h"
#include "surface.h"
#include "surface_utils.h"
#include "xcomponent_camera_manager.h"

namespace OHOS {

class XComponentDemoSlice : public ComponentDemoSlice {
public:
    XComponentDemoSlice() : ComponentDemoSlice("XComponent 验证") {}
    ~XComponentDemoSlice() override;

protected:
    void SetupContent(UIViewGroup* content) override;
    void GoBack() override;

private:
    void SetLogText(const char *text);
    void ComputeLayout();
    bool SetupSurfaceView(UIViewGroup *content);
    void SetupLogLabel(UIViewGroup *content);
    void SetupButtons(UIViewGroup *content);
    void BindButtonListeners();
    void UpdateSurfaceIdText();
    void OnShowClicked();
    void OnCloseClicked();

    UIXComponentView *surfaceView_ { nullptr };
    uint64_t surfaceId_ { 0 };
    UILabelButton *showBtn_ { nullptr };
    UILabelButton *closeBtn_ { nullptr };
    UILabel *logLabel_ { nullptr };
    ACELite::XComponentCameraManager *cameraManager_ { nullptr };
    EventListener *buttonListener_ { nullptr };
    int16_t surfaceWidth_ { 0 };
    int16_t surfaceHeight_ { 0 };
    int16_t rightColX_ { 0 };
    int16_t rightColWidth_ { 0 };
};
} // namespace OHOS
#endif // GRAPHIC_XCOMPONENT_DEMO_SLICE_H
