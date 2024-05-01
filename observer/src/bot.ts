import Konva from "konva";
import { BotClass, BotData } from "./observer";
import { MAP_CELLSIZE } from "./map";
import Playback from "./playback";
import './stats.css'

export function stringToColour(str: string) {
    let hash = 0;
    str.split('').forEach(char => {
      hash = char.charCodeAt(0) + ((hash << 5) - hash)
    })
    let colour = '#'
    for (let i = 0; i < 3; i++) {
      const value = (hash >> (i * 8)) & 0xff
      colour += value.toString(16).padStart(2, '0')
    }
    return colour
}


const classImages: Record<BotClass, string> = {
    'BomberBot': './bot.png',
    'HealerBot': './healer_bot.png',
    'MinerBot': './miner_bot.png',
    'ShooterBot': './bot.png'
}

export class Bot {
    shape: Konva.Group
    tween?: Konva.Tween
    private lastPos = [0,0]

    get class() {
        return this.data.class
    }

    get id() {
        return this.data.bot_id
    }

    constructor(private data: BotData) {
        this.shape = new Konva.Group({
            x: data.position[0] * MAP_CELLSIZE,
            y: data.position[1] * MAP_CELLSIZE
        })
        const img = new Image()
        img.src = classImages[data.class]
        const body = new Konva.Image({
            // fill: 'red',
            x: -data.width / 2 * MAP_CELLSIZE,
            y: -data.length / 2 * MAP_CELLSIZE,
            width: data.width * MAP_CELLSIZE,
            height: data.length * MAP_CELLSIZE,
            image: img
        })

        const head = new Konva.Circle({
            fill: stringToColour(data.name.split('_')[0]),
            x: 0,
            y: 0,
            radius: MAP_CELLSIZE / 2
        })

        this.shape.on('click', () => {
            botStats.html(this.data)
        })

        this.lastPos = data.position
        this.shape.add(body, head)
    }

    public move(newData: BotData, animate: boolean = true) {
        this.data.position = newData.position
        this.data.health = newData.health
        if(botStats.selectedBot?.bot_id == this.data.bot_id){
            botStats.html(newData)
        }
        const delta = {
            x: this.lastPos[0] - newData.position[0],
            y: this.lastPos[1] - newData.position[1]
        }
        this.tween?.finish()
        if(!animate) {
            this.shape.position({
                x: newData.position[0] * MAP_CELLSIZE,
                y: newData.position[1] * MAP_CELLSIZE
            })
            return
        }
        this.shape.rotation(Math.atan2(delta.y, delta.x) * 180 / Math.PI - 90)
            
        this.tween = new Konva.Tween({
            node: this.shape,
            x: newData.position[0] * MAP_CELLSIZE,
            y: newData.position[1] * MAP_CELLSIZE,
            rotation: Math.atan2(delta.y, delta.x) * 180 / Math.PI - 90,
            duration: Playback.turnTime
        })
        this.tween.play()
        this.lastPos = newData.position
    }

    public destroy() {
        this.shape.destroy()
    }
}

class BotStats {
    parent: HTMLElement;
    selectedBot: BotData | undefined
    constructor(parent: string) {
        this.parent = document.getElementById(parent)!
    }

    html(data: BotData): void {
        this.selectedBot = data
        Playback.inst.renderPings(Playback.turn)
        this.parent.innerHTML = `<div class="stats">
            <button class="close">
                <span class="material-icons-round">
                close
                </span>
            </button>
            <h3><div class="player-pill" style="background-color: ${stringToColour(this.selectedBot.name.split('_')[0])}"></div>${data.name} (${data.class})</h3>
            <p class="coords">X: ${data.position[0]} Y: ${data.position[1]}</p>
            <p>Health: ${data.health}</p>
            <p>CoolDown: ${data.shoot_cooldown}</p>
            <p>Vision: ${data.vision_range}</p>
            
        </div>`;
        (this.parent.getElementsByClassName('close')[0] as HTMLButtonElement).onclick = this.clear.bind(this)
    }

    clear(): void {
        this.parent.innerHTML = '';
        this.selectedBot = undefined
        Playback.inst.renderPings(Playback.turn)
    }
}

export let botStats : BotStats
setTimeout(() => {
    botStats = new BotStats('stats')
}, 10);