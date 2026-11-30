# 媒体子系统CAMERA\_SAMPLE\_APP组件<a name="ZH-CN_TOPIC_0000001080462608"></a>

-   [简介](#section11660541593)
-   [目录](#section176641621345)
-   [使用说明](#section1648194512427)
-   [约束](#section722512541395)
-   [相关仓](#section16511040154318)

## 简介<a name="section11660541593"></a>

CAMERA\_SAMPLE\_APP 组件提供媒体能力的示例应用：既能直接烧进开发板当成品应用用，也能当作接口调用的参考代码。应用分两类。

**一、功能应用（默认编译）**

| 目录 | 应用 | 说明 |
| --- | --- | --- |
| cameraApp | 相机 | 拍照与录像 |
| gallery | 图库 | 浏览本机图片和视频 |
| launcher | 桌面 | 应用入口与桌面管理 |
| media | 媒体示例 | 用 C++ 演示相机、音频采集、音视频播放三类接口的调用 |
| recorder | 录音机 | 录音、播放与进度显示 |
| setting | 设置 | 系统设置项 |

**二、测试工程（由 feature 开关控制，默认不编）**

- `graphic`：C++ 编写的 UI 控件测试工程，逐个运行按钮、滑块、开关、滚动条的渲染与布局用例，用于验证 `ui_lite` 的图形能力。
- `talm`：JS 编写的动效与 UI 组件示例，覆盖 SVG、转场动效等场景。

两者分别由 `bundle.json` 中 `camera_sample_app_enable_graphic`、`camera_sample_app_enable_talm` 两个 feature 控制开启。只在做图形验证时打开，正常出货可以关闭，节省 ROM 空间。

本组件面向小型系统（small），已在 HiSpark AiFly 开发板上完成相机、录音机等功能的适配。

**图 1**  媒体子系统架构（蓝色虚线框是sample\_app）<a name="fig189881143114217"></a>  
![](figures/媒体子系统架构（蓝色虚线框是sample_app）.png "媒体子系统架构（蓝色虚线框是sample_app）")

## 目录<a name="section176641621345"></a>

```
applications/sample/camera
├── cameraApp   相机应用（拍照、录像）
├── gallery     图库应用
├── launcher    桌面应用
├── media       媒体接口示例（相机、音频采集、音视频播放）
├── recorder    录音应用
├── setting     设置应用
├── graphic     UI 控件测试工程（C++，验证 ui_lite 渲染与布局）
├── talm        动效与 UI 组件示例（JS，含 SVG、转场动效）
└── figures     文档图片资源
```

## 使用说明<a name="section1648194512427"></a>

单仓的编译构建，在根目录下进行单仓的构建和编译

```
# 开发板选择
hb set  
# 单仓构建和编译
hb build camera_lite
```

## 约束<a name="section722512541395"></a>

C++11版本或以上

## 相关仓<a name="section16511040154318"></a>

[媒体子系统](https://gitee.com/openharmony/docs/blob/master/zh-cn/readme/%E5%AA%92%E4%BD%93%E5%AD%90%E7%B3%BB%E7%BB%9F.md)

[camera\_lite](https://gitee.com/openharmony/multimedia_camera_lite)

[media\_utils\_lite](https://gitee.com/openharmony/multimedia_utils_lite)

[audio\_lite](https://gitee.com/openharmony/multimedia_audio_lite)

[media\_lite](https://gitee.com/openharmony/multimedia_media_lite)

[camera\_sample\_lite](https://gitee.com/openharmony/applications_sample_camera)


