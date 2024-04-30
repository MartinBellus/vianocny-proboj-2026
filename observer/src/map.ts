import Konva from "konva";
import { GameMap, TileType } from "./observer";
import Playback from "./playback";


export const MAP_CELLSIZE = 20;
export const mapTiles: MapTile[][] = [];
export let pingGrp: Konva.Group;
 // grass wall water bush spawn zone 
let images: any[] = ['/grass.png', '/wall.png', '/water.png', '/grass.png', '/grass.png', '/grass.png']
export async function createMap(mapLayer: Konva.Layer, map: GameMap) {
    const grp = new Konva.Group();
    pingGrp = new Konva.Group({
        visible: false
    });
    images = images.map(getImage)
    images = await Promise.all(images)
    

    for (let i = 0; i < map.height; i++) {
        mapTiles.push([])
        for (let j = 0; j < map.width; j++) {
            mapTiles[i].push(new MapTile(map.tiles[i][j].type, j, i))
            grp.add(mapTiles[i][j].group)
            pingGrp.add(mapTiles[i][j].pingGrp)
        }
    }

    grp.cache()
    mapLayer.add(grp, pingGrp);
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
    pingGrp: Konva.Group
    size = MAP_CELLSIZE
    pingText!: Konva.Text
    pingValue: number | undefined
    constructor(type: TileType, x: number, y: number) {
        this.group = new Konva.Group({
            x: x * this.size,
            y: y * this.size,
            width: this.size,
            height: this.size,
        });

        this.pingGrp = new Konva.Group({
            x: x * this.size,
            y: y * this.size,
            width: this.size,
            height: this.size,
            visible: false
        });
        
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
            width: 20,
            height: 20,
            fontSize: 20,
            text: '1',
            align: 'center',
            verticalAlign: 'middle',
            id: 'ping',
            // visible: false
        })
        this.pingText = pingText
        this.group.add(img)
        if(type === 4){
            this.group.add(new Konva.Circle({
                fill: 'red',
                opacity: 0.4,
                radius: MAP_CELLSIZE / 2
            }))
        }

        this.pingGrp.add(new Konva.Rect({
            width: 20,
            height: 20,
            x: -10,
            y: -10,
            fill: 'gray',
            opacity: 0.5
        }), pingText)
    }

    setPing(value: number | undefined, mine: boolean = false) {
        this.pingValue = value
        if(value === undefined) this.pingGrp.visible(false)
        else {
            this.pingGrp.visible(true);
            (this.pingGrp.children[0] as Konva.Rect).fill(mine ? 'green' : 'gray')
            this.pingText.text(value.toString())
        }
    }
}