import Konva from "konva";
import { GameMap, TileType } from "./observer";


export const MAP_CELLSIZE = 20;
export const mapTiles: MapTile[][] = [];
 // grass wall water bush spawn zone 
let images: any[] = ['/grass.png', '/wall.png', '/water.png', '/grass.png', '/grass.png', '/grass.png']
export async function createMap(mapLayer: Konva.Layer, map: GameMap) {
    const grp = new Konva.Group();
    images = images.map(getImage)
    images = await Promise.all(images)
    

    for (let i = 0; i < map.height; i++) {
        mapTiles.push([])
        for (let j = 0; j < map.width; j++) {
            mapTiles[i].push(new MapTile(map.tiles[i][j].type, j, i))
            grp.add(mapTiles[i][j].group)
        }
    }

    grp.cache()
    mapLayer.add(grp);
}

async function getImage(src: string): Promise<Konva.Image> {
    return new Promise(resolve=> {
        Konva.Image.fromURL(src, (img)=> {
            img.cache()
            img.width(MAP_CELLSIZE)
            img.height(MAP_CELLSIZE)
            resolve(img)
        })
    })
}



export class MapTile {
    group: Konva.Group
    size = MAP_CELLSIZE
    pingText!: Konva.Text
    constructor(type: TileType, x: number, y: number) {
        this.group = new Konva.Group({
            x: x * this.size,
            y: y * this.size,
            width: this.size,
            height: this.size,
        });

        console.log(type);
        
        const img = images[type].clone({
            x: -this.size / 2,
            y: -this.size / 2,
            width: this.size,
            height: this.size
        })
        const pingText = new Konva.Text({
            fill: 'black',
            x: -10,
            y: -10,
            width: 10,
            height: 20,
            fontSize: 5,
            text: '100',
            align: 'center',
            verticalAlign: 'center',
            id: 'ping',
            visible: false
        })
        this.pingText = pingText

        this.group.add(img, pingText)
    }

    setPing(value: number | undefined) {
        if(!value) this.pingText.visible(false)
        else {
            this.pingText.visible(true)
            this.pingText.text(value.toString())
        }
    }
}