import Konva from "konva";
import { BotClass, BulletData } from "./observer";
import { MAP_CELLSIZE } from "./map";
import { getActiveThemeImages } from "./theme";

const BULLET_WIDTH_BY_CLASS: Record<BotClass, number> = {
    ShooterBot: 20,
    HealerBot: 20,
    BomberBot: 24,
    MinerBot: 20,
};

const FALLBACK_BULLET_SIZE_BY_CLASS: Record<BotClass, { width: number; height: number }> = {
    ShooterBot: { width: 20, height: 9.33 },
    HealerBot: { width: 20, height: 9.33 },
    BomberBot: { width: 24, height: 16 },
    MinerBot: { width: 20, height: 20 },
};

function getBulletImage(botClass: BotClass): HTMLImageElement | undefined {
    const images = getActiveThemeImages();
    return images?.bullets[botClass] ?? images?.bullets.ShooterBot;
}

function getBulletSize(
    botClass: BotClass,
    img: HTMLImageElement | undefined,
): { width: number; height: number } {
    const width = BULLET_WIDTH_BY_CLASS[botClass];
    if (img && img.naturalWidth > 0 && img.naturalHeight > 0) {
        return {
            width,
            height: width * (img.naturalHeight / img.naturalWidth),
        };
    }
    return FALLBACK_BULLET_SIZE_BY_CLASS[botClass];
}

function getBulletRotation(data: BulletData, botClass: BotClass): number {
    if (botClass === 'MinerBot') {
        return 0;
    }
    const [dx, dy] = data.direction;
    if (dx === 0 && dy === 0) {
        return 0;
    }
    return (Math.atan2(dy, dx) * 180) / Math.PI;
}

export class Bullet {
    shape: Konva.Image;
    private botClass: BotClass;
    private fromX: number;
    private fromY: number;
    private toX: number;
    private toY: number;

    constructor(data: BulletData, botClass: BotClass) {
        this.botClass = botClass;
        const x = data.position[0] * MAP_CELLSIZE;
        const y = data.position[1] * MAP_CELLSIZE;

        this.fromX = x;
        this.fromY = y;
        this.toX = x;
        this.toY = y;

        const img = getBulletImage(botClass);
        const { width, height } = getBulletSize(botClass, img);

        this.shape = new Konva.Image({
            x,
            y,
            width,
            height,
            offsetX: width / 2,
            offsetY: height / 2,
            rotation: getBulletRotation(data, botClass),
            image: img,
            listening: false,
            perfectDrawEnabled: false,
            shadowForStrokeEnabled: false,
        });
    }

    public refreshImage(): void {
        const img = getBulletImage(this.botClass);
        if (img) {
            const { width, height } = getBulletSize(this.botClass, img);
            this.shape.image(img);
            this.shape.width(width);
            this.shape.height(height);
            this.shape.offsetX(width / 2);
            this.shape.offsetY(height / 2);
        }
    }

    public setTarget(curPos: [number, number], nextPos?: [number, number]): void {
        this.fromX = curPos[0] * MAP_CELLSIZE;
        this.fromY = curPos[1] * MAP_CELLSIZE;
        if (nextPos) {
            this.toX = nextPos[0] * MAP_CELLSIZE;
            this.toY = nextPos[1] * MAP_CELLSIZE;
        } else {
            this.toX = this.fromX;
            this.toY = this.fromY;
        }
    }

    public applyInterpolation(alpha: number): void {
        this.shape.x(this.fromX + (this.toX - this.fromX) * alpha);
        this.shape.y(this.fromY + (this.toY - this.fromY) * alpha);
    }

    public destroy(): void {
        this.shape.destroy();
    }
}
