import Konva from "konva";
import { BotClass, BulletData } from "./observer";
import { MAP_CELLSIZE } from "./map";
import { getActiveThemeImages } from "./theme";

function getBulletImage(botClass: BotClass): HTMLImageElement | undefined {
    const images = getActiveThemeImages();
    return images?.bullets[botClass] ?? images?.bullets.ShooterBot;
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
            image: getBulletImage(botClass),
            listening: false,
            perfectDrawEnabled: false,
            shadowForStrokeEnabled: false,
        });
    }

    public refreshImage(): void {
        const img = getBulletImage(this.botClass);
        if (img) {
            this.shape.image(img);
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
