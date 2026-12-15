import Konva from "konva";
import { BotClass, BotData, getTeamName, stringToColour } from "./observer";
import { MAP_CELLSIZE } from "./map";
import Playback from "./playback";
import { getActiveThemeImages } from "./theme";
import './stats.css';

export { stringToColour };

const MAX_HEALTH_BY_CLASS: Record<BotClass, number> = {
    ShooterBot: 15,
    HealerBot: 20,
    BomberBot: 12,
    MinerBot: 26,
};

const HEALTH_BAR_HEIGHT = 5;
const HEALTH_BAR_GAP = 3;
const HEALTH_BAR_BORDER = 1;

function getBotImage(cls: BotClass): HTMLImageElement | undefined {
    const images = getActiveThemeImages();
    return images?.bots[cls] ?? images?.bots.ShooterBot;
}

const MAX_INTERP_DISTANCE_SQ = 16; // > 4 tiles implies respawn/teleport, snap instead

function shortestAngleDelta(fromDeg: number, toDeg: number): number {
    return (((toDeg - fromDeg + 180) % 360) + 360) % 360 - 180;
}

export class Bot {
    shape: Konva.Group;
    private spriteGroup: Konva.Group;
    private body: Konva.Image;
    private healthOutline: Konva.Rect;
    private healthBg: Konva.Rect;
    private healthFill: Konva.Rect;
    private maxHealth: number;
    private barWidth: number;
    private fromX: number;
    private fromY: number;
    private toX: number;
    private toY: number;
    private fromRot = 0;
    private rotDelta = 0;
    private currentRot = 0;

    get class(): BotClass {
        return this.data.class;
    }

    get id(): number {
        return this.data.bot_id;
    }

    get currentData(): BotData {
        return this.data;
    }

    constructor(private data: BotData) {
        const x = data.position[0] * MAP_CELLSIZE;
        const y = data.position[1] * MAP_CELLSIZE;
        this.fromX = x;
        this.fromY = y;
        this.toX = x;
        this.toY = y;

        this.maxHealth = Math.max(MAX_HEALTH_BY_CLASS[data.class] ?? data.health, data.health, 1);
        this.barWidth = Math.max(MAP_CELLSIZE, data.width * MAP_CELLSIZE - 6);

        this.shape = new Konva.Group({ x, y });
        this.spriteGroup = new Konva.Group();

        this.body = new Konva.Image({
            x: (-data.width / 2) * MAP_CELLSIZE,
            y: (-data.length / 2) * MAP_CELLSIZE,
            width: data.width * MAP_CELLSIZE,
            height: data.length * MAP_CELLSIZE,
            image: getBotImage(data.class),
            perfectDrawEnabled: false,
            shadowForStrokeEnabled: false,
        });

        const head = new Konva.Circle({
            fill: stringToColour(getTeamName(data.name)),
            x: 0,
            y: 0,
            radius: MAP_CELLSIZE / 2,
            listening: false,
            perfectDrawEnabled: false,
            shadowForStrokeEnabled: false,
        });

        this.spriteGroup.add(this.body, head);

        const barX = -this.barWidth / 2;
        const barY = (data.length / 2) * MAP_CELLSIZE + HEALTH_BAR_GAP;

        this.healthOutline = new Konva.Rect({
            x: barX - HEALTH_BAR_BORDER,
            y: barY - HEALTH_BAR_BORDER,
            width: this.barWidth + HEALTH_BAR_BORDER * 2,
            height: HEALTH_BAR_HEIGHT + HEALTH_BAR_BORDER * 2,
            fill: 'rgba(0, 0, 0, 0.75)',
            cornerRadius: 1.5,
            listening: false,
            perfectDrawEnabled: false,
            shadowForStrokeEnabled: false,
        });

        this.healthBg = new Konva.Rect({
            x: barX,
            y: barY,
            width: this.barWidth,
            height: HEALTH_BAR_HEIGHT,
            fill: '#dc2626',
            cornerRadius: 1,
            listening: false,
            perfectDrawEnabled: false,
            shadowForStrokeEnabled: false,
        });

        this.healthFill = new Konva.Rect({
            x: barX,
            y: barY,
            width: this.barWidth,
            height: HEALTH_BAR_HEIGHT,
            fill: '#22c55e',
            cornerRadius: 1,
            listening: false,
            perfectDrawEnabled: false,
            shadowForStrokeEnabled: false,
        });

        this.updateHealthBar(data);

        this.shape.on('click tap', () => {
            botStats.show(this.data);
        });

        this.shape.add(this.spriteGroup, this.healthOutline, this.healthBg, this.healthFill);
    }

    private updateHealthBar(data: BotData): void {
        if (data.health > this.maxHealth) {
            this.maxHealth = data.health;
        }
        const ratio = Math.max(0, Math.min(1, data.health / this.maxHealth));
        this.healthFill.width(this.barWidth * ratio);
    }

    public refreshImage(): void {
        const img = getBotImage(this.data.class);
        if (img) {
            this.body.image(img);
        }
    }

    public setTarget(curData: BotData, nextData?: BotData, prevData?: BotData, snap = false): void {
        if (curData.class !== this.data.class) {
            const img = getBotImage(curData.class);
            if (img) {
                this.body.image(img);
            }
            this.maxHealth = Math.max(MAX_HEALTH_BY_CLASS[curData.class] ?? curData.health, curData.health, 1);
        }
        this.data = curData;
        this.updateHealthBar(curData);

        const cx = curData.position[0] * MAP_CELLSIZE;
        const cy = curData.position[1] * MAP_CELLSIZE;
        this.fromX = cx;
        this.fromY = cy;

        if (snap && prevData) {
            const pdx = curData.position[0] - prevData.position[0];
            const pdy = curData.position[1] - prevData.position[1];
            const pDistSq = pdx * pdx + pdy * pdy;
            if (pDistSq > 0 && pDistSq <= MAX_INTERP_DISTANCE_SQ) {
                this.currentRot = (Math.atan2(pdy, pdx) * 180) / Math.PI + 90;
                this.spriteGroup.rotation(this.currentRot);
            }
        }

        if (nextData) {
            const dxTiles = nextData.position[0] - curData.position[0];
            const dyTiles = nextData.position[1] - curData.position[1];
            const distSq = dxTiles * dxTiles + dyTiles * dyTiles;

            if (distSq > 0 && distSq <= MAX_INTERP_DISTANCE_SQ) {
                this.toX = nextData.position[0] * MAP_CELLSIZE;
                this.toY = nextData.position[1] * MAP_CELLSIZE;
                const targetRot = (Math.atan2(dyTiles, dxTiles) * 180) / Math.PI + 90;
                if (snap && !prevData) {
                    this.currentRot = targetRot;
                    this.spriteGroup.rotation(this.currentRot);
                }
                this.fromRot = this.currentRot;
                this.rotDelta = shortestAngleDelta(this.fromRot, targetRot);
                return;
            }
        }

        this.toX = cx;
        this.toY = cy;
        this.fromRot = this.currentRot;
        this.rotDelta = 0;
    }

    public applyInterpolation(alpha: number): void {
        this.shape.x(this.fromX + (this.toX - this.fromX) * alpha);
        this.shape.y(this.fromY + (this.toY - this.fromY) * alpha);
        if (this.rotDelta !== 0) {
            // Reach target facing smoothly in the first 40% of the step so turns feel snappy
            const rotAlpha = alpha < 0.4 ? alpha / 0.4 : 1;
            this.currentRot = this.fromRot + this.rotDelta * rotAlpha;
            this.spriteGroup.rotation(this.currentRot);
        }
    }

    public destroy(): void {
        this.shape.destroy();
    }
}

class BotStats {
    selectedBot: BotData | undefined;
    private parent: HTMLElement | null = null;
    private mountedBotId: number | null = null;

    private titleTextEl: Text | null = null;
    private pillEl: HTMLDivElement | null = null;
    private coordsEl: HTMLParagraphElement | null = null;
    private healthEl: HTMLParagraphElement | null = null;
    private cooldownEl: HTMLParagraphElement | null = null;
    private visionEl: HTMLParagraphElement | null = null;
    private debugToggleBtn: HTMLButtonElement | null = null;

    private getParent(): HTMLElement | null {
        if (!this.parent) {
            this.parent = document.getElementById('stats');
        }
        return this.parent;
    }

    show(data: BotData): void {
        const changedSelection = this.selectedBot?.bot_id !== data.bot_id;
        this.selectedBot = data;

        const parent = this.getParent();
        if (!parent) return;

        if (this.mountedBotId !== data.bot_id || !parent.firstElementChild) {
            this.mountCard(parent, data);
        }

        this.updateCardValues(data);

        if (changedSelection && Playback.inst && Playback.turn) {
            Playback.inst.renderPings(Playback.turn);
        }
    }

    updateIfSelected(data: BotData): void {
        if (this.selectedBot?.bot_id === data.bot_id) {
            this.selectedBot = data;
            this.updateCardValues(data);
        }
    }

    syncDebugState(): void {
        if (!this.selectedBot || !this.debugToggleBtn || !Playback.inst?.debugDraw) return;
        const visible = Playback.inst.debugDraw.isBotVisible(this.selectedBot.bot_id);
        this.debugToggleBtn.textContent = visible ? 'Debug: ON' : 'Debug: OFF';
        this.debugToggleBtn.classList.toggle('is-on', visible);
    }

    private mountCard(parent: HTMLElement, data: BotData): void {
        this.mountedBotId = data.bot_id;
        parent.innerHTML = '';

        const card = document.createElement('div');
        card.className = 'stats';

        const closeBtn = document.createElement('button');
        closeBtn.className = 'close';
        closeBtn.type = 'button';
        closeBtn.innerHTML = `<span class="material-icons-round">close</span>`;
        closeBtn.addEventListener('click', () => this.clear());

        const heading = document.createElement('h3');
        const pill = document.createElement('div');
        pill.className = 'player-pill';
        const titleText = document.createTextNode('');
        heading.append(pill, titleText);

        const coords = document.createElement('p');
        coords.className = 'coords';
        const health = document.createElement('p');
        const cooldown = document.createElement('p');
        const vision = document.createElement('p');

        const debugRow = document.createElement('div');
        debugRow.className = 'stats-debug-actions';

        const debugToggleBtn = document.createElement('button');
        debugToggleBtn.type = 'button';
        debugToggleBtn.className = 'stats-debug-btn';
        debugToggleBtn.addEventListener('click', () => {
            if (this.selectedBot && Playback.inst?.debugDraw) {
                Playback.inst.debugDraw.toggleBot(this.selectedBot.bot_id);
            }
        });

        const debugSoloBtn = document.createElement('button');
        debugSoloBtn.type = 'button';
        debugSoloBtn.className = 'stats-debug-btn';
        debugSoloBtn.textContent = 'Solo Debug';
        debugSoloBtn.title = 'Show debug draws only for this bot';
        debugSoloBtn.addEventListener('click', () => {
            if (this.selectedBot && Playback.inst?.debugDraw) {
                Playback.inst.debugDraw.soloBot(this.selectedBot.bot_id);
            }
        });

        debugRow.append(debugToggleBtn, debugSoloBtn);
        card.append(closeBtn, heading, coords, health, cooldown, vision, debugRow);
        parent.append(card);

        this.pillEl = pill;
        this.titleTextEl = titleText;
        this.coordsEl = coords;
        this.healthEl = health;
        this.cooldownEl = cooldown;
        this.visionEl = vision;
        this.debugToggleBtn = debugToggleBtn;
    }

    private updateCardValues(data: BotData): void {
        if (this.pillEl) {
            this.pillEl.style.backgroundColor = stringToColour(getTeamName(data.name));
        }
        if (this.titleTextEl) {
            this.titleTextEl.textContent = `${data.name} (${data.class})`;
        }
        if (this.coordsEl) {
            this.coordsEl.textContent = `X: ${data.position[0]} Y: ${data.position[1]}`;
        }
        if (this.healthEl) {
            this.healthEl.textContent = `Health: ${data.health}`;
        }
        if (this.cooldownEl) {
            this.cooldownEl.textContent = `CoolDown: ${data.shoot_cooldown}`;
        }
        if (this.visionEl) {
            this.visionEl.textContent = `Vision: ${data.vision_range}`;
        }
        this.syncDebugState();
    }

    clear(): void {
        const parent = this.getParent();
        if (parent) parent.innerHTML = '';
        this.selectedBot = undefined;
        this.mountedBotId = null;
        this.pillEl = null;
        this.titleTextEl = null;
        this.coordsEl = null;
        this.healthEl = null;
        this.cooldownEl = null;
        this.visionEl = null;
        this.debugToggleBtn = null;
        if (Playback.inst && Playback.turn) {
            Playback.inst.renderPings(Playback.turn);
        }
    }
}

export const botStats = new BotStats();
