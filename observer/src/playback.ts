import { Bot, botStats } from "./bot";
import { Bullet } from "./bullet";
import { debugLayer, explosionLayer, playerLayer } from "./canvas";
import { DebugDrawController } from "./debugDraw";
import { ActiveExplosion, BombExplosionEvent, ExplosionController } from "./explosion";
import { leaderboard, resetLeaderboard } from "./leaderboard";
import { updatePings } from "./map";
import { BotClass, BotData, BulletData, GameMap, Turn } from "./observer";
import { toggleTheme } from "./theme";

function roundHalfAwayFromZero(v: number): number {
    return v < 0 ? -Math.round(-v) : Math.round(v);
}

const SPEED_PRESETS = [0.25, 0.5, 1, 2, 4, 8, 16] as const;
const DEFAULT_SPEED_INDEX = 2; // 1x

export default class Playback {
    static readonly baseTurnTime = 0.2;
    static turnTime = Playback.baseTurnTime;
    static turn: Turn;
    static map: GameMap;
    static inst: Playback;

    currentTurn = 0;
    playing = false;
    speedIndex = DEFAULT_SPEED_INDEX;

    bots: Record<string, Bot> = {};
    botsById = new Map<number, Bot>();
    bullets: Record<number, Bullet> = {};
    debugDraw: DebugDrawController;
    explosions: ExplosionController;

    private bulletClassById = new Map<number, BotClass>();
    private bombExplosionsByTurn = new Map<number, BombExplosionEvent[]>();
    private detonatedBombIdsByTurn = new Map<number, Set<number>>();

    private rafId: number | null = null;
    private lastFrameTime = 0;
    private turnProgress = 0;

    private playButton: HTMLButtonElement;
    private speedDownBtn: HTMLButtonElement;
    private speedUpBtn: HTMLButtonElement;
    private speedLabelBtn: HTMLButtonElement;

    get speed(): number {
        return SPEED_PRESETS[this.speedIndex];
    }

    constructor(
        private data: Turn[],
        private setSlider: (value: number) => void,
        slider: HTMLInputElement,
        private backUrl: string | null,
    ) {
        Playback.inst = this;
        Playback.map = data[0].map!;

        resetLeaderboard();
        botStats.clear();

        this.playButton = document.getElementById('play') as HTMLButtonElement;
        this.speedDownBtn = document.getElementById('speedDown') as HTMLButtonElement;
        this.speedUpBtn = document.getElementById('speedUp') as HTMLButtonElement;
        this.speedLabelBtn = document.getElementById('speedLabel') as HTMLButtonElement;

        const debugPanel = document.getElementById('debugPanel')!;
        const debugMenuBtn = document.getElementById('debugMenuBtn') as HTMLButtonElement;
        this.debugDraw = new DebugDrawController(data, debugLayer, debugPanel, debugMenuBtn);
        this.debugDraw.onChange(() => {
            botStats.syncDebugState();
        });

        this.explosions = new ExplosionController(explosionLayer);
        this.indexBulletsAndExplosions(data);

        document.getElementById('forward')!.addEventListener('click', () => {
            this.next();
        });
        document.getElementById('reverse')!.addEventListener('click', () => {
            this.previous();
        });
        this.playButton.addEventListener('click', () => {
            this.togglePlay();
        });
        this.speedDownBtn.addEventListener('click', () => {
            this.speedDown();
        });
        this.speedUpBtn.addEventListener('click', () => {
            this.speedUp();
        });
        this.speedLabelBtn.addEventListener('click', () => {
            this.resetSpeed();
        });

        window.addEventListener('keydown', (e) => {
            if (e.ctrlKey || e.metaKey || e.altKey) return;

            if (e.key === ' ') {
                if (e.target instanceof HTMLInputElement && e.target.type === 'checkbox') {
                    return;
                }
                e.preventDefault();
                if (document.activeElement instanceof HTMLButtonElement) {
                    document.activeElement.blur();
                }
                this.togglePlay();
            } else if (e.key === 'ArrowRight') {
                e.preventDefault();
                this.next();
            } else if (e.key === 'ArrowLeft') {
                e.preventDefault();
                this.previous();
            } else if (e.key === 'Home') {
                e.preventDefault();
                this.seek(0);
            } else if (e.key === 'End') {
                e.preventDefault();
                this.seek(this.data.length - 1);
            } else if (e.key === '-' || e.key === '_' || e.key === '[') {
                e.preventDefault();
                this.speedDown();
            } else if (e.key === '+' || e.key === '=' || e.key === ']') {
                e.preventDefault();
                this.speedUp();
            } else if (e.key === 'd' || e.key === 'D') {
                e.preventDefault();
                this.debugDraw.toggleMaster();
            } else if (e.key === 'c' || e.key === 'C') {
                e.preventDefault();
                void toggleTheme();
            } else if (e.key === 'Escape') {
                this.debugDraw.setPanelOpen(false);
            }
        });

        const handleSliderInput = () => {
            const target = Math.max(0, Math.min(this.data.length - 1, parseInt(slider.value, 10) - 1));
            if (target !== this.currentTurn) {
                this.seek(target);
            }
        };
        slider.addEventListener('input', handleSliderInput);
        slider.addEventListener('change', handleSliderInput);

        this.updateSpeedUI();
        this.renderTurn(0, true);
    }

    public setSpeedIndex(index: number): void {
        const clamped = Math.max(0, Math.min(SPEED_PRESETS.length - 1, index));
        if (clamped === this.speedIndex) return;
        this.speedIndex = clamped;
        Playback.turnTime = Playback.baseTurnTime / this.speed;
        this.updateSpeedUI();
    }

    public speedUp(): void {
        this.setSpeedIndex(this.speedIndex + 1);
    }

    public speedDown(): void {
        this.setSpeedIndex(this.speedIndex - 1);
    }

    public resetSpeed(): void {
        this.setSpeedIndex(DEFAULT_SPEED_INDEX);
    }

    private updateSpeedUI(): void {
        this.speedLabelBtn.textContent = `${this.speed}x`;
        this.speedDownBtn.disabled = this.speedIndex === 0;
        this.speedUpBtn.disabled = this.speedIndex === SPEED_PRESETS.length - 1;
        this.speedLabelBtn.classList.toggle('is-modified', this.speedIndex !== DEFAULT_SPEED_INDEX);
    }

    public seek(turnIndex: number): void {
        this.currentTurn = Math.max(0, Math.min(this.data.length - 1, turnIndex));
        this.turnProgress = 0;
        this.renderTurn(0, true);
    }

    public togglePlay(): void {
        if (this.playing) {
            this.stop();
        } else {
            this.play();
        }
    }

    public next(): void {
        if (this.currentTurn >= this.data.length - 1) return;
        this.currentTurn++;
        this.turnProgress = 0;
        this.renderTurn(0, true);
    }

    public previous(): void {
        if (this.currentTurn <= 0) return;
        this.currentTurn--;
        this.turnProgress = 0;
        this.renderTurn(0, true);
    }

    public play(): void {
        if (this.playing) return;
        if (this.currentTurn >= this.data.length - 1) {
            this.currentTurn = 0;
            this.turnProgress = 0;
        }

        (this.playButton.firstElementChild as HTMLSpanElement).textContent = 'pause';
        this.playing = true;
        this.renderTurn(this.turnProgress, false);
        this.lastFrameTime = performance.now();
        this.rafId = requestAnimationFrame(this.frameLoop);
    }

    public stop(): void {
        (this.playButton.firstElementChild as HTMLSpanElement).textContent = 'play_arrow';
        this.playing = false;
        if (this.rafId !== null) {
            cancelAnimationFrame(this.rafId);
            this.rafId = null;
        }
    }

    private frameLoop = (now: number): void => {
        if (!this.playing) return;

        // Clamp dt so tab switching or window pauses don't leap wildly
        const dt = Math.min(Math.max((now - this.lastFrameTime) / 1000, 0), 0.1);
        this.lastFrameTime = now;

        this.turnProgress += dt * (this.speed / Playback.baseTurnTime);

        if (this.turnProgress >= 1) {
            const steps = Math.floor(this.turnProgress);
            this.turnProgress -= steps;
            this.currentTurn = Math.min(this.currentTurn + steps, this.data.length - 1);

            if (this.currentTurn >= this.data.length - 1) {
                this.turnProgress = 0;
                this.renderTurn(0, true);
                this.stop();
                if (this.backUrl) {
                    location.replace(this.backUrl);
                }
                return;
            }

            this.renderTurn(this.turnProgress, steps > 1);
        } else {
            this.applyFrameInterpolation(this.turnProgress);
        }

        this.rafId = requestAnimationFrame(this.frameLoop);
    };

    private indexBulletsAndExplosions(turns: Turn[]): void {
        const lastBotClass = new Map<number, BotClass>();
        const bombLifetimeSeen = new Map<number, number>();

        for (let t = 0; t < turns.length; t++) {
            const turn = turns[t];
            if (turn.bots) {
                for (let i = 0; i < turn.bots.length; i++) {
                    const bot = turn.bots[i];
                    lastBotClass.set(bot.bot_id, bot.class);
                }
            }

            const bullets = turn.bullets;
            if (!bullets || bullets.length === 0) continue;

            const nextTurn = t + 1 < turns.length ? turns[t + 1] : undefined;
            let nextBulletIds: Set<number> | null = null;
            if (nextTurn?.bullets && nextTurn.bullets.length > 0) {
                nextBulletIds = new Set();
                for (let i = 0; i < nextTurn.bullets.length; i++) {
                    nextBulletIds.add(nextTurn.bullets[i].id);
                }
            }

            for (let i = 0; i < bullets.length; i++) {
                const bl = bullets[i];
                let cls = this.bulletClassById.get(bl.id);
                if (cls === undefined) {
                    cls =
                        (bl.bot_id !== undefined ? lastBotClass.get(bl.bot_id) : undefined) ??
                        this.debugDraw.getBotClass(bl.bot_id) ??
                        'ShooterBot';
                    this.bulletClassById.set(bl.id, cls);
                }

                if (cls === 'BomberBot') {
                    const seenCount = (bombLifetimeSeen.get(bl.id) ?? 0) + 1;
                    bombLifetimeSeen.set(bl.id, seenCount);

                    const vanishedNextTurn = nextTurn !== undefined && !(nextBulletIds?.has(bl.id) ?? false);
                    // BomberBot bomb lifetime is 4 ticks (1 spawn turn + 4 tick turns = 5 snapshots)
                    const expiredOnFinalTurn = nextTurn === undefined && seenCount >= 5;

                    if (vanishedNextTurn || expiredOnFinalTurn) {
                        let events = this.bombExplosionsByTurn.get(t);
                        if (!events) {
                            events = [];
                            this.bombExplosionsByTurn.set(t, events);
                        }
                        events.push({
                            id: bl.id,
                            gridX: roundHalfAwayFromZero(bl.position[0]),
                            gridY: roundHalfAwayFromZero(bl.position[1]),
                        });

                        let ids = this.detonatedBombIdsByTurn.get(t);
                        if (!ids) {
                            ids = new Set();
                            this.detonatedBombIdsByTurn.set(t, ids);
                        }
                        ids.add(bl.id);
                    }
                }
            }
        }
    }

    private applyFrameInterpolation(alpha: number): void {
        for (const key in this.bots) {
            this.bots[key].applyInterpolation(alpha);
        }
        for (const key in this.bullets) {
            this.bullets[key].applyInterpolation(alpha);
        }
        playerLayer.batchDraw();
        this.renderExplosions(alpha);
    }

    public renderTurn(alpha = 0, snap = false): void {
        const turn = this.data[this.currentTurn];
        if (!turn) return;
        const prevTurn = this.currentTurn > 0 ? this.data[this.currentTurn - 1] : undefined;
        const nextTurn = this.currentTurn + 1 < this.data.length ? this.data[this.currentTurn + 1] : undefined;

        Playback.turn = turn;
        this.setSlider(this.currentTurn);

        if (turn.players !== undefined) {
            leaderboard(turn.players);
        }

        this.renderBots(turn, prevTurn, nextTurn, alpha, snap);
        this.renderBullets(turn, nextTurn, alpha);
        playerLayer.batchDraw();

        this.renderExplosions(alpha);
        this.renderPings(turn);
        this.debugDraw.renderTurn(turn.debug_draw);
    }

    private renderExplosions(alpha: number): void {
        const active: ActiveExplosion[] = [];

        const curEvents = this.bombExplosionsByTurn.get(this.currentTurn);
        if (curEvents) {
            const progress = alpha * 0.5;
            for (let i = 0; i < curEvents.length; i++) {
                const ev = curEvents[i];
                active.push({ gridX: ev.gridX, gridY: ev.gridY, progress });
            }
        }

        const prevEvents = this.bombExplosionsByTurn.get(this.currentTurn - 1);
        if (prevEvents) {
            const progress = 0.5 + alpha * 0.5;
            for (let i = 0; i < prevEvents.length; i++) {
                const ev = prevEvents[i];
                active.push({ gridX: ev.gridX, gridY: ev.gridY, progress });
            }
        }

        this.explosions.render(active);
    }

    private renderBots(
        turn: Turn,
        prevTurn: Turn | undefined,
        nextTurn: Turn | undefined,
        alpha: number,
        snap: boolean,
    ): void {
        const turnBots = turn.bots ?? [];
        const updated = new Set<string>();

        let prevBotsByName: Map<string, BotData> | null = null;
        if (snap && prevTurn?.bots && prevTurn.bots.length > 0) {
            prevBotsByName = new Map();
            for (let i = 0; i < prevTurn.bots.length; i++) {
                const pb = prevTurn.bots[i];
                prevBotsByName.set(pb.name, pb);
            }
        }

        let nextBotsByName: Map<string, BotData> | null = null;
        if (nextTurn?.bots && nextTurn.bots.length > 0) {
            nextBotsByName = new Map();
            for (let i = 0; i < nextTurn.bots.length; i++) {
                const nb = nextTurn.bots[i];
                nextBotsByName.set(nb.name, nb);
            }
        }

        for (let i = 0; i < turnBots.length; i++) {
            const botData = turnBots[i];
            updated.add(botData.name);

            let bot = this.bots[botData.name];
            if (bot === undefined) {
                bot = new Bot(botData);
                this.bots[botData.name] = bot;
                this.botsById.set(botData.bot_id, bot);
                playerLayer.add(bot.shape);
            }

            bot.setTarget(
                botData,
                nextBotsByName?.get(botData.name),
                prevBotsByName?.get(botData.name),
                snap,
            );
            bot.applyInterpolation(alpha);
            botStats.updateIfSelected(botData);
        }

        for (const name of Object.keys(this.bots)) {
            if (updated.has(name)) continue;
            const deadBot = this.bots[name];
            this.botsById.delete(deadBot.id);
            deadBot.destroy();
            delete this.bots[name];
        }
    }

    private renderBullets(turn: Turn, nextTurn: Turn | undefined, alpha: number): void {
        const turnBullets = turn.bullets ?? [];
        const updated = new Set<number>();

        let nextBulletsById: Map<number, BulletData> | null = null;
        if (nextTurn?.bullets && nextTurn.bullets.length > 0) {
            nextBulletsById = new Map();
            for (let i = 0; i < nextTurn.bullets.length; i++) {
                const nb = nextTurn.bullets[i];
                nextBulletsById.set(nb.id, nb);
            }
        }

        const detonatedBombIds = this.detonatedBombIdsByTurn.get(this.currentTurn);

        for (let i = 0; i < turnBullets.length; i++) {
            const bulletData = turnBullets[i];
            const nextBullet = nextBulletsById?.get(bulletData.id);

            // Replace a detonating bomb with its 3x3 explosion effect on the detonation turn
            if (detonatedBombIds?.has(bulletData.id)) {
                continue;
            }

            // On the server, send_to_observer() runs before purge_bullets(), so a bullet's
            // final frame is its impact/expiry position. During playback, its flight into that
            // position already finished on the previous interval (k-1 -> k), so don't hold it
            // stationary for an extra tick during k -> k+1.
            if (this.playing && nextTurn !== undefined && nextBullet === undefined) {
                continue;
            }

            updated.add(bulletData.id);

            let bullet = this.bullets[bulletData.id];
            if (bullet === undefined) {
                const botClass =
                    this.bulletClassById.get(bulletData.id) ??
                    (bulletData.bot_id !== undefined ? this.botsById.get(bulletData.bot_id)?.class : undefined) ??
                    this.debugDraw.getBotClass(bulletData.bot_id) ??
                    'ShooterBot';
                bullet = new Bullet(bulletData, botClass);
                this.bullets[bulletData.id] = bullet;
                playerLayer.add(bullet.shape);
            }

            bullet.setTarget(bulletData.position, nextBullet?.position);
            bullet.applyInterpolation(alpha);
        }

        for (const key of Object.keys(this.bullets)) {
            const id = Number(key);
            if (updated.has(id)) continue;
            this.bullets[id].destroy();
            delete this.bullets[id];
        }
    }

    public renderPings(turn: Turn): void {
        updatePings(turn?.pings, botStats.selectedBot);
    }

    public refreshTheme(): void {
        for (const key in this.bots) {
            this.bots[key].refreshImage();
        }
        for (const key in this.bullets) {
            this.bullets[key].refreshImage();
        }
        playerLayer.batchDraw();
        this.explosions.refreshTheme();
    }
}
