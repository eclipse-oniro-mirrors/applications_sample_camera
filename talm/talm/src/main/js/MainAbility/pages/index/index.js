import router from '@system.router';
import app from '@system.app';

export default {
  data: {
  },
  onInit() {
    console.info('index onInit');
  },

  goBack() {
    app.terminate();
  },
  goXComponent() {
    router.replace({ uri: 'pages/xctest/xctest'});
  },
  goFlex() {
    router.replace({ uri: 'pages/flex/flex'});
  },
  goLightGraphics() {
    router.replace({ uri: 'pages/lightGraphics/lightGraphics'});
  },
  goPageAnimation() {
    router.replace({ uri: 'pages/page_animation/page_animation'});
  },
  goVideo() {
    router.replace({ uri: 'pages/videoPlay/videoPlay'});
  }
};
