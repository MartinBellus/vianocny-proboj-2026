import Konva from "konva";
import { MAP_CELLSIZE } from "./map";
import { getTheme } from "./theme";

export interface BombExplosionEvent {
    id: number;
    gridX: number;
    gridY: number;
}

export interface ActiveExplosion {
    gridX: number;
    gridY: number;
    progress: number; // 0 = detonation peak, 1 = fully faded
}

function drawStarburst(
    ctx: CanvasRenderingContext2D,
    cx: number,
    cy: number,
    points: number,
    outerRadius: number,
    innerRadius: number,
    rotationRad: number,
): void {
    const step = Math.PI / points;
    ctx.beginPath();
    for (let i = 0; i < points * 2; i++) {
        const r = i % 2 === 0 ? outerRadius : innerRadius;
        const a = rotationRad + i * step;
        const x = cx + Math.cos(a) * r;
        const y = cy + Math.sin(a) * r;
        if (i === 0) {
            ctx.moveTo(x, y);
        } else {
            ctx.lineTo(x, y);
        }
    }
    ctx.closePath();
}

export class ExplosionController {
    private activeExplosions: ActiveExplosion[] = [];
    private hadExplosions = false;

    constructor(private layer: Konva.Layer) {
        this.setupLayer();
    }

    private setupLayer(): void {
        this.layer.destroyChildren();

        const explosionShape = new Konva.Shape({
            listening: false,
            perfectDrawEnabled: false,
            sceneFunc: (context) => {
                const items = this.activeExplosions;
                if (items.length === 0) return;

                const ctx = context._context;
                const isChristmas = getTheme() === 'christmas';
                const halfExtent = 1.5 * MAP_CELLSIZE;
                const size = 3 * MAP_CELLSIZE;

                for (let i = 0; i < items.length; i++) {
                    this.drawExplosion(ctx, items[i], halfExtent, size, isChristmas);
                }
            },
        });

        this.layer.add(explosionShape);
        this.layer.batchDraw();
    }

    private drawExplosion(
        ctx: CanvasRenderingContext2D,
        exp: ActiveExplosion,
        halfExtent: number,
        size: number,
        isChristmas: boolean,
    ): void {
        const p = Math.max(0, Math.min(1, exp.progress));
        const fade = 1 - p;
        if (fade <= 0.001) return;

        const cx = exp.gridX * MAP_CELLSIZE;
        const cy = exp.gridY * MAP_CELLSIZE;
        const left = cx - halfExtent;
        const top = cy - halfExtent;
        const easeOut = 1 - fade * fade;
        const seed = ((exp.gridX * 73856093) ^ (exp.gridY * 19349663)) & 0xffff;
        const baseRot = (seed % 360) * (Math.PI / 180);

        ctx.save();

        // Clip internal blast visuals to the exact 3x3 tile footprint
        ctx.beginPath();
        ctx.rect(left, top, size, size);
        ctx.clip();

        // 1. 3x3 blast zone radial glow fill
        const bgGrad = ctx.createRadialGradient(cx, cy, 0, cx, cy, halfExtent * 1.4);
        bgGrad.addColorStop(0, `rgba(255, 245, 190, ${0.65 * fade})`);
        bgGrad.addColorStop(0.45, `rgba(255, 130, 20, ${0.5 * fade})`);
        bgGrad.addColorStop(1, `rgba(205, 32, 18, ${0.32 * fade})`);
        ctx.fillStyle = bgGrad;
        ctx.fillRect(left, top, size, size);

        // 2. Subtle 3x3 inner tile grid lines so affected cells are clearly readable
        ctx.strokeStyle = `rgba(255, 224, 130, ${0.32 * fade})`;
        ctx.lineWidth = 1;
        ctx.beginPath();
        ctx.moveTo(left + MAP_CELLSIZE, top);
        ctx.lineTo(left + MAP_CELLSIZE, top + size);
        ctx.moveTo(left + 2 * MAP_CELLSIZE, top);
        ctx.lineTo(left + 2 * MAP_CELLSIZE, top + size);
        ctx.moveTo(left, top + MAP_CELLSIZE);
        ctx.lineTo(left + size, top + MAP_CELLSIZE);
        ctx.moveTo(left, top + 2 * MAP_CELLSIZE);
        ctx.lineTo(left + size, top + 2 * MAP_CELLSIZE);
        ctx.stroke();

        // 3. Expanding shockwave ring inside the 3x3 area
        if (p < 0.78) {
            const ringT = p / 0.78;
            const ringRadius = MAP_CELLSIZE * (0.45 + 1.05 * ringT);
            ctx.strokeStyle = isChristmas
                ? `rgba(255, 232, 145, ${(1 - ringT) * 0.85})`
                : `rgba(255, 210, 120, ${(1 - ringT) * 0.85})`;
            ctx.lineWidth = 2.6 * (1 - ringT) + 0.8;
            ctx.beginPath();
            ctx.arc(cx, cy, ringRadius, 0, Math.PI * 2);
            ctx.stroke();
        }

        // 4. Stylized central fireball burst
        const burstOuter = MAP_CELLSIZE * (0.75 + 0.55 * easeOut);
        const burstInner = burstOuter * 0.52;
        const burstAlpha = Math.pow(fade, 1.25);

        drawStarburst(ctx, cx, cy, 10, burstOuter, burstInner, baseRot + p * 0.35);
        ctx.fillStyle = `rgba(255, 110, 15, ${0.72 * burstAlpha})`;
        ctx.fill();

        if (p < 0.65) {
            const coreFade = 1 - p / 0.65;
            drawStarburst(
                ctx,
                cx,
                cy,
                8,
                burstOuter * 0.62,
                burstInner * 0.58,
                -baseRot - p * 0.25,
            );
            ctx.fillStyle = `rgba(255, 248, 195, ${0.88 * coreFade})`;
            ctx.fill();
        }

        // 5. Radial sparks / embers (festive gold sparkles in Christmas theme)
        const sparkCount = 8;
        for (let s = 0; s < sparkCount; s++) {
            const angle = baseRot + (s * Math.PI * 2) / sparkCount + (s % 2 === 0 ? 0.12 : -0.12);
            const dist = MAP_CELLSIZE * (0.4 + 0.95 * easeOut * (0.85 + ((seed + s * 37) % 30) / 100));
            const sx = cx + Math.cos(angle) * dist;
            const sy = cy + Math.sin(angle) * dist;
            const sparkSize = (2.6 - 1.2 * p) * (s % 2 === 0 ? 1.15 : 0.85);

            if (isChristmas && s % 2 === 0) {
                drawStarburst(ctx, sx, sy, 4, sparkSize * 1.5, sparkSize * 0.45, angle);
                ctx.fillStyle = `rgba(255, 236, 150, ${0.95 * fade})`;
                ctx.fill();
            } else {
                ctx.fillStyle = s % 2 === 0
                    ? `rgba(255, 220, 90, ${0.9 * fade})`
                    : `rgba(255, 95, 35, ${0.85 * fade})`;
                ctx.beginPath();
                ctx.arc(sx, sy, Math.max(0.8, sparkSize), 0, Math.PI * 2);
                ctx.fill();
            }
        }

        ctx.restore();

        // 6. Crisp 3x3 perimeter border
        ctx.save();
        ctx.strokeStyle = isChristmas
            ? `rgba(255, 215, 90, ${0.88 * fade})`
            : `rgba(255, 96, 24, ${0.88 * fade})`;
        ctx.lineWidth = 2;
        ctx.strokeRect(left + 1, top + 1, size - 2, size - 2);
        ctx.restore();
    }

    public render(explosions: ActiveExplosion[]): void {
        this.activeExplosions = explosions;
        const hasNow = explosions.length > 0;
        if (this.hadExplosions || hasNow) {
            this.hadExplosions = hasNow;
            this.layer.batchDraw();
        }
    }

    public refreshTheme(): void {
        if (this.activeExplosions.length > 0) {
            this.layer.batchDraw();
        }
    }
}
