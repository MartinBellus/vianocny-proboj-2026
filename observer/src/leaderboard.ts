import { Player } from "./observer";
import './leaderboard.css'
import { stringToColour } from "./bot";


export function leaderboard(players: Player[]) {
    const parent = document.querySelector<HTMLDivElement>('#leaderboard')!;
    parent.innerHTML = `
    <div class="leaderboard">
        <h1>Leaderboard</h1>
        ${players.sort((a, b) => a.score.final_score > b.score.final_score ? -1 : 1).map((player) => {
        return `
            <div class="player">
                <header>
                    <div class="player-name">
                        <div class="player-pill" style="background-color: ${stringToColour(player.name.split('_')[0])}"></div>
                        <p>${player.name}</p>
                    </div>
                    <p>${player.score.final_score}</p>
                </header>
                <div class="data">
                    <p>Kills: ${player.score.kills}</p>
                    <p>Captures: ${player.score.captures}</p>
                </div>
            </div>
            `
    }).join('')}
    </div>
    `
}