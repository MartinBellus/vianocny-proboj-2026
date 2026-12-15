import Konva from 'konva';
import { GameMap, Turn } from './observer';
import { MAP_CELLSIZE, createMap, createPingOverlay } from './map';
import { CreateBushes } from './bush';
import { CreateZones } from './zone';
import { ThemeImages, getTheme, loadThemeImages, setActiveThemeImages } from './theme';

export let playerLayer: Konva.Layer;
export let explosionLayer: Konva.Layer;
export let debugLayer: Konva.Layer;

let activeStage: Konva.Stage | null = null;
let activeMapLayer: Konva.Layer | null = null;
let activeBushLayer: Konva.Layer | null = null;
let activeMap: GameMap | null = null;
let resizeHandler: (() => void) | null = null;

export function refreshCanvasTheme(images: ThemeImages): void {
    if (!activeMap || !activeMapLayer || !activeBushLayer) return;
    createMap(activeMapLayer, activeMap, images);
    CreateBushes(activeMap, activeBushLayer, images);
}

export async function createCanvas(id: string, data: Turn[]): Promise<Konva.Stage> {
    if (resizeHandler) {
        window.removeEventListener('resize', resizeHandler);
        resizeHandler = null;
    }
    if (activeStage) {
        activeStage.destroy();
        activeStage = null;
    }
    activeMapLayer = null;
    activeBushLayer = null;
    activeMap = null;

    const map = data[0].map!;

    const stage = new Konva.Stage({
        container: document.getElementById(id)! as HTMLDivElement,
        width: window.innerWidth,
        height: window.innerHeight,
        draggable: true,
        offsetX: -MAP_CELLSIZE / 2,
        offsetY: -MAP_CELLSIZE / 2,
    });
    activeStage = stage;

    const mapLayer = new Konva.Layer({
        listening: false,
        imageSmoothingEnabled: false,
    });
    const pingLayer = new Konva.Layer({
        listening: false,
    });
    playerLayer = new Konva.Layer();
    const bushLayer = new Konva.Layer({
        listening: false,
        imageSmoothingEnabled: false,
    });
    explosionLayer = new Konva.Layer({
        listening: false,
    });
    debugLayer = new Konva.Layer({
        listening: false,
    });

    stage.add(mapLayer, pingLayer, playerLayer, bushLayer, explosionLayer, debugLayer);

    const initialTheme = getTheme();
    let images = await loadThemeImages(initialTheme);
    const latestTheme = getTheme();
    if (latestTheme !== initialTheme) {
        images = await loadThemeImages(latestTheme);
    }
    setActiveThemeImages(images);

    activeMapLayer = mapLayer;
    activeBushLayer = bushLayer;
    activeMap = map;

    createMap(mapLayer, map, images);
    CreateBushes(map, bushLayer, images);

    createPingOverlay(pingLayer);
    CreateZones(data[0].zones, bushLayer);
    bushLayer.batchDraw();

    const getMinScale = () =>
        Math.min(
            window.innerHeight / (MAP_CELLSIZE * map.height),
            window.innerWidth / (MAP_CELLSIZE * map.width),
        );

    let minScale = getMinScale();
    stage.position({
        x: (stage.width() - map.width * MAP_CELLSIZE * minScale) / 2,
        y: (stage.height() - map.height * MAP_CELLSIZE * minScale) / 2,
    });
    stage.scale({ x: minScale, y: minScale });

    resizeHandler = () => {
        stage.width(window.innerWidth);
        stage.height(window.innerHeight);
        minScale = getMinScale();
        stage.batchDraw();
    };
    window.addEventListener('resize', resizeHandler);

    const scaleBy = 1.1;
    stage.on('wheel', (e) => {
        e.evt.preventDefault();

        const oldScale = stage.scaleX();
        const pointer = stage.getPointerPosition() || { x: 0, y: 0 };

        const mousePointTo = {
            x: (pointer.x - stage.x()) / oldScale,
            y: (pointer.y - stage.y()) / oldScale,
        };

        let direction = e.evt.deltaY > 0 ? -1 : 1;
        if (e.evt.ctrlKey) {
            direction = -direction;
        }

        const newScale = clamp(
            direction > 0 ? oldScale * scaleBy : oldScale / scaleBy,
            minScale,
            15,
        );

        stage.scale({ x: newScale, y: newScale });
        stage.position({
            x: pointer.x - mousePointTo.x * newScale,
            y: pointer.y - mousePointTo.y * newScale,
        });
    });

    return stage;
}

function clamp(val: number, min: number, max: number): number {
    return Math.min(Math.max(val, min), max);
}
