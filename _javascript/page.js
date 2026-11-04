import { basic, initTopbar } from './modules/layouts';
import {
  loadImg,
  imgPopup,
  initClipboard,
  initToc,
  loadMermaid
} from './modules/components';

initTopbar();
loadImg();
initToc();
imgPopup();
initClipboard();
loadMermaid();
basic();
