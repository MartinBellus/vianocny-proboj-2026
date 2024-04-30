import Konva from "konva";
import { Bot, botStats } from "./bot";
import { Bullet } from "./bullet";
import { playerLayer } from "./canvas";
import { leaderboard } from "./leaderboard";
import { mapTiles, pingGrp } from "./map";
import { GameMap, Turn } from "./observer";


export default class Playback {
    currentTurn: number = -1;
    static turnTime = 0.2;
    playing = false;
    playInterval: number | null = null;
    playButton: HTMLButtonElement;
    bots: Record<string, Bot> = {};
    bullets: Record<number, Bullet> = {};
    static turn: Turn;
    static map: GameMap;
    static inst: Playback;
    constructor(private data: Turn[], private setSlider: (value: number) => void, slider: HTMLInputElement, private backUrl: string | null) {
        document.getElementById('forward')!.addEventListener('click', () => {
            this.next();
        });
        document.getElementById('reverse')!.addEventListener('click', () => {
            this.previous();
        });
        Playback.inst = this;
        this.playButton = document.getElementById('play')! as HTMLButtonElement;
        this.playButton.addEventListener('click', this.togglePlay.bind(this));
        window.addEventListener('keydown', (e) => {
            if (e.key == ' ') {
                e.preventDefault();
                
                this.togglePlay();
            }
            else if (e.key == 'ArrowRight') {
                this.next();
            }
            else if (e.key == 'ArrowLeft') {
                this.previous();
            }
            else if (e.key == 'Home') {
                this.seek(0);
            }
            else if (e.key == 'End') {
                this.seek(this.data.length - 1);
            }
        });
        setSlider(0);
        slider.onchange = () => {
            const v = parseInt(slider.value) / parseInt(slider.max) * 100;
            console.log(v);
            this.seek(parseInt(slider.value));
        }
        Playback.map = data[0].map;
        
    }

    seek(time: number) {
        this.currentTurn = time;
        this.renderTurn();
    }


    togglePlay() {        
        if (this.playing) {
            this.stop();
        }
        else {
            this.play();
        }
    }

    next() {
        if (this.currentTurn == this.data.length - 1) return;
        this.currentTurn++;
        this.renderTurn();
    }

    previous() {
        if (this.currentTurn == 0) return;
        this.currentTurn--;
        this.renderTurn();
    }

    play() {
        (this.playButton.childNodes[0] as HTMLSpanElement).innerHTML = 'pause';
        this.playing = true;
        this.playInterval = setInterval(() => {
            if (this.currentTurn == this.data.length - 1) {
                if (this.backUrl) {
                    location.replace(this.backUrl);
                }
                this.stop();
            }
            this.next();
        }, Playback.turnTime * 1000);
    }

    stop() {
        (this.playButton.childNodes[0] as HTMLSpanElement).innerHTML = 'play_arrow';
        this.playing = false;
        if (this.playInterval) {
            clearInterval(this.playInterval);
        }
    }

    renderTurn() {
        const turn = this.data[this.currentTurn];
        Playback.turn = turn;
        this.setSlider(this.currentTurn);
        if(turn.players != undefined)
            leaderboard(turn.players);
 
        console.log(turn);
        if(this.currentTurn > 0){
            this.renderBots(turn);
            this.renderBullets(turn)
            this.renderPings(turn)
        } else{
            for (const bot of Object.keys(this.bots)) {
                this.bots[bot].destroy()
            }
            this.bots = {}
            for (const bullet of Object.keys(this.bullets)) {
                this.bullets[parseInt(bullet)].destroy()
            }
            this.bullets = {}
        }
    }

    private renderBots(turn: Turn) {
        const updated = new Set()
        
        for (const bot of turn.bots) {
            updated.add(bot.name);
            if (this.bots[bot.name] == undefined) {
                this.bots[bot.name] = new Bot(bot);
                playerLayer.add(this.bots[bot.name].shape);
            } else {
                this.bots[bot.name].move(bot);
            }
        }

        for (const bot of Object.keys(this.bots)) {
            if (updated.has(bot)) continue;
            this.bots[bot].destroy();
            delete this.bots[bot];
        }
    }

    private renderBullets(turn: Turn) {
        const updated = new Set()
        
        for (const bullet of turn.bullets) {
            updated.add(bullet.id);
            if(this.bullets[bullet.id] == undefined) {
                this.bullets[bullet.id] = new Bullet(bullet)
                playerLayer.add(this.bullets[bullet.id].shape)
            } else {
                this.bullets[bullet.id].move(bullet.position)
            }
        }
        
        for (const bullet of Object.keys(this.bullets)) {
            const id = parseInt(bullet)
            if (updated.has(id)) continue;
            this.bullets[id].destroy();
            delete this.bullets[id];
        }
    }

    private pingsClear = true
    public renderPings(turn: Turn) {
        if(this.pingsClear && botStats.selectedBot == undefined) return
        for (let i = 0; i < Playback.map.width; i++) {
            for (let j = 0; j < Playback.map.height; j++) {
                if(mapTiles[i][j].pingValue != undefined){
                    mapTiles[i][j].setPing(undefined)
                }
            }
        }
        pingGrp.visible(false)
        this.pingsClear = true
        console.log(botStats.selectedBot);
        if(botStats.selectedBot == undefined) return
        for (const ping of turn.pings) {
            if(ping.player == botStats.selectedBot.player){
                mapTiles[ping.position[0]][ping.position[1]].setPing(ping.value, ping.bot == botStats.selectedBot.bot_id)
                this.pingsClear = false;
            }
        }

        if(!this.pingsClear) {
            pingGrp.visible(true)
        }
    }
}