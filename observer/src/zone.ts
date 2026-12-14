import Konva from "konva";
import { Zone } from "./observer";
import { MAP_CELLSIZE } from "./map";

export function CreateZones(zones: Zone[] | undefined, layer: Konva.Layer): void {
    if (!zones || zones.length === 0) return;

    const zoneGrp = new Konva.Group({ listening: false });
    for (const zone of zones) {
        zoneGrp.add(new Konva.Circle({
            fill: 'yellow',
            opacity: 0.7,
            radius: zone.radius * MAP_CELLSIZE,
            x: zone.position[0] * MAP_CELLSIZE,
            y: zone.position[1] * MAP_CELLSIZE,
            listening: false,
            perfectDrawEnabled: false,
            shadowForStrokeEnabled: false,
        }));
    }

    layer.add(zoneGrp);
}
