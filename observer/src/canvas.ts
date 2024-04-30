import Konva from 'konva';
import { Turn } from './observer';
import { MAP_CELLSIZE, createMap } from './map';
import { CreateBushes } from './bush';
import { CreateZones } from './zone';

export let playerLayer: Konva.Layer

export async function createCanvas (id: string, data: Turn[]): Promise<Konva.Stage> {
    const stage = new Konva.Stage({
        container: document.getElementById(id)! as HTMLDivElement,
        width: window.innerWidth,
        height: window.innerHeight,
        draggable: true,
        offsetX: -MAP_CELLSIZE / 2,
        offsetY: -MAP_CELLSIZE / 2
    })

    const mapLayer = new Konva.Layer({
      imageSmoothingEnabled: false
    });
    playerLayer = new Konva.Layer();
    const bushLayer = new Konva.Layer({
      listening: false,
      imageSmoothingEnabled: false
    });
    stage.add(mapLayer, playerLayer, bushLayer);
    
    await createMap(mapLayer, data[0].map);
    await CreateBushes(data[0].map, bushLayer);
    CreateZones(data[0].zones, bushLayer);
    const minScale = Math.min(window.innerHeight / (MAP_CELLSIZE * data[0].map.height), window.innerWidth / (MAP_CELLSIZE * data[0].map.width));
    stage.position({ x: (stage.width() - data[0].map.width * MAP_CELLSIZE * minScale) / 2, y: 0 });
  
    stage.scale({ x: minScale, y: minScale })
  
    const scaleBy = 1.1;
    stage.on('wheel', (e) => {
      // stop default scrolling
      e.evt.preventDefault();
  
      var oldScale = stage.scaleX();
      var pointer = stage.getPointerPosition() || { x: 0, y: 0 };
  
      var mousePointTo = {
        x: (pointer.x - stage.x()) / oldScale,
        y: (pointer.y - stage.y()) / oldScale,
      };
  
      // how to scale? Zoom in? Or zoom out?
      let direction = e.evt.deltaY > 0 ? -1 : 1;
  
      // when we zoom on trackpad, e.evt.ctrlKey is true
      // in that case lets revert direction
      if (e.evt.ctrlKey) {
        direction = -direction;
      }
  
      var newScale = clamp(direction > 0 ? oldScale * scaleBy : oldScale / scaleBy, minScale, 15);
  
      stage.scale({ x: newScale, y: newScale });
  
      var newPos = {
        x: pointer.x - mousePointTo.x * newScale,
        y: pointer.y - mousePointTo.y * newScale,
      };
      stage.position(newPos);
    });

    return stage;
}

function clamp(val: number, min: number, max: number) {
    return Math.min(Math.max(val, min), max);
}