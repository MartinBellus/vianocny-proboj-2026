import Konva from "konva";
import { GameMap, TileType } from "./observer";


export const MAP_CELLSIZE = 20;
export function createMap(mapLayer: Konva.Layer, map: GameMap) {
    const grp = new Konva.Group();
    const mapInst: MapTile[][] = [];
    console.log(map);
    

    for (let i = 0; i < map.width; i++) {
        mapInst.push([])
        for (let j = 0; j < map.height; j++) {
            mapInst[i].push(new MapTile(map.tiles[i][j].type, j, i))
            grp.add(mapInst[i][j].group)
        }
    }

    grp.cache()
    mapLayer.add(grp);
}


export class MapTile {
    group: Konva.Group
    size = MAP_CELLSIZE
    pingText: Konva.Text
    constructor(type: TileType, x: number, y: number) {
        this.group = new Konva.Group({
            x: x * this.size,
            y: y * this.size,
            width: this.size,
            height: this.size,
        });
        const img = new Konva.Rect({
            x: -this.size / 2,
            y: -this.size / 2,
            width: this.size,
            height: this.size,
            fill: this.getColor(type)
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

    getColor(type: TileType) {
        switch(type){
            case 0b011:
                return 'green'
            case 0b000:
                return 'gray'
            case 0b111:
                return 'white'
            case 0b010:
                return 'lightblue'
        }
    }

    setPing(value: number | undefined) {
        if(!value) this.pingText.visible(false)
        else {
            this.pingText.visible(true)
            this.pingText.text(value.toString())
        }
    }
}