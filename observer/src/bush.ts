import Konva from "konva";
import { GameMap } from "./observer";
import { MAP_CELLSIZE } from "./map";

async function loadImage(src:string) {
    return new Promise<Konva.Image>((resolve)=>{
        Konva.Image.fromURL(src, resolve)
    })
}

export async function CreateBushes(map: GameMap, bushLayer: Konva.Layer) {
    const bushGroup = new Konva.Group()
    const img = await loadImage('/bush.png')
    img.width(MAP_CELLSIZE)
    img.height(MAP_CELLSIZE)
    img.offsetX(MAP_CELLSIZE / 2)
    img.offsetY(MAP_CELLSIZE / 2)
    img.opacity(0.7)
    for (let i = 0; i < map.width; i++) {
        for (let j = 0; j < map.height; j++) {
            if(map.tiles[i][j].type == 3) {
                bushGroup.add(img.clone({
                    x: MAP_CELLSIZE * j,
                    y: MAP_CELLSIZE * i
                }))
            }
        }
    }

    bushLayer.add(bushGroup);
}