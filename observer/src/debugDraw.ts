import Konva from "konva";
import { MAP_CELLSIZE } from "./map";
import { BotClass, DebugDrawData, Turn, getTeamName, stringToColour } from "./observer";
import "./debugDraw.css";

export interface BotRosterEntry {
    botId: number;
    name: string;
    playerId: number;
    botClass?: BotClass;
    hasDraws: boolean;
}

export interface TeamRosterEntry {
    playerId: number;
    name: string;
    color: string;
    bots: BotRosterEntry[];
}

const SHORT_CLASS_NAMES: Record<BotClass, string> = {
    ShooterBot: "Shooter",
    HealerBot: "Healer",
    BomberBot: "Bomber",
    MinerBot: "Miner",
};

export class DebugDrawController {
    private enabled = true;
    private enabledBots = new Set<number>();
    private allBotIds: number[] = [];
    private teams: TeamRosterEntry[] = [];
    private botClassById = new Map<number, BotClass>();
    private hasAnyDebugDraw = false;

    private rawTurnItems: DebugDrawData[] | null | undefined = null;
    private visibleItems: DebugDrawData[] = [];
    private hadVisibleItems = false;

    private panelOpen = false;
    private panelEl: HTMLElement;
    private menuBtn: HTMLButtonElement;
    private menuLabelEl: HTMLSpanElement;
    private masterCheckbox: HTMLInputElement | null = null;
    private teamCheckboxes = new Map<number, HTMLInputElement>();
    private botCheckboxes = new Map<number, HTMLInputElement>();

    private listeners: Array<() => void> = [];

    constructor(
        turns: Turn[],
        private layer: Konva.Layer,
        panelContainer: HTMLElement,
        menuButton: HTMLButtonElement,
    ) {
        this.panelEl = panelContainer;
        this.menuBtn = menuButton;
        this.menuLabelEl = menuButton.querySelector<HTMLSpanElement>(".btn-label")!;

        this.buildRoster(turns);
        this.setupLayer();
        this.buildPanelUI();
        this.syncUI();

        this.menuBtn.addEventListener("click", (e) => {
            e.stopPropagation();
            this.togglePanel();
        });
    }

    private buildRoster(turns: Turn[]): void {
        const teamMap = new Map<number, { name: string; bots: Map<number, BotRosterEntry> }>();

        const ensureTeam = (playerId: number, teamName?: string) => {
            let team = teamMap.get(playerId);
            if (!team) {
                team = { name: teamName ?? `Team ${playerId}`, bots: new Map() };
                teamMap.set(playerId, team);
            } else if (teamName && team.name.startsWith("Team ")) {
                team.name = teamName;
            }
            return team;
        };

        for (let t = 0; t < turns.length; t++) {
            const turn = turns[t];
            if (turn.bots) {
                for (let i = 0; i < turn.bots.length; i++) {
                    const b = turn.bots[i];
                    const teamName = getTeamName(b.name);
                    const team = ensureTeam(b.player, teamName);
                    this.botClassById.set(b.bot_id, b.class);

                    let entry = team.bots.get(b.bot_id);
                    if (!entry) {
                        entry = {
                            botId: b.bot_id,
                            name: b.name,
                            playerId: b.player,
                            botClass: b.class,
                            hasDraws: false,
                        };
                        team.bots.set(b.bot_id, entry);
                    } else {
                        entry.name = b.name;
                        entry.botClass = b.class;
                    }
                }
            }

            if (turn.debug_draw && turn.debug_draw.length > 0) {
                this.hasAnyDebugDraw = true;
                for (let i = 0; i < turn.debug_draw.length; i++) {
                    const d = turn.debug_draw[i];
                    const team = ensureTeam(d.player);
                    let entry = team.bots.get(d.bot);
                    if (!entry) {
                        entry = {
                            botId: d.bot,
                            name: `${team.name}_${d.bot}`,
                            playerId: d.player,
                            hasDraws: true,
                        };
                        team.bots.set(d.bot, entry);
                    } else {
                        entry.hasDraws = true;
                    }
                }
            }
        }

        const sortedTeams = Array.from(teamMap.entries())
            .map(([playerId, info]): TeamRosterEntry => ({
                playerId,
                name: info.name,
                color: stringToColour(info.name),
                bots: Array.from(info.bots.values()).sort((a, b) =>
                    a.name.localeCompare(b.name, undefined, { numeric: true })
                ),
            }))
            .sort((a, b) => a.name.localeCompare(b.name, undefined, { numeric: true }));

        this.teams = sortedTeams;
        this.allBotIds = [];
        for (const team of this.teams) {
            for (const bot of team.bots) {
                this.allBotIds.push(bot.botId);
                this.enabledBots.add(bot.botId);
            }
        }
    }

    private setupLayer(): void {
        this.layer.destroyChildren();
        const dotRadius = MAP_CELLSIZE / 4;
        const twoPi = Math.PI * 2;

        const debugShape = new Konva.Shape({
            listening: false,
            perfectDrawEnabled: false,
            sceneFunc: (context) => {
                const items = this.visibleItems;
                if (items.length === 0) return;

                const ctx = context._context;
                ctx.save();
                ctx.lineWidth = 2;
                ctx.lineCap = "round";

                let lastFill = "";
                let lastStroke = "";

                for (let i = 0; i < items.length; i++) {
                    const item = items[i];
                    if (item.type === "dot") {
                        if (item.color !== lastFill) {
                            ctx.fillStyle = item.color;
                            lastFill = item.color;
                        }
                        ctx.beginPath();
                        ctx.arc(
                            item.pos[0] * MAP_CELLSIZE,
                            item.pos[1] * MAP_CELLSIZE,
                            dotRadius,
                            0,
                            twoPi,
                        );
                        ctx.fill();
                    } else if (item.type === "line") {
                        if (item.color !== lastStroke) {
                            ctx.strokeStyle = item.color;
                            lastStroke = item.color;
                        }
                        ctx.beginPath();
                        ctx.moveTo(item.start[0] * MAP_CELLSIZE, item.start[1] * MAP_CELLSIZE);
                        ctx.lineTo(item.end[0] * MAP_CELLSIZE, item.end[1] * MAP_CELLSIZE);
                        ctx.stroke();
                    }
                }
                ctx.restore();
            },
        });

        this.layer.add(debugShape);
        this.layer.batchDraw();
    }

    private buildPanelUI(): void {
        this.panelEl.innerHTML = "";
        this.teamCheckboxes.clear();
        this.botCheckboxes.clear();

        const panel = document.createElement("div");
        panel.className = "debug-panel";

        // Header
        const header = document.createElement("div");
        header.className = "debug-panel-header";

        const masterLabel = document.createElement("label");
        masterLabel.className = "debug-master-toggle";
        const masterCb = document.createElement("input");
        masterCb.type = "checkbox";
        masterCb.checked = this.enabled;
        masterCb.addEventListener("change", () => {
            this.enabled = masterCb.checked;
            if (this.enabled && this.enabledBots.size === 0) {
                for (const id of this.allBotIds) {
                    this.enabledBots.add(id);
                }
            }
            this.onFilterChanged();
        });
        this.masterCheckbox = masterCb;

        const masterTitle = document.createElement("span");
        masterTitle.textContent = "Debug Draws";
        masterLabel.append(masterCb, masterTitle);

        const headerActions = document.createElement("div");
        headerActions.className = "debug-header-actions";

        const allBtn = document.createElement("button");
        allBtn.type = "button";
        allBtn.className = "debug-mini-btn";
        allBtn.textContent = "All";
        allBtn.addEventListener("click", () => this.setAll(true));

        const noneBtn = document.createElement("button");
        noneBtn.type = "button";
        noneBtn.className = "debug-mini-btn";
        noneBtn.textContent = "None";
        noneBtn.addEventListener("click", () => this.setAll(false));

        const closeBtn = document.createElement("button");
        closeBtn.type = "button";
        closeBtn.className = "debug-close-btn";
        closeBtn.title = "Close";
        closeBtn.innerHTML = `<span class="material-icons-round">close</span>`;
        closeBtn.addEventListener("click", () => this.setPanelOpen(false));

        headerActions.append(allBtn, noneBtn, closeBtn);
        header.append(masterLabel, headerActions);
        panel.append(header);

        if (!this.hasAnyDebugDraw) {
            const note = document.createElement("div");
            note.className = "debug-empty-note";
            note.textContent = "No debug draws recorded in this log.";
            panel.append(note);
        }

        // Team & bot tree
        const list = document.createElement("div");
        list.className = "debug-team-list";

        for (const team of this.teams) {
            const teamBlock = document.createElement("div");
            teamBlock.className = "debug-team-block";

            const teamRow = document.createElement("div");
            teamRow.className = "debug-row debug-team-row";

            const teamLabel = document.createElement("label");
            teamLabel.className = "debug-row-label";

            const teamCb = document.createElement("input");
            teamCb.type = "checkbox";
            teamCb.addEventListener("change", () => this.toggleTeam(team.playerId));
            this.teamCheckboxes.set(team.playerId, teamCb);

            const pill = document.createElement("span");
            pill.className = "debug-color-dot";
            pill.style.backgroundColor = team.color;

            const teamNameSpan = document.createElement("span");
            teamNameSpan.className = "debug-team-name";
            teamNameSpan.textContent = team.name;

            teamLabel.append(teamCb, pill, teamNameSpan);

            const teamOnlyBtn = document.createElement("button");
            teamOnlyBtn.type = "button";
            teamOnlyBtn.className = "debug-only-btn";
            teamOnlyBtn.textContent = "Only";
            teamOnlyBtn.title = `Show only ${team.name}'s debug draws`;
            teamOnlyBtn.addEventListener("click", () => this.soloTeam(team.playerId));

            teamRow.append(teamLabel, teamOnlyBtn);
            teamBlock.append(teamRow);

            const botsContainer = document.createElement("div");
            botsContainer.className = "debug-bot-list";

            for (const bot of team.bots) {
                const botRow = document.createElement("div");
                botRow.className = "debug-row debug-bot-row";

                const botLabel = document.createElement("label");
                botLabel.className = "debug-row-label";

                const botCb = document.createElement("input");
                botCb.type = "checkbox";
                botCb.addEventListener("change", () => this.setBotEnabled(bot.botId, botCb.checked));
                this.botCheckboxes.set(bot.botId, botCb);

                const botNameSpan = document.createElement("span");
                botNameSpan.className = "debug-bot-name";
                botNameSpan.textContent = bot.name;

                botLabel.append(botCb, botNameSpan);

                if (bot.botClass) {
                    const clsSpan = document.createElement("span");
                    clsSpan.className = "debug-bot-class";
                    clsSpan.textContent = SHORT_CLASS_NAMES[bot.botClass];
                    botLabel.append(clsSpan);
                }

                const botOnlyBtn = document.createElement("button");
                botOnlyBtn.type = "button";
                botOnlyBtn.className = "debug-only-btn";
                botOnlyBtn.textContent = "Only";
                botOnlyBtn.title = `Show only ${bot.name}'s debug draws`;
                botOnlyBtn.addEventListener("click", () => this.soloBot(bot.botId));

                botRow.append(botLabel, botOnlyBtn);
                botsContainer.append(botRow);
            }

            teamBlock.append(botsContainer);
            list.append(teamBlock);
        }

        panel.append(list);
        this.panelEl.append(panel);
        this.panelEl.style.display = "none";
    }

    public getBotClass(botId: number | undefined): BotClass | undefined {
        if (botId === undefined) return undefined;
        return this.botClassById.get(botId);
    }

    public isEnabled(): boolean {
        return this.enabled;
    }

    public isBotVisible(botId: number): boolean {
        return this.enabled && this.enabledBots.has(botId);
    }

    public onChange(listener: () => void): void {
        this.listeners.push(listener);
    }

    public togglePanel(): void {
        this.setPanelOpen(!this.panelOpen);
    }

    public setPanelOpen(open: boolean): void {
        this.panelOpen = open;
        this.panelEl.style.display = open ? "block" : "none";
        this.menuBtn.classList.toggle("active", open);
    }

    public toggleMaster(): void {
        this.enabled = !this.enabled;
        if (this.enabled && this.enabledBots.size === 0) {
            for (const id of this.allBotIds) {
                this.enabledBots.add(id);
            }
        }
        this.onFilterChanged();
    }

    public setAll(on: boolean): void {
        if (on) {
            this.enabled = true;
            for (const id of this.allBotIds) {
                this.enabledBots.add(id);
            }
        } else {
            this.enabledBots.clear();
        }
        this.onFilterChanged();
    }

    public toggleTeam(playerId: number): void {
        const team = this.teams.find((t) => t.playerId === playerId);
        if (!team) return;

        if (!this.enabled) {
            this.enabled = true;
            this.enabledBots.clear();
            for (const b of team.bots) {
                this.enabledBots.add(b.botId);
            }
            this.onFilterChanged();
            return;
        }

        const allOn = team.bots.every((b) => this.enabledBots.has(b.botId));
        if (allOn) {
            for (const b of team.bots) {
                this.enabledBots.delete(b.botId);
            }
        } else {
            for (const b of team.bots) {
                this.enabledBots.add(b.botId);
            }
        }
        this.onFilterChanged();
    }

    public soloTeam(playerId: number): void {
        const team = this.teams.find((t) => t.playerId === playerId);
        if (!team) return;

        this.enabled = true;
        this.enabledBots.clear();
        for (const b of team.bots) {
            this.enabledBots.add(b.botId);
        }
        this.onFilterChanged();
    }

    public setBotEnabled(botId: number, on: boolean): void {
        if (on) {
            if (!this.enabled) {
                this.enabled = true;
                this.enabledBots.clear();
            }
            this.enabledBots.add(botId);
        } else {
            this.enabledBots.delete(botId);
        }
        this.onFilterChanged();
    }

    public toggleBot(botId: number): void {
        this.setBotEnabled(botId, !this.isBotVisible(botId));
    }

    public soloBot(botId: number): void {
        this.enabled = true;
        this.enabledBots.clear();
        this.enabledBots.add(botId);
        this.onFilterChanged();
    }

    public renderTurn(items: DebugDrawData[] | null | undefined): void {
        this.rawTurnItems = items;
        this.refreshRender();
    }

    public clear(): void {
        this.rawTurnItems = null;
        this.refreshRender();
    }

    private onFilterChanged(): void {
        this.syncUI();
        this.refreshRender();
        for (const listener of this.listeners) {
            listener();
        }
    }

    private refreshRender(): void {
        const items = this.rawTurnItems;
        this.visibleItems = [];

        if (this.enabled && items && items.length > 0 && this.enabledBots.size > 0) {
            for (let i = 0; i < items.length; i++) {
                const item = items[i];
                if (this.enabledBots.has(item.bot)) {
                    this.visibleItems.push(item);
                }
            }
        }

        const hasVisible = this.visibleItems.length > 0;
        if (this.hadVisibleItems || hasVisible) {
            this.hadVisibleItems = hasVisible;
            this.layer.batchDraw();
        }
    }

    private syncUI(): void {
        const total = this.allBotIds.length;
        const activeCount = this.enabled ? this.enabledBots.size : 0;

        if (this.masterCheckbox) {
            this.masterCheckbox.checked = activeCount > 0;
            this.masterCheckbox.indeterminate = activeCount > 0 && activeCount < total;
        }

        for (const team of this.teams) {
            let checkedCount = 0;
            for (const bot of team.bots) {
                const isOn = this.enabled && this.enabledBots.has(bot.botId);
                if (isOn) checkedCount++;
                const botCb = this.botCheckboxes.get(bot.botId);
                if (botCb) botCb.checked = isOn;
            }
            const teamCb = this.teamCheckboxes.get(team.playerId);
            if (teamCb) {
                teamCb.checked = checkedCount > 0 && checkedCount === team.bots.length;
                teamCb.indeterminate = checkedCount > 0 && checkedCount < team.bots.length;
            }
        }

        this.menuBtn.classList.toggle("debug-off", activeCount === 0);
        this.menuBtn.classList.toggle("debug-filtered", activeCount > 0 && activeCount < total);

        if (activeCount === 0) {
            this.menuLabelEl.textContent = "Debug: Off";
        } else if (activeCount < total) {
            this.menuLabelEl.textContent = `Debug (${activeCount}/${total})`;
        } else {
            this.menuLabelEl.textContent = "Debug";
        }
    }
}
