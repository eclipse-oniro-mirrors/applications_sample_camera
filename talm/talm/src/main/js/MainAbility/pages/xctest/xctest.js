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
import router from '@system.router';

let surface = null;
let rawSid = null; // keep raw surfaceId to avoid using String.prototype.replace

export default {
    data: {
        surfaceId: '',
        logText: 'waiting...'
    },

    onXComponentLoad() {
        console.info('[XComponentDemo] onload start');
        surface = requireNative('system.surface');
        const xc = (this.$refs && this.$refs.xc) || null;
        console.info('[XComponentDemo] onload: xc=' + (xc ? 'ok' : 'null'));
        if (!xc) {
            this.logText = 'xc is null';
            return;
        }
        const sid = xc.getXComponentSurfaceId();
        console.info('[XComponentDemo] onload: sid=' + sid);
        rawSid = sid;
        this.surfaceId = 'sid: ' + sid;
        this.logText = 'loaded';
    },

    onXComponentDestroy() {
        if (surface && surface.stopPreview) {
            surface.stopPreview();
        }
        this.surfaceId = '';
        this.logText = 'destroyed';
        rawSid = null;
    },

    show() {
        console.info('[XComponentDemo] Show clicked, surfaceId=' + this.surfaceId);
        if (!surface || !rawSid) {
            this.logText = 'no surfaceId';
            return;
        }
        if (!surface.startPreview) {
            this.logText = 'no startPreview api';
            return;
        }
        const ok = surface.startPreview(rawSid);
        console.info('[XComponentDemo] Show: startPreview result=' + ok);
        this.logText = 'show: ' + ok;
    },

    close() {
        console.info('[XComponentDemo] Close clicked');
        if (!surface) {
            this.logText = 'no surface';
            return;
        }
        if (!surface.stopPreview) {
            this.logText = 'no stopPreview api';
            return;
        }
        const ok = surface.stopPreview();
        console.info('[XComponentDemo] Close: stopPreview result=' + ok);
        this.logText = 'close: ' + ok;
    },

    goBack() {
        router.replace({ uri: 'pages/index/index' });
    }
};
