import Konva from "konva";
import { BotData } from "./observer";
import { MAP_CELLSIZE } from "./map";
import Playback from "./playback";
import './stats.css'


export class Bot {
    shape: Konva.Group
    tween?: Konva.Tween
    constructor(private data: BotData) {
        this.shape = new Konva.Group({
            x: data.position[0] * MAP_CELLSIZE,
            y: data.position[1] * MAP_CELLSIZE
        })

        const body = new Konva.Rect({
            fill: 'red',
            x: -data.width / 2 * MAP_CELLSIZE,
            y: -data.length / 2 * MAP_CELLSIZE,
            width: data.width * MAP_CELLSIZE,
            height: data.length * MAP_CELLSIZE
        })

        const head = new Konva.Circle({
            fill: 'yellow',
            x: 0,
            y: 0,
            radius: MAP_CELLSIZE / 2
        })

        this.shape.on('click', () => {
            botStats.html(this.data)
        })

        this.shape.add(body, head)
    }

    public move(newData: BotData, animate: boolean = true) {
        this.data.position = newData.position
        this.data.health = newData.health
        if(botStats.selectedBotName == this.data.name){
            botStats.html(newData)
        }
        this.tween?.finish()
        if(!animate) {
            this.shape.position({
                x: newData.position[0] * MAP_CELLSIZE,
                y: newData.position[1] * MAP_CELLSIZE
            })
            return
        }

        this.tween = new Konva.Tween({
            node: this.shape,
            x: newData.position[0] * MAP_CELLSIZE,
            y: newData.position[1] * MAP_CELLSIZE,
            duration: Playback.turnTime
        })
        this.tween.play()
    }

    public destroy() {
        this.shape.destroy()
    }
}

class BotStats {
    parent: HTMLElement;
    selectedBotName: string | undefined
    constructor(parent: string) {
        this.parent = document.getElementById(parent)!
    }

    html(data: BotData): void {
        this.selectedBotName = data.name
        this.parent.innerHTML = `<div class="stats">
            <button class="close">
                <span class="material-icons-round">
                close
                </span>
            </button>
            <h3>${data.name} (${data.class})</h3>
            <p class="coords">X: ${data.position[0]} Y: ${data.position[1]}</p>
            <p>Health: ${data.health}</p>
            <p>CoolDown: ${data.shoot_cooldown}</p>
            <p>Vision: ${data.vision_range}</p>
            
        </div>`;
        (this.parent.getElementsByClassName('close')[0] as HTMLButtonElement).onclick = this.clear.bind(this)
    }

    clear(): void {
        this.parent.innerHTML = '';
        this.selectedBotName = undefined
    }
}

let botStats : BotStats
setTimeout(() => {
    botStats = new BotStats('stats')
}, 10);