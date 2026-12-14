import Konva from "konva";
import { BotClass, BulletData, loadHtmlImage } from "./observer";
import { MAP_CELLSIZE } from "./map";

const bulletImagePaths: Record<BotClass, string> = {
    HealerBot: './syringe.png',
    BomberBot: './bomb.png',
    MinerBot: './mine.png',
    ShooterBot: './bullet.png',
};

const bulletImages: Partial<Record<BotClass, HTMLImageElement>> = {};
let preloadPromise: Promise<void> | null = null;

export function preloadBulletImages(): Promise<void> {
    if (!preloadPromise) {
        const entries = Object.entries(bulletImagePaths) as [BotClass, string][];
        preloadPromise = Promise.all(
            entries.map(async ([cls, src]) => {
                bulletImages[cls] = await loadHtmlImage(src);
            })
        ).then(() => undefined);
    }
    return preloadPromise;
}

export class Bullet {
    shape: Konva.Image;
    private fromX: number;
    private fromY: number;
    private toX: number;
    private toY: number;

    constructor(data: BulletData, botClass: BotClass) {
        const angle = Math.atan2(data.direction[1], data.direction[0]) * 180 / Math.PI;
        const x = data.position[0] * MAP_CELLSIZE;
        const y = data.position[1] * MAP_CELLSIZE;

        this.fromX = x;
        this.fromY = y;
        this.toX = x;
        this.toY = y;

        this.shape = new Konva.Image({
            x,
            y,
            width: 20,
            height: 8,
            offsetX: 10,
            offsetY: 4,
            rotation: angle + 180,
            image: bulletImages[botClass] ?? bulletImages.ShooterBot,
            listening: false,
            perfectDrawEnabled: false,
            shadowForStrokeEnabled: false,
        });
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
