import Konva from "konva";
import { Zone } from "./observer";
import { MAP_CELLSIZE } from "./map";


export function CreateZones(zones: Zone[], layer: Konva.Layer) {
    const zoneGrp = new Konva.Group()
    for (const zone of zones) {
        zoneGrp.add(new Konva.Circle({
            fill: 'yellow',
            opacity: 0.7,
            radius: zone.radius * MAP_CELLSIZE,
            x: zone.position[0] * MAP_CELLSIZE,
            y: zone.position[1] * MAP_CELLSIZE
        }))
    }

    layer.add(zoneGrp)
}