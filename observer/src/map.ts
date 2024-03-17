import Konva from "konva";
import { GameMap } from "./observer";


export const MAP_CELLSIZE = 20;
export function createMap(mapLayer: Konva.Layer, map: GameMap) {
    const grp = new Konva.Group();
    
    // vytvorenie mapy

    mapLayer.add(grp);
}