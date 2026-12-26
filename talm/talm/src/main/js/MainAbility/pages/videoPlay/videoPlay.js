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

const SRC_TEST = '/userdata/video/test.mp4';
const SRC_360P = '/userdata/video/sample-5s-360p.mp4';
const SRC_720P = '/userdata/video/sample-5s-720p.mp4';
/* 源切换后的稳定窗口，随后 start()；EOS 后的播放器由 RecreatePlayer 自愈路径恢复 */
const SRC_SETTLE_MS = 300;

export default {
    data: {
        videoSrc: SRC_TEST,
        statusText: '验证中…',
        loopLabel: '开',
        mutedLabel: '关',
        loopCount: 0,
        muted: false,
        loop: true
    },
    onInit() {
        console.log('[talm:video] onInit src=' + this.videoSrc);
    },
    goBack() {
        router.replace({ uri: 'pages/index/index' });
    },
    /* ---- 播放事件 ---- */
    onPrepared(e) {
        let dur = 0;
        if (e && e.duration) {
            dur = e.duration;
        }
        if (dur <= 0) {
            try {
                const v = this.$refs.videoId;
                if (v) {
                    dur = v.getDuration();
                }
            } catch (err) {}
        }
        this.statusText = '可播放（时长 ' + this.formatTime(dur) + '）';
        console.log('[talm:video] prepared dur=' + dur);
    },
    onStart() {
        this.statusText = '播放中';
    },
    onPause() {
        this.statusText = '已暂停';
    },
    onFinish() {
        this.loopCount++;
        this.statusText = '播完一圈（共 ' + this.loopCount + ' 圈）';
    },
    onError() {
        this.statusText = '播放失败（源缺失或超出解码能力）';
        console.log('[talm:video] error');
    },
    onTimeUpdate(e) {
        /* 心跳事件：进度由自带进度条展示，这里不更新文案 */
    },
    onSeeked(e) {
        this.statusText = '定位完成（拖动/按钮触发）';
        console.log('[talm:video] seeked');
    },
    /* ---- 播放方法（$refs 桥接） ---- */
    startVideo() {
        try {
            const v = this.$refs.videoId;
            if (v) {
                v.start();
            }
        } catch (err) {}
    },
    pauseVideo() {
        try {
            const v = this.$refs.videoId;
            if (v) {
                v.pause();
            }
        } catch (err) {}
    },
    seekVideo() {
        try {
            const v = this.$refs.videoId;
            if (v) {
                v.setCurrentTime(10);
            }
        } catch (err) {}
    },
    toggleLoop() {
        this.loop = !this.loop;
        this.loopLabel = this.loop ? '开' : '关';
        try {
            const v = this.$refs.videoId;
            if (v) {
                v.setLoop(this.loop);
            }
        } catch (err) {}
        this.statusText = '循环 ' + this.loopLabel;
    },
    toggleMute() {
        this.muted = !this.muted;
        this.mutedLabel = this.muted ? '开' : '关';
        try {
            const v = this.$refs.videoId;
            if (v) {
                v.setVolume(this.muted ? 0 : 1);
            }
        } catch (err) {}
        this.statusText = '静音 ' + this.mutedLabel;
    },
    queryDuration() {
        try {
            const v = this.$refs.videoId;
            const dur = v ? v.getDuration() : 0;
            const cur = v ? v.getCurrentTime() : 0;
            this.statusText = '时长 ' + this.formatTime(dur) + ' / 当前 ' + this.formatTime(cur);
        } catch (err) {}
    },
    /* ---- 源切换（顺带验证 RecreatePlayer 自愈路径） ---- */
    switchSrc(src, name) {
        if (this.videoSrc === src) {
            return;
        }
        this.videoSrc = src;
        this.loopCount = 0;
        this.statusText = '换源 ' + name + '…';
        console.log('[talm:video] src switch to ' + src);
        const self = this;
        setTimeout(function () {
            self.startVideo();
        }, SRC_SETTLE_MS);
    },
    src360p() {
        this.switchSrc(SRC_360P, '360p');
    },
    srcTest() {
        this.switchSrc(SRC_TEST, 'test');
    },
    src720p() {
        this.switchSrc(SRC_720P, '720p');
    },
    formatTime(seconds) {
        seconds = Math.floor(seconds);
        const m = Math.floor(seconds / 60);
        const s = seconds % 60;
        return m + ':' + (s < 10 ? '0' + s : s);
    }
};
