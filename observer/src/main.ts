import './style.css';
import { createCanvas, refreshCanvasTheme } from './canvas';
import { Turn, loadGame } from './observer';
import Playback from './playback';
import { ThemeId, initTheme, onThemeApplied, onThemeChange, resolveInitialTheme, toggleTheme } from './theme';
import 'material-icons/iconfont/material-icons.css';

document.querySelector<HTMLDivElement>('#app')!.innerHTML = `
  <div>
    <div id="stats"></div>
    <div id="leaderboard"></div>
    <div id="mapCanvas" style="display:none;"></div>
    <div id="canvas"></div>
    <div id="debugPanel" style="display:none;"></div>
    <div class="file">
      <label for="fileInput">Nahraj Observer Log</label>
      <input type="file" id="fileInput" size="60" />
    </div>
    <div class="bottomPanel">
      <div class="controls">
        <button id="reverse" title="Previous turn (Left Arrow)"><span class="material-icons-round">fast_rewind</span></button>
        <button id="play" title="Play / Pause (Space)"><span class="material-icons-round">play_arrow</span></button>
        <button id="forward" title="Next turn (Right Arrow)"><span class="material-icons-round">fast_forward</span></button>
        <div class="speed-controls">
          <button id="speedDown" title="Slow down (- or [)"><span class="material-icons-round">remove</span></button>
          <button id="speedLabel" title="Playback speed (click to reset to 1x)">1x</button>
          <button id="speedUp" title="Speed up (+ or ])"><span class="material-icons-round">add</span></button>
        </div>
        <button id="debugMenuBtn" class="debug-menu-btn" title="Debug draw filters (press D to toggle on/off)">
          <span class="material-icons-round">layers</span>
          <span class="btn-label">Debug</span>
        </button>
        <button id="themeToggleBtn" class="theme-toggle-btn" title="Toggle Christmas theme (press C)" aria-pressed="false">
          <span class="material-icons-round">ac_unit</span>
          <span class="btn-label">Christmas</span>
        </button>
      </div>
      <div class="slider" id="turnSlider">
        <input type="range" min="1" value="1" />
        <p>1 / 1</p>
      </div>
    </div>
  </div>
`;

const fileInput = document.querySelector<HTMLInputElement>('#fileInput')!;
const turnSlider = document.querySelector<HTMLDivElement>('#turnSlider')!;
const slider = turnSlider.querySelector<HTMLInputElement>('input')!;
const sliderText = turnSlider.querySelector<HTMLParagraphElement>('p')!;
const controls = document.querySelector<HTMLDivElement>('.controls')!;
const themeToggleBtn = document.querySelector<HTMLButtonElement>('#themeToggleBtn')!;
controls.style.display = 'none';

function syncThemeButton(theme: ThemeId) {
  const isChristmas = theme === 'christmas';
  themeToggleBtn.classList.toggle('active', isChristmas);
  themeToggleBtn.setAttribute('aria-pressed', String(isChristmas));
}

onThemeChange(syncThemeButton);
onThemeApplied((images) => {
  refreshCanvasTheme(images);
  Playback.inst?.refreshTheme();
});

themeToggleBtn.addEventListener('click', () => {
  void toggleTheme();
});

const urlParams = new URLSearchParams(window.location.search);
initTheme(resolveInitialTheme(urlParams));

fileInput.addEventListener('change', async () => {
  const file = fileInput.files?.[0];
  if (!file) return;
  const game = await loadGame(file);
  await init(game);
});

let lastSliderMax = 1;

function setSlider(value: number) {
  const displayTurn = value + 1;
  slider.value = displayTurn.toString();
  sliderText.textContent = `${displayTurn} / ${lastSliderMax}`;
  const pct = lastSliderMax > 1 ? ((displayTurn - 1) / (lastSliderMax - 1)) * 100 : 100;
  slider.style.background = `linear-gradient(to right, var(--controls-color) 0%, var(--controls-color) ${pct}%, #616161 ${pct}%, #616161 100%)`;
}

if (urlParams.get('file')) {
  fetch(urlParams.get('file')!).then(async (response) => {
    const game = await loadGame(await response.blob());
    const playback = await init(game);
    if (urlParams.get('autoplay')) {
      playback.togglePlay();
    }
  });
}

async function init(game: Turn[]): Promise<Playback> {
  turnSlider.style.display = 'flex';
  await createCanvas('canvas', game);
  lastSliderMax = game.length;
  slider.min = '1';
  slider.max = game.length.toString();
  setSlider(0);
  const playback = new Playback(game, setSlider, slider, urlParams.get('back'));
  controls.style.display = 'flex';
  fileInput.parentElement?.remove();
  return playback;
}
