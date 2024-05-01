import Konva from "konva";
import { BotClass, BulletData, loadImage } from "./observer";
import Playback from "./playback";
import { MAP_CELLSIZE } from "./map";

let bulletImg: Konva.Image

function init() {
    loadImage('/bullet.png').then((img)=>{
        img.setAttrs({
            width: 20,
            height: 8,
            offsetX: 10,
            offsetY: -4,
            rotation: 90
        })
        bulletImg = img
    })
}
init()

const bulletImages: Record<BotClass, string> = {
    'HealerBot': './syringe.png',
    'BomberBot': './bomb.png',
    'MinerBot': './mine.png',
    'ShooterBot': './bullet.png'
}

export class Bullet {
    shape: Konva.Group
    tween?: Konva.Tween
    constructor(data: BulletData) {
        const angle = Math.atan2(data.direction[1], data.direction[0]) * 180 / Math.PI
        this.shape = new Konva.Group({
            x: data.position[0] * MAP_CELLSIZE,
            y: data.position[1] * MAP_CELLSIZE,
            rotation: angle + 90,
            opacity: 0
        })
        this.shape.add(bulletImg.clone())
    }

    public move(newPos: [number, number]) {
        this.tween?.finish();
        this.tween = new Konva.Tween({
            node: this.shape,
            opacity: 1, 
            duration: Playback.turnTime,
            x: newPos[0] * MAP_CELLSIZE,
            y: newPos[1] * MAP_CELLSIZE,
            onFinish: () => {
                this.tween = undefined
            }
        })
        this.tween.play()
    }

    public destroy() {
        this.shape.destroy()
    }
}