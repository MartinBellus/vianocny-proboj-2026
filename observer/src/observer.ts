import pako from 'pako';

export interface Turn {
    players: Player[];
    map: GameMap;
    // asi sem pojde mapa / dalsie veci od playera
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

export type TileType = 'wall' | 'bush' | 'water' | 'empty'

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