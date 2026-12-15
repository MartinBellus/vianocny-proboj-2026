import fs from 'node:fs';
import path from 'node:path';
import { fileURLToPath } from 'node:url';
import { defineConfig, type Plugin } from 'vite';

const __dirname = path.dirname(fileURLToPath(import.meta.url));
const PUBLIC_DIR = path.resolve(__dirname, 'public');

function detectImageMime(buf: Buffer, filePath: string): string {
    if (buf.length >= 4 && buf[0] === 0x89 && buf[1] === 0x50 && buf[2] === 0x4e && buf[3] === 0x47) {
        return 'image/png';
    }
    if (buf.length >= 3 && buf[0] === 0xff && buf[1] === 0xd8 && buf[2] === 0xff) {
        return 'image/jpeg';
    }
    const ext = path.extname(filePath).toLowerCase();
    if (ext === '.jpg' || ext === '.jpeg') return 'image/jpeg';
    if (ext === '.webp') return 'image/webp';
    if (ext === '.svg') return 'image/svg+xml';
    return 'image/png';
}

function standaloneSingleFile(): Plugin {
    return {
        name: 'standalone-single-file',
        apply: 'build',
        enforce: 'post',

        transform(code, id) {
            if (!id.endsWith('/src/theme.ts') && !id.endsWith('\\src\\theme.ts')) {
                return null;
            }

            const transformed = code.replace(
                /(['"])(\.\/(?:christmas_theme\/)?[^'"]+\.(?:png|jpe?g|webp|svg))\1/gi,
                (_match, _quote, relPath: string) => {
                    const diskPath = path.resolve(PUBLIC_DIR, relPath.slice(2));
                    const buf = fs.readFileSync(diskPath);
                    const mime = detectImageMime(buf, diskPath);
                    const dataUri = `data:${mime};base64,${buf.toString('base64')}`;
                    return JSON.stringify(dataUri);
                },
            );

            return { code: transformed, map: null };
        },

        generateBundle(_options, bundle) {
            const htmlEntry = bundle['index.html'];
            if (!htmlEntry || htmlEntry.type !== 'asset' || typeof htmlEntry.source !== 'string') {
                return;
            }

            let html = htmlEntry.source;
            const cssContents: string[] = [];
            const jsContents: string[] = [];
            const toDelete: string[] = [];

            for (const [fileName, item] of Object.entries(bundle)) {
                if (fileName === 'index.html') continue;
                if (item.type === 'asset' && fileName.endsWith('.css')) {
                    const css = typeof item.source === 'string'
                        ? item.source
                        : Buffer.from(item.source).toString('utf8');
                    cssContents.push(css);
                    toDelete.push(fileName);
                } else if (item.type === 'chunk' && item.isEntry) {
                    jsContents.push(item.code);
                    toDelete.push(fileName);
                }
            }

            // Remove external module script & stylesheet links emitted by Vite
            html = html.replace(/<script\b[^>]*\bsrc="[^"]*"[^>]*><\/script>\s*/gi, '');
            html = html.replace(/<link\b[^>]*\brel="stylesheet"[^>]*>\s*/gi, '');
            html = html.replace(/<link\b[^>]*\brel="modulepreload"[^>]*>\s*/gi, '');

            if (cssContents.length > 0) {
                const combinedCss = cssContents.join('\n').replace(/<\/style/gi, '<\\/style');
                html = html.replace('</head>', () => `    <style>${combinedCss}</style>\n  </head>`);
            }

            if (jsContents.length > 0) {
                const combinedJs = jsContents.join('\n').replace(/<\/script/gi, '<\\/script');
                html = html.replace('</body>', () => `    <script>${combinedJs}</script>\n  </body>`);
            }

            htmlEntry.source = html;
            for (const fileName of toDelete) {
                delete bundle[fileName];
            }
        },
    };
}

export default defineConfig({
    server: {
        fs: {
            allow: ['..'],
        },
    },
    base: './',
    build: {
        copyPublicDir: false,
        cssCodeSplit: false,
        assetsInlineLimit: 100_000_000,
        rollupOptions: {
            output: {
                format: 'iife',
                inlineDynamicImports: true,
            },
        },
    },
    plugins: [standaloneSingleFile()],
});
