import Konva from "konva";
import { BotData, GameMap, PingData } from "./observer";
import { ThemeImages } from "./theme";

export const MAP_CELLSIZE = 20;

export function prepareTileSprite(img: HTMLImageElement): HTMLImageElement | HTMLCanvasElement {
    if (img.naturalWidth <= MAP_CELLSIZE * 2 && img.naturalHeight <= MAP_CELLSIZE * 2) {
        return img;
    }

    const tileCanvas = document.createElement('canvas');
    tileCanvas.width = MAP_CELLSIZE;
    tileCanvas.height = MAP_CELLSIZE;
    const tileCtx = tileCanvas.getContext('2d')!;
    tileCtx.imageSmoothingEnabled = true;
    tileCtx.imageSmoothingQuality = 'high';
    tileCtx.drawImage(img, 0, 0, MAP_CELLSIZE, MAP_CELLSIZE);
    return tileCanvas;
}

interface ActivePing {
    x: number;
    y: number;
    value: string;
    mine: boolean;
}

let pingLayerRef: Konva.Layer | null = null;
let activePings: ActivePing[] = [];

export function createMap(mapLayer: Konva.Layer, map: GameMap, images: ThemeImages): void {
    const grassSprite = prepareTileSprite(images.grass);
    const wallSprite = prepareTileSprite(images.wall);
    const waterSprite = prepareTileSprite(images.water);

    const tileImages: Record<number, HTMLImageElement | HTMLCanvasElement> = {
        0: grassSprite,
        1: wallSprite,
        2: waterSprite,
        3: grassSprite,
        4: grassSprite,
        5: grassSprite,
    };

    const canvas = document.createElement('canvas');
    canvas.width = map.width * MAP_CELLSIZE;
    canvas.height = map.height * MAP_CELLSIZE;
    const ctx = canvas.getContext('2d')!;
    ctx.imageSmoothingEnabled = false;

    const halfCell = MAP_CELLSIZE / 2;

    for (let i = 0; i < map.height; i++) {
        const row = map.tiles[i];
        const py = i * MAP_CELLSIZE;
        for (let j = 0; j < map.width; j++) {
            const tile = row[j];
            if (!tile) continue;
            const px = j * MAP_CELLSIZE;
            const img = tileImages[tile.type] ?? grassSprite;
            ctx.drawImage(img, px, py, MAP_CELLSIZE, MAP_CELLSIZE);

            if (tile.type === 4) {
                ctx.save();
                ctx.fillStyle = 'rgba(255, 0, 0, 0.4)';
                ctx.beginPath();
                ctx.arc(px + halfCell, py + halfCell, halfCell, 0, Math.PI * 2);
                ctx.fill();
                ctx.restore();
            }
        }
    }

    const existing = mapLayer.findOne<Konva.Image>('.map');
    if (existing) {
        existing.image(canvas);
    } else {
        mapLayer.destroyChildren();
        mapLayer.add(new Konva.Image({
            name: 'map',
            image: canvas,
            x: -halfCell,
            y: -halfCell,
            width: canvas.width,
            height: canvas.height,
            listening: false,
            perfectDrawEnabled: false,
        }));
    }
    mapLayer.batchDraw();
}

export function createPingOverlay(pingLayer: Konva.Layer): void {
    pingLayerRef = pingLayer;
    activePings = [];
    pingLayer.destroyChildren();

    const halfCell = MAP_CELLSIZE / 2;
    const pingShape = new Konva.Shape({
        listening: false,
        perfectDrawEnabled: false,
        sceneFunc: (context) => {
            if (activePings.length === 0) return;
            const ctx = context._context;
            ctx.save();
            ctx.font = '20px sans-serif';
            ctx.textAlign = 'center';
            ctx.textBaseline = 'middle';

            for (let i = 0; i < activePings.length; i++) {
                const p = activePings[i];
                const cx = p.x * MAP_CELLSIZE;
                const cy = p.y * MAP_CELLSIZE;

                ctx.globalAlpha = 0.5;
                ctx.fillStyle = p.mine ? 'green' : 'gray';
                ctx.fillRect(cx - halfCell, cy - halfCell, MAP_CELLSIZE, MAP_CELLSIZE);

                ctx.globalAlpha = 1;
                ctx.fillStyle = 'black';
                ctx.fillText(p.value, cx, cy);
            }
            ctx.restore();
        },
    });

    pingLayer.add(pingShape);
    pingLayer.batchDraw();
}

export function updatePings(
    pings: PingData[] | null | undefined,
    selectedBot: BotData | undefined,
): void {
    if (!pingLayerRef) return;

    const hadPings = activePings.length > 0;
    activePings = [];

    if (selectedBot && pings && pings.length > 0) {
        for (let i = 0; i < pings.length; i++) {
            const ping = pings[i];
            if (ping.player === selectedBot.player) {
                activePings.push({
                    x: ping.position[0],
                    y: ping.position[1],
                    value: ping.value.toString(),
                    mine: ping.bot === selectedBot.bot_id,
                });
            }
        }
    }

    if (hadPings || activePings.length > 0) {
        pingLayerRef.batchDraw();
    }
}
