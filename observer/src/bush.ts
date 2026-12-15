import Konva from "konva";
import { GameMap } from "./observer";
import { MAP_CELLSIZE, prepareTileSprite } from "./map";
import { ThemeImages } from "./theme";

export function CreateBushes(map: GameMap, bushLayer: Konva.Layer, images: ThemeImages): void {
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

    const sprite = prepareTileSprite(images.bush);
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
                ctx.drawImage(sprite, j * MAP_CELLSIZE, py, MAP_CELLSIZE, MAP_CELLSIZE);
            }
        }
    }

    const existing = bushLayer.findOne<Konva.Image>('.bushes');
    if (existing) {
        existing.image(canvas);
    } else {
        const bushImage = new Konva.Image({
            name: 'bushes',
            image: canvas,
            x: -MAP_CELLSIZE / 2,
            y: -MAP_CELLSIZE / 2,
            width: canvas.width,
            height: canvas.height,
            listening: false,
            perfectDrawEnabled: false,
        });
        bushLayer.add(bushImage);
        bushImage.moveToBottom();
    }
    bushLayer.batchDraw();
}
