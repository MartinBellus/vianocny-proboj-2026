import Konva from "konva";
import { BotData } from "./observer";
import { MAP_CELLSIZE } from "./map";
import Playback from "./playback";


export class Bot {
    shape: Konva.Group
    tween?: Konva.Tween
    constructor(private data: BotData) {
        this.shape = new Konva.Group({
            x: data.position.x * MAP_CELLSIZE,
            y: data.position.y * MAP_CELLSIZE
        })

        const body = new Konva.Rect({
            fill: 'red',
            x: -data.width / 2 * MAP_CELLSIZE,
            y: -data.health / 2 * MAP_CELLSIZE,
            width: data.width * MAP_CELLSIZE,
            height: data.length * MAP_CELLSIZE
        })

        const head = new Konva.Circle({
            fill: 'yellow',
            x: 0,
            y: 0,
            radius: MAP_CELLSIZE / 2
        })

        this.shape.add(body, head)
    }

    public move(newData: BotData, animate: boolean = true) {
        this.data.position = newData.position
        this.tween?.finish()
        if(!animate) {
            this.shape.position({
                x: newData.position.x * MAP_CELLSIZE,
                y: newData.position.y * MAP_CELLSIZE
            })
            return
        }

        this.tween = new Konva.Tween({
            node: this.shape,
            x: newData.position.x * MAP_CELLSIZE,
            y: newData.position.y * MAP_CELLSIZE,
            duration: Playback.turnTime
        })
        this.tween.play()
    }

    public destroy() {
        this.shape.destroy()
    }
}