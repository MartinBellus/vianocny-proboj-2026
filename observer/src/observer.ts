import pako from 'pako';

export interface Turn {
    players?: Player[];
    map: GameMap | null;
    turn: number;
    bots: BotData[];
    bullets: BulletData[] | null;
    pings: PingData[] | null;
    zones?: Zone[];
    debug_draw?: DebugDrawData[] | null;
}

export interface DebugDrawDot {
    type: 'dot';
    pos: [number, number];
    color: string;
    bot: number;
    player: number;
}

export interface DebugDrawLine {
    type: 'line';
    start: [number, number];
    end: [number, number];
    color: string;
    bot: number;
    player: number;
}

export type DebugDrawData = DebugDrawDot | DebugDrawLine;

export interface Zone {
    radius: number;
    position: [number, number];
}

export interface Player {
    name: string;
    color?: string;
    score: Score;
}

export interface GameMap {
    width: number;
    height: number;
    tiles: MapTile[][];
}

export interface MapTile {
    type: TileType;
}

export type BotClass = 'ShooterBot' | 'HealerBot' | 'BomberBot' | 'MinerBot';

export interface BotData {
    name: string;
    class: BotClass;
    position: [number, number];
    health: number;
    width: number;
    length: number;
    vision_range: number;
    shoot_cooldown: number;
    player: number;
    bot_id: number;
}

export interface BulletData {
    position: [number, number];
    direction: [number, number];
    owner: number;
    id: number;
    bot_id?: number;
}

export interface PingData {
    position: [number, number];
    value: number;
    bot: number;
    player: number;
}

export type TileType = 0 | 1 | 2 | 3 | 4 | 5;

export interface Score {
    final_score: number;
    kills?: number;
    captures?: number;
}

const colourCache = new Map<string, string>();

export function getTeamName(botName: string): string {
    const idx = botName.lastIndexOf('_');
    return idx === -1 ? botName : botName.slice(0, idx);
}

export function stringToColour(str: string): string {
    const cached = colourCache.get(str);
    if (cached !== undefined) return cached;

    let hash = 0;
    for (let i = 0; i < str.length; i++) {
        hash = str.charCodeAt(i) + ((hash << 5) - hash);
    }
    let colour = '#';
    for (let i = 0; i < 3; i++) {
        const value = (hash >> (i * 8)) & 0xff;
        colour += value.toString(16).padStart(2, '0');
    }
    colourCache.set(str, colour);
    return colour;
}

export async function loadGame(file: File | Blob): Promise<Turn[]> {
    const unzipped = pako.inflate(await file.arrayBuffer());
    const json = new TextDecoder().decode(unzipped);

    const lines = json.split('\n');
    const turns: Turn[] = [];
    for (let i = 0; i < lines.length; i++) {
        const line = lines[i].trim();
        if (line.length > 0) {
            turns.push(JSON.parse(line));
        }
    }
    return turns;
}

export function loadHtmlImage(src: string): Promise<HTMLImageElement> {
    return new Promise((resolve, reject) => {
        const img = new Image();
        img.onload = () => resolve(img);
        img.onerror = (err) => reject(err);
        img.src = src;
    });
}
