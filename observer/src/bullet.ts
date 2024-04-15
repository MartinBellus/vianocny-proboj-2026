import Konva from "konva";
import { BulletData } from "./observer";
import Playback from "./playback";
import { MAP_CELLSIZE } from "./map";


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
        this.shape.add(new Konva.Rect({
            width: 4,
            height: 10,
            x: -2,
            y: 5,
            fill: 'black'
        }))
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