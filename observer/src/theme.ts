import { BotClass, loadHtmlImage } from "./observer";

export type ThemeId = 'default' | 'christmas';

export interface ThemeImages {
    grass: HTMLImageElement;
    wall: HTMLImageElement;
    water: HTMLImageElement;
    bush: HTMLImageElement;
    bots: Record<BotClass, HTMLImageElement>;
    bullets: Record<BotClass, HTMLImageElement>;
}

interface ThemeSpritePaths {
    grass: string;
    wall: string;
    water: string;
    bush: string;
    bots: Record<BotClass, string>;
    bullets: Record<BotClass, string>;
}

const THEME_SPRITE_PATHS: Record<ThemeId, ThemeSpritePaths> = {
    default: {
        grass: './grass.png',
        wall: './wall.png',
        water: './water.png',
        bush: './bush.png',
        bots: {
            BomberBot: './bomber_bot.png',
            HealerBot: './healer_bot.png',
            MinerBot: './miner_bot.png',
            ShooterBot: './bot.png',
        },
        bullets: {
            HealerBot: './syringe.png',
            BomberBot: './bomb.png',
            MinerBot: './mine.png',
            ShooterBot: './bullet.png',
        },
    },
    christmas: {
        grass: './christmas_theme/grass.png',
        wall: './christmas_theme/wall.jpeg',
        water: './christmas_theme/water.png',
        bush: './christmas_theme/bush.png',
        bots: {
            BomberBot: './christmas_theme/bomber_bot.png',
            HealerBot: './christmas_theme/healer_bot.png',
            MinerBot: './christmas_theme/miner_bot.png',
            ShooterBot: './christmas_theme/bot.png',
        },
        bullets: {
            HealerBot: './christmas_theme/syringe.png',
            BomberBot: './christmas_theme/bomb.png',
            MinerBot: './christmas_theme/mine.png',
            ShooterBot: './christmas_theme/bullet.png',
        },
    },
};

const STORAGE_KEY = 'observer-theme';
const DEFAULT_THEME: ThemeId = 'christmas';

const themeImageCache = new Map<ThemeId, Promise<ThemeImages>>();
let currentTheme: ThemeId = DEFAULT_THEME;
let activeImages: ThemeImages | null = null;
let switchToken = 0;

const themeChangeListeners: Array<(theme: ThemeId) => void> = [];
const themeAppliedListeners: Array<(images: ThemeImages, theme: ThemeId) => void> = [];

function applyDomTheme(theme: ThemeId): void {
    document.documentElement.dataset.theme = theme;
}

function saveThemePreference(theme: ThemeId): void {
    try {
        window.localStorage.setItem(STORAGE_KEY, theme);
    } catch {
        // Ignore storage errors (e.g. private browsing / restricted iframe)
    }
}

export function resolveInitialTheme(urlParams?: URLSearchParams): ThemeId {
    const param = urlParams?.get('theme');
    if (param === 'christmas' || param === 'default') {
        return param;
    }

    try {
        const saved = window.localStorage.getItem(STORAGE_KEY);
        if (saved === 'christmas' || saved === 'default') {
            return saved;
        }
    } catch {
        // Ignore storage errors
    }

    return DEFAULT_THEME;
}

export function initTheme(theme: ThemeId): void {
    currentTheme = theme;
    applyDomTheme(theme);
    for (const listener of themeChangeListeners) {
        listener(theme);
    }
}

export function getTheme(): ThemeId {
    return currentTheme;
}

export function getActiveThemeImages(): ThemeImages | null {
    return activeImages;
}

export function setActiveThemeImages(images: ThemeImages): void {
    activeImages = images;
}

export function loadThemeImages(theme: ThemeId = currentTheme): Promise<ThemeImages> {
    let cached = themeImageCache.get(theme);
    if (!cached) {
        const paths = THEME_SPRITE_PATHS[theme];
        cached = Promise.all([
            loadHtmlImage(paths.grass),
            loadHtmlImage(paths.wall),
            loadHtmlImage(paths.water),
            loadHtmlImage(paths.bush),
            loadHtmlImage(paths.bots.BomberBot),
            loadHtmlImage(paths.bots.HealerBot),
            loadHtmlImage(paths.bots.MinerBot),
            loadHtmlImage(paths.bots.ShooterBot),
            loadHtmlImage(paths.bullets.HealerBot),
            loadHtmlImage(paths.bullets.BomberBot),
            loadHtmlImage(paths.bullets.MinerBot),
            loadHtmlImage(paths.bullets.ShooterBot),
        ])
            .then(([
                grass,
                wall,
                water,
                bush,
                bomberBot,
                healerBot,
                minerBot,
                shooterBot,
                healerBullet,
                bomberBullet,
                minerBullet,
                shooterBullet,
            ]): ThemeImages => ({
                grass,
                wall,
                water,
                bush,
                bots: {
                    BomberBot: bomberBot,
                    HealerBot: healerBot,
                    MinerBot: minerBot,
                    ShooterBot: shooterBot,
                },
                bullets: {
                    HealerBot: healerBullet,
                    BomberBot: bomberBullet,
                    MinerBot: minerBullet,
                    ShooterBot: shooterBullet,
                },
            }))
            .catch((err) => {
                themeImageCache.delete(theme);
                throw err;
            });
        themeImageCache.set(theme, cached);
    }
    return cached;
}

export async function setTheme(theme: ThemeId): Promise<void> {
    if (theme === currentTheme && activeImages !== null) {
        return;
    }

    const previousTheme = currentTheme;
    currentTheme = theme;
    applyDomTheme(theme);
    saveThemePreference(theme);
    for (const listener of themeChangeListeners) {
        listener(theme);
    }

    const token = ++switchToken;
    try {
        const images = await loadThemeImages(theme);
        if (token !== switchToken) return;
        activeImages = images;
        for (const listener of themeAppliedListeners) {
            listener(images, theme);
        }
    } catch (err) {
        console.error(`Failed to load ${theme} theme sprites:`, err);
        if (token !== switchToken) return;
        currentTheme = previousTheme;
        applyDomTheme(previousTheme);
        saveThemePreference(previousTheme);
        for (const listener of themeChangeListeners) {
            listener(previousTheme);
        }
    }
}

export function toggleTheme(): Promise<void> {
    return setTheme(currentTheme === 'christmas' ? 'default' : 'christmas');
}

export function onThemeChange(listener: (theme: ThemeId) => void): void {
    themeChangeListeners.push(listener);
}

export function onThemeApplied(listener: (images: ThemeImages, theme: ThemeId) => void): void {
    themeAppliedListeners.push(listener);
}
