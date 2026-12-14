import { Player, stringToColour } from "./observer";
import './leaderboard.css';

interface RowElements {
    row: HTMLDivElement;
    scoreEl: HTMLParagraphElement;
    lastScore: number;
}

let containerEl: HTMLDivElement | null = null;
let listEl: HTMLDivElement | null = null;
const rows = new Map<string, RowElements>();
let lastOrder: string[] = [];

export function resetLeaderboard(): void {
    rows.clear();
    lastOrder = [];
    containerEl = null;
    listEl = null;
    const parent = document.querySelector<HTMLDivElement>('#leaderboard');
    if (parent) parent.innerHTML = '';
}

export function leaderboard(players: Player[]): void {
    const parent = document.querySelector<HTMLDivElement>('#leaderboard');
    if (!parent) return;

    if (!containerEl || !parent.contains(containerEl)) {
        rows.clear();
        lastOrder = [];
        containerEl = document.createElement('div');
        containerEl.className = 'leaderboard';

        const heading = document.createElement('h1');
        heading.textContent = 'Leaderboard';
        containerEl.append(heading);

        listEl = document.createElement('div');
        containerEl.append(listEl);

        parent.innerHTML = '';
        parent.append(containerEl);
    }

    const sorted = [...players].sort((a, b) => {
        const diff = b.score.final_score - a.score.final_score;
        if (diff !== 0) return diff;
        return a.name.localeCompare(b.name);
    });

    const newOrder: string[] = [];
    let orderChanged = sorted.length !== lastOrder.length;

    for (let i = 0; i < sorted.length; i++) {
        const player = sorted[i];
        const name = player.name;
        newOrder.push(name);
        if (!orderChanged && lastOrder[i] !== name) {
            orderChanged = true;
        }

        let entry = rows.get(name);
        if (!entry) {
            const row = document.createElement('div');
            row.className = 'player';

            const header = document.createElement('header');

            const nameWrap = document.createElement('div');
            nameWrap.className = 'player-name';

            const pill = document.createElement('div');
            pill.className = 'player-pill';
            pill.style.backgroundColor = stringToColour(name);

            const nameP = document.createElement('p');
            nameP.textContent = name;

            nameWrap.append(pill, nameP);

            const scoreEl = document.createElement('p');
            scoreEl.textContent = player.score.final_score.toString();

            header.append(nameWrap, scoreEl);
            row.append(header);

            entry = { row, scoreEl, lastScore: player.score.final_score };
            rows.set(name, entry);
            orderChanged = true;
        } else if (entry.lastScore !== player.score.final_score) {
            entry.lastScore = player.score.final_score;
            entry.scoreEl.textContent = player.score.final_score.toString();
        }
    }

    if (orderChanged && listEl) {
        const activeNames = new Set(newOrder);
        for (const [name, entry] of rows) {
            if (!activeNames.has(name)) {
                entry.row.remove();
                rows.delete(name);
            }
        }
        for (let i = 0; i < newOrder.length; i++) {
            const entry = rows.get(newOrder[i])!;
            listEl.append(entry.row);
        }
        lastOrder = newOrder;
    }
}
