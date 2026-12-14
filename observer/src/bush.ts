import Konva from "konva";
import { GameMap, loadHtmlImage } from "./observer";
import { MAP_CELLSIZE } from "./map";

export async function CreateBushes(map: GameMap, bushLayer: Konva.Layer): Promise<void> {
    let hasBushes = false;
    for (let i = 0; i < map.height && !hasBushes; i++) {
        for (let j = 0; j < map.width; j++) {
            if (map.tiles[i][j]?.type === 3) {
                hasBushes = true;
                break;
            }
        }
    }
    if (!hasBushes) return;

    const img = await loadHtmlImage('./bush.png');
    const canvas = document.createElement('canvas');
    canvas.width = map.width * MAP_CELLSIZE;
    canvas.height = map.height * MAP_CELLSIZE;
    const ctx = canvas.getContext('2d')!;
    ctx.imageSmoothingEnabled = false;
    ctx.globalAlpha = 0.7;

    for (let i = 0; i < map.height; i++) {
        const row = map.tiles[i];
        const py = i * MAP_CELLSIZE;
        for (let j = 0; j < map.width; j++) {
            if (row[j]?.type === 3) {
                ctx.drawImage(img, j * MAP_CELLSIZE, py, MAP_CELLSIZE, MAP_CELLSIZE);
            }
        }
    }

    bushLayer.add(new Konva.Image({
        image: canvas,
        x: -MAP_CELLSIZE / 2,
        y: -MAP_CELLSIZE / 2,
        width: canvas.width,
        height: canvas.height,
        listening: false,
        perfectDrawEnabled: false,
    }));
}
