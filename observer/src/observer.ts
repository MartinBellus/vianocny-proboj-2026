import Konva from 'konva';
import pako from 'pako';

export interface Turn {
    players: Player[];
    map: GameMap;
    turn: number;
    bots: BotData[];
    bullets: BulletData[];
    pings: PingData[];
    zones: Zone[];
}

export interface Zone {
    radius: number;
    position: [number, number]
}

export interface Player {
    name: String;
    color: String;
    score: Score;
    // 
}

export interface GameMap {
    width: number;
    height: number;
    tiles: MapTile[][];
}

export interface MapTile {
    type: TileType
}

export type BotClass = 'ShooterBot' | 'HealerBot' | 'BomberBot' | 'MinerBot'

export interface BotData {
    name: string
    class: BotClass
    position: [number, number],
    health: number
    width: number
    length: number
    vision_range: number
    shoot_cooldown: number
    player: number
    bot_id: number
}

export interface BulletData {
    position: [number, number]
    direction: [number, number]
    owner: number
    id: number
    bot_id?: number
}

export interface PingData {
    position: [number, number]
    value: number
    bot: number
    player: number
}


export type TileType = 0 | 1 | 2 | 3 | 4 | 5

interface Score {
    final_score: number;
    kills: number;
    captures: number;
    // ... ine statistiky
}

export async function loadGame(file: File | Blob): Promise<Turn[]> {
    const unzipped = pako.inflate(await file.arrayBuffer());
    const json = new TextDecoder().decode(unzipped);
    
    const turns = json.split('\n');
    turns.splice(turns.length - 1, 1);
    return turns.map(turn => JSON.parse(turn));
}

export async function loadImage(src:string) {
    return new Promise<Konva.Image>((resolve)=>{
        Konva.Image.fromURL(src, resolve)
    })
}
