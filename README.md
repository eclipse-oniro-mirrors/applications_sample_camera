# CAMERA\_SAMPLE\_APP<a name="EN-US_TOPIC_0000001080462608"></a>

-   [Introduction](#section11660541593)
-   [Directory Structure](#section176641621345)
-   [Usage](#section1648194512427)
-   [Constraints](#section722512541395)
-   [Repositories Involved](#section16511040154318)

## Introduction<a name="section11660541593"></a>

CAMERA\_SAMPLE\_APP provides sample applications for media capabilities. They can be flashed to a development board and used as ready-made apps, or read as reference code for API usage. The applications fall into two groups.

**1. Functional apps (built by default)**

| Directory | App | Description |
| --- | --- | --- |
| cameraApp | Camera | Photo capture and video recording |
| gallery | Gallery | Browse images and videos on the device |
| launcher | Home screen | App entry and desktop |
| media | Media samples | C++ samples showing how to call the camera, audio capture, and audio/video playback APIs |
| recorder | Sound recorder | Record, play back, and show progress |
| setting | Settings | System settings |

**2. Test projects (controlled by features, not built by default)**

- `graphic`: a C++ UI widget test project. It runs render and layout cases for buttons, sliders, switches, and scroll bars to verify the graphics capability of `ui_lite`.
- `talm`: a JS sample of animations and UI components, covering SVG and transition effects.

They are enabled by the `camera_sample_app_enable_graphic` and `camera_sample_app_enable_talm` features in `bundle.json`. Turn them on only when verifying graphics; leave them off in production images to save ROM.

This component targets small systems and has been adapted for the HiSpark AiFly development board (camera, sound recorder, and more).

**Figure  1**  Position of this repository \(in the dotted blue box\) in the multimedia subsystem<a name="fig189881143114217"></a>  
![](figures/position-of-this-repository-(in-the-dotted-blue-box)-in-the-multimedia-subsystem.png "position-of-this-repository-(in-the-dotted-blue-box)-in-the-multimedia-subsystem")

## Directory Structure<a name="section176641621345"></a>

```
applications/sample/camera
├── cameraApp   # Camera app (photo capture and video recording)
├── gallery     # Photo gallery
├── launcher    # Home screen
├── media       # Media API samples (camera, audio capture, audio/video playback)
├── recorder    # Sound recorder app
├── setting     # Settings
├── graphic     # UI widget test project (C++, verifies ui_lite rendering and layout)
├── talm        # Animation and UI component samples (JS, SVG and transitions)
└── figures     # Images used by the documents
```

## Usage<a name="section1648194512427"></a>

Build a single repository in the root directory.

```
# Select the development board.
hb set  
# Build this repository.
hb build camera_lite
```

## Constraints<a name="section722512541395"></a>

C++ 11 or later

## Repositories Involved<a name="section16511040154318"></a>

[Multimedia subsystem](https://gitee.com/openharmony/docs/blob/master/en/readme/multimedia.md)

[camera\_lite](https://gitee.com/openharmony/multimedia_camera_lite)

[media\_utils\_lite](https://gitee.com/openharmony/multimedia_utils_lite)

[audio\_lite](https://gitee.com/openharmony/multimedia_audio_lite)

[media\_lite](https://gitee.com/openharmony/multimedia_media_lite)

[camera\_sample\_lite](https://gitee.com/openharmony/applications_sample_camera)
**camera\_sample\_lite**
