import { basic, initTopbar } from './modules/layouts';

import {
  loadImg,
  imgPopup,
  initLocaleDatetime,
  initClipboard,
  initToc,
  loadMermaid
} from './modules/components';

initTopbar();
loadImg();
initToc();
imgPopup();
initLocaleDatetime();
initClipboard();
loadMermaid();
basic();
