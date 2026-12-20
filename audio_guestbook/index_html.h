#pragma once

const char INDEX_HTML[] PROGMEM = R"rawliteral(
<!DOCTYPE html>
<html lang="de">
<head>
  <meta charset="UTF-8">
  <meta name="viewport" content="width=device-width, initial-scale=1.0">
  <title>Audio Guestbook W48</title>
  <style>
    :root {
      color-scheme: light;
      --bg: #f3f6f7; --surface: #fff; --ink: #203341; --muted: #647783;
      --line: #dce5e8; --accent: #12786b; --accent-soft: #e7f4f1;
      --danger: #a63b3b; --danger-soft: #fcecec;
    }
    * { box-sizing: border-box; }
    body { font: 14px/1.5 system-ui, -apple-system, BlinkMacSystemFont, "Segoe UI", sans-serif; background: var(--bg); color: var(--ink); margin: 0; }
    button, input { font: inherit; }
    button, summary { cursor: pointer; }
    a { color: inherit; }
    h1, h2, h3, p { margin: 0; }
    h1 { font-size: 22px; line-height: 1.15; letter-spacing: -.5px; }
    h1 span { color: var(--muted); font-weight: 500; font-size: 16px; }
    h2 { font-size: 17px; line-height: 1.3; letter-spacing: -.2px; }
    h3 { font-size: 14px; margin: 0 0 10px; }
    small, .muted, .hint { color: var(--muted); font-size: 12px; }
    .container { max-width: 880px; padding: 22px; margin: 0 auto; }
    .header { display: flex; justify-content: space-between; align-items: center; gap: 12px; margin-bottom: 20px; }
    .brand { display: flex; align-items: center; gap: 12px; min-width: 0; }
    .brand-mark { width: 44px; height: 44px; flex: none; display: grid; place-items: center; border-radius: 12px; background: var(--accent); color: #fff; font: 27px/1 Georgia, serif; }
    .subtitle { color: var(--muted); font-size: 12px; margin-top: 3px; }
    .online { color: var(--accent); font-weight: 650; font-size: 12px; white-space: nowrap; }
    .online::before { content: ""; display: inline-block; vertical-align: 1px; width: 7px; height: 7px; border-radius: 50%; background: var(--accent); margin-right: 6px; }
    .stats { display: grid; grid-template-columns: repeat(3, minmax(0, 1fr)); gap: 12px; margin-bottom: 16px; }
    .stat, .card { background: var(--surface); border: 1px solid var(--line); border-radius: 12px; min-width: 0; }
    .stat { display: flex; flex-direction: column; justify-content: space-between; gap: 5px; padding: 15px 16px; }
    .stat-label { text-transform: uppercase; letter-spacing: .55px; font-size: 10px; color: var(--muted); font-weight: 650; }
    .stat strong { font-size: 25px; letter-spacing: -.8px; line-height: 1.2; font-variant-numeric: tabular-nums; overflow-wrap: anywhere; }
    .stat .stat-text { font-size: 16px; letter-spacing: -.2px; }
    .progress-bar { height: 5px; background: #e8eeee; border-radius: 4px; overflow: hidden; }
    .progress-fill { height: 100%; background: var(--accent); width: %USAGE_PERCENT%%; }
    .layout { display: grid; grid-template-columns: minmax(0, 1fr); gap: 14px; }
    .card { padding: 17px; }
    .card-head { display: flex; justify-content: space-between; align-items: center; gap: 10px; flex-wrap: wrap; margin-bottom: 14px; }
    .card-head p { margin-top: 3px; }
    .btn { display: inline-flex; align-items: center; justify-content: center; gap: 5px; min-height: 36px; border: 1px solid var(--line); border-radius: 7px; background: #f6f8f9; color: var(--ink); padding: 7px 12px; font-size: 12px; font-weight: 650; text-decoration: none; text-align: center; }
    .btn:hover { background: #e9f0f1; }
    .btn-primary { background: var(--accent); border-color: var(--accent); color: #fff; }
    .btn-primary:hover { background: #0e6258; }
    .btn-danger { color: var(--danger); background: var(--danger-soft); border-color: #efcaca; }
    .btn-danger:hover { background: #f6dad9; }
    .btn-sm { min-height: 32px; padding: 5px 10px; }
    .btn[disabled] { opacity: .6; cursor: default; }
    .text-button { color: var(--muted); background: transparent; padding: 4px 0; border: 0; font-size: 12px; font-weight: 600; text-align: left; }
    .text-button:hover { text-decoration: underline; }
    .text-button.danger { color: var(--danger); }
    .recordings-scroll { max-height: 530px; overflow-y: auto; scrollbar-width: thin; }
    .record-row { display: grid; grid-template-columns: 36px minmax(0, 1fr) 48px auto; align-items: center; gap: 11px; border-top: 1px solid var(--line); padding: 10px 0; }
    .record-row:first-child { border-top: 0; }
    .record-row.active { background: var(--accent-soft); }
    .record-name { min-width: 0; }
    .record-name strong { display: block; font-size: 13px; font-weight: 650; overflow: hidden; text-overflow: ellipsis; white-space: nowrap; }
    .record-name small { display: block; margin-top: 2px; }
    .record-duration { font-variant-numeric: tabular-nums; color: var(--muted); font-size: 12px; white-space: nowrap; text-align: right; }
    .record-actions { display: flex; gap: 4px; }
    .icon-button { display: grid; place-items: center; border: 0; border-radius: 5px; width: 34px; height: 34px; color: var(--muted); background: transparent; font-size: 19px; text-decoration: none; }
    .icon-button:hover { background: #eef2f3; color: var(--ink); }
    .icon-button.delete:hover { background: var(--danger-soft); color: var(--danger); }
    .play-button { display: grid; place-items: center; width: 34px; height: 34px; border-radius: 50%; border: 1px solid #cfe5df; background: var(--accent-soft); color: var(--accent); font-size: 13px; padding: 0; }
    .play-button:hover { background: #d4eee7; }
    .player { padding: 10px 12px; margin-bottom: 10px; background: var(--accent-soft); border: 1px solid #cfe5df; border-radius: 8px; }
    .player-head { display: flex; align-items: center; justify-content: space-between; gap: 8px; font-size: 12px; font-weight: 650; }
    .player audio { width: 100%; height: 36px; margin-top: 7px; display: block; }
    [hidden] { display: none !important; }
    .card-foot { display: flex; justify-content: space-between; align-items: center; gap: 8px; flex-wrap: wrap; border-top: 1px solid var(--line); padding-top: 10px; margin-top: 7px; }
    .file-box { display: flex; align-items: center; gap: 10px; border-radius: 8px; border: 1px solid #dfece8; background: var(--accent-soft); padding: 12px; margin-bottom: 10px; }
    .file-mark { display: grid; place-items: center; width: 30px; height: 34px; flex: none; border: 1px solid #c4e0d9; border-radius: 5px; color: var(--accent); background: #fff; font-size: 20px; }
    .file-box strong { font-size: 13px; display: block; overflow-wrap: anywhere; }
    .file-box small { display: block; margin-top: 2px; }
    .greeting-grid { display: grid; grid-template-columns: minmax(0,1fr) minmax(0,1fr); gap: 18px; align-items: start; }
    .greeting-test { margin: 0; }
    .btn-restore { color: var(--accent); background: #fff; border-color: var(--accent); }
    .btn-restore:hover { background: var(--accent-soft); }
    .upload { display: grid; gap: 7px; }
    input[type=file] { max-width: 100%; font-size: 12px; }
    input[type=file]::file-selector-button { border: 1px solid var(--line); border-radius: 6px; padding: 6px 9px; background: #f6f8f9; color: var(--ink); margin-right: 7px; cursor: pointer; }
    .upload input { width: 100%; }
    .upload .btn { justify-self: start; }
    .greeting-foot { margin-top: 12px; padding-top: 12px; border-top: 1px solid var(--line); display:flex; flex-wrap:wrap; align-items:center; justify-content:space-between; gap:8px; }
    .settings { padding-top: 15px; padding-bottom: 5px; }
    .settings h2 { margin-bottom: 9px; }
    .accordion { border-bottom: 1px solid var(--line); }
    .accordion:last-child { border-bottom: 0; }
    .accordion summary { display: flex; list-style: none; align-items: center; gap: 10px; padding: 12px 0; font-weight: 650; font-size: 13px; }
    summary::-webkit-details-marker { display: none; }
    .accordion summary span { min-width: 0; flex: 1; }
    .accordion summary small { display: block; font-weight: 400; margin-top: 1px; }
    .accordion summary::after { content: "⌄"; font-size: 19px; line-height: 1; color: var(--muted); }
    .accordion[open] summary::after { content: "⌃"; }
    .accordion-body { padding: 5px 0 15px; }
    .accordion-body h3:not(:first-child) { margin-top: 15px; }
    .section-divider { border: 0; border-top: 1px solid var(--line); margin: 20px 0; }
    .form-group { margin-bottom: 13px; }
    label { display: block; font-size: 12px; font-weight: 600; margin-bottom: 4px; }
    input[type=text], input[type=password], input[type=number] { width: 100%; min-width: 0; background: #fbfcfc; border: 1px solid var(--line); border-radius: 6px; color: var(--ink); padding: 8px 9px; }
    input[type=range] { width: 100%; min-width: 0; accent-color: var(--accent); }
    input[type=checkbox] { accent-color: var(--accent); }
    .slider-box { display: flex; align-items: center; gap: 9px; margin: 9px 0 5px; }
    .slider-box span { min-width: 42px; text-align: right; font-size: 13px; font-weight: 650; }
    .save-status { min-height: 1.3em; margin-top: 5px; color: var(--accent); font-size: 12px; }
    .grid-2 { display: grid; grid-template-columns: repeat(2, minmax(0, 1fr)); gap: 10px; }
    .switch-label { display: flex; align-items: center; gap: 8px; }
    .code-list { display: grid; gap: 6px; margin: 12px 0; }
    .code-row { display: grid; grid-template-columns: minmax(0, 1fr) 72px; align-items: center; gap: 8px; padding-bottom: 7px; border-bottom: 1px solid var(--line); }
    .code-row label { margin: 0; }
    .code-row input { text-align: center; font-weight: 650; }
    .code-row small { display: block; }
    .badge { display: inline-block; font-size: 10px; padding: 2px 6px; border-radius: 5px; color: var(--accent); background: var(--accent-soft); font-weight: 600; }
    .note { background: #f4f7f8; padding: 9px; border-radius: 6px; color: var(--muted); font-size: 11px; margin-bottom: 10px; }
    .egg-upload { display: grid; gap: 8px; padding: 10px 0; border-top: 1px solid var(--line); }
    .egg-upload strong { font-size: 13px; }
    .empty-state { color: var(--muted); text-align: center; padding: 26px 8px; }
    :focus-visible { outline: 2px solid var(--accent); outline-offset: 3px; }
    @media (max-width: 720px) {
      .container { padding: 13px; }
      .greeting-grid { grid-template-columns: 1fr; gap: 12px; }
      .stats { gap: 7px; }
      .stat { padding: 10px; }
      .stat strong { font-size: 19px; }
      .stat .stat-text { font-size: 13px; }
      h1 { font-size: 19px; }
      h1 span { display: block; font-size: 12px; margin-top: 2px; }
      .brand-mark { width: 40px; height: 40px; }
      .card { padding: 13px; }
      .recordings-scroll { max-height: 440px; }
      .record-row { gap: 7px; grid-template-columns: 36px minmax(0, 1fr) 42px auto; }
    }
  </style>
</head>
<body>
<div class="container">
  <header class="header">
    <div class="brand">
      <span class="brand-mark" aria-hidden="true">☎</span>
      <div><h1>W48 <span>Audio Guestbook</span></h1><p class="subtitle">Event-Verwaltung</p></div>
    </div>
    <span class="online">Verbunden</span>
  </header>

  <div class="stats">
    <div class="stat">
      <span class="stat-label">Nachrichten</span>
      <strong id="recCount">%REC_COUNT%</strong>
      <small>gespeichert</small>
    </div>
    <div class="stat" title="%FREE_SPACE% frei von %TOTAL_SPACE%">
      <span class="stat-label">Speicher frei</span>
      <strong>%FREE_SPACE%</strong>
      <div class="progress-bar" role="progressbar" aria-valuenow="%USAGE_PERCENT%" aria-valuemin="0" aria-valuemax="100"><div class="progress-fill"></div></div>
      <small>%STORAGE_TYPE% &middot; %REMAINING_TIME%</small>
    </div>
    <div class="stat">
      <span class="stat-label">Begrüßung</span>
      <strong class="stat-text">%GREETING_STATUS%</strong>
      <small>Audio am Hörer</small>
    </div>
  </div>

  <div class="layout">
    <section class="card">
      <div class="card-head"><h2>Begrüßungsansage</h2><span class="badge">Aktiv</span></div>
      <div class="greeting-grid">
        <div>
          <div class="file-box">
            <span class="file-mark" aria-hidden="true">♪</span>
            <div><strong>%GREETING_STATUS%</strong><small>Wiedergabe am Hörer</small></div>
          </div>
          <button type="button" class="btn greeting-test" onclick="playTest()">▶ Am Hörer testen</button>
        </div>
        <form class="upload" id="greetingUpload" action="/upload_greeting" method="POST" enctype="multipart/form-data">
          <label for="greetingFile">Neue Ansage (WAV oder Opus)</label>
          <input type="file" id="greetingFile" accept=".wav,.opus,.ogg,audio/ogg,audio/opus,audio/wav" required>
          <button type="submit" class="btn">Ansage hochladen</button>
        </form>
      </div>
      <div class="greeting-foot">
        <form id="greetingReset" action="/reset_audio" method="POST" onsubmit="return confirm('Eigene Ansage löschen und die Standardansage wiederherstellen? Die Gästenachrichten bleiben erhalten.')">
          <input type="hidden" name="type" value="greeting">
          <button type="submit" class="btn btn-restore">↺ Standardansage wiederherstellen</button>
        </form>
        <p id="greetingInfo" class="muted" role="status">Die Umwandlung erfolgt lokal im Browser.</p>
      </div>
    </section>

    <main class="card">
      <div class="card-head">
        <div><h2>Nachrichten</h2><p class="muted">Aufnahmen vom Gästetelefon</p></div>
        <a id="zipDownload" href="/download_all" class="btn btn-primary">↓ Alle als ZIP</a>
      </div>
      <div class="player" id="playerPanel" hidden>
        <div class="player-head"><span id="playerName"></span><button type="button" class="text-button" id="closePlayer">Schließen ×</button></div>
        <audio id="recordPlayer" controls preload="none"></audio>
        <small id="playerStatus" role="status"></small>
      </div>
      <div id="recordingsList" class="recordings-scroll">%RECORDINGS_TABLE%</div>
      <div class="card-foot">
        <span class="muted">WAV &middot; 16 kHz PCM</span>
        <button type="button" class="text-button danger" onclick="clearAll()">Event zurücksetzen</button>
      </div>
    </main>

    <section class="card settings">
      <h2>Einstellungen</h2>
      <details class="accordion" id="audioSettings">
        <summary><span>Audioeinstellungen<small>Hörer &amp; Mikrofon</small></span></summary>
        <div class="accordion-body">
          <label for="volRange">Hörer-Lautstärke</label>
          <div class="slider-box">
            <input type="range" id="volRange" min="10" max="100" value="%VOLUME%" oninput="updateVolLabel(this.value)" onchange="saveVolume(this.value)">
            <span id="volVal">%VOLUME% %</span>
          </div>
          <small>Bei aufgelegtem Hörer einstellen.</small>
          <div class="save-status" id="volStatus" role="status"></div>
          <label for="micRange">Mikrofon-Verstärkung</label>
          <div class="slider-box">
            <input type="range" id="micRange" min="2" max="25" value="%MIC_GAIN%" oninput="updateMicLabel(this.value)" onchange="saveMicGain(this.value)">
            <span id="micVal">%MIC_GAIN% x</span>
          </div>
          <small>Niedriger = weniger Hintergrundrauschen.</small>
        </div>
      </details>

      <details class="accordion" id="specialSettings">
        <summary><span>Sonderfunktionen &amp; Event<small>Bimmeln, Codes, Aufnahmedauer</small></span></summary>
        <div class="accordion-body">
          <h3>Aufnahmedauer &amp; Zufallsbimmeln</h3>
          <form action="/save_event_options" method="POST">
            <div class="grid-2">
              <div class="form-group"><label for="min_sec">Min. Dauer (Sek.)</label><input id="min_sec" type="number" name="min_sec" value="%MIN_SEC%" min="1" max="10"><small>Kürzere Aufnahmen verwerfen.</small></div>
              <div class="form-group"><label for="max_sec">Max. Dauer (Sek.)</label><input id="max_sec" type="number" name="max_sec" value="%MAX_SEC%" min="30" max="600"><small>Endet mit Besetztzeichen.</small></div>
            </div>
            <div class="form-group">
              <label class="switch-label"><input type="checkbox" name="ring_active" value="1" %RING_CHECKED%> Zufallsbimmeln aktivieren</label>
              <small>Auch über Code %CODE_RING% schaltbar.</small>
            </div>
            <div class="form-group"><label for="ring_interval">Klingeln alle (Minuten)</label><input id="ring_interval" type="number" name="ring_interval" value="%RING_INTERVAL%" min="5" max="120"></div>
            <button type="submit" class="btn">Optionen speichern</button>
          </form>
          <hr class="section-divider">
          <h3>Wählscheiben-Codes</h3>
          <p class="note">Nur 1, 5 und 9 verwenden. Die letzte Nachricht wird mit dem weißen Knopf abgespielt.</p>
          <form action="/save_codes" method="POST">
            <div class="code-list">
              <div class="code-row"><label for="code_e1">Witz anhören<small>%EASTER1_STATUS%</small></label><input id="code_e1" type="text" name="code_e1" value="%CODE_E1%" pattern="[159]+" maxlength="6" required inputmode="numeric"></div>
              <div class="code-row"><label for="code_e2">Ständchen anhören<small>%EASTER7_STATUS%</small></label><input id="code_e2" type="text" name="code_e2" value="%CODE_E2%" pattern="[159]+" maxlength="6" required inputmode="numeric"></div>
              <div class="code-row"><label for="code_admin">Neue Ansage aufsprechen</label><input id="code_admin" type="text" name="code_admin" value="%CODE_ADMIN%" pattern="[159]+" maxlength="6" required inputmode="numeric"></div>
              <div class="code-row"><label for="code_rec_e1">Witz neu aufnehmen</label><input id="code_rec_e1" type="text" name="code_rec_e1" value="%CODE_REC_E1%" pattern="[159]+" maxlength="6" required inputmode="numeric"></div>
              <div class="code-row"><label for="code_rec_e2">Ständchen neu aufnehmen</label><input id="code_rec_e2" type="text" name="code_rec_e2" value="%CODE_REC_E2%" pattern="[159]+" maxlength="6" required inputmode="numeric"></div>
              <div class="code-row"><label for="code_ring">Zufallsbimmeln umschalten</label><input id="code_ring" type="text" name="code_ring" value="%CODE_RING%" pattern="[159]+" maxlength="6" required inputmode="numeric"></div>
            </div>
            <button type="submit" class="btn">Codes speichern</button>
          </form>
          <hr class="section-divider">
          <h3>Easter Eggs</h3>
          <div class="egg-upload">
            <strong>Witz</strong>
            <button type="button" class="btn btn-sm" onclick="playTestAudio('e1')">▶ Am Hörer testen</button>
            <form class="upload" action="/upload_easter1" method="POST" enctype="multipart/form-data">
              <input type="file" name="e1" accept=".wav" aria-label="Witz als WAV" required><button type="submit" class="btn btn-sm">Upload</button>
            </form>
            <form action="/reset_audio" method="POST" onsubmit="return confirm('Witz wirklich auf Standard zurücksetzen?')">
              <input type="hidden" name="type" value="easter1"><button type="submit" class="text-button">Standard wiederherstellen</button>
            </form>
          </div>
          <div class="egg-upload">
            <strong>Ständchen</strong>
            <button type="button" class="btn btn-sm" onclick="playTestAudio('e2')">▶ Am Hörer testen</button>
            <form class="upload" action="/upload_easter7" method="POST" enctype="multipart/form-data">
              <input type="file" name="e7" accept=".wav" aria-label="Ständchen als WAV" required><button type="submit" class="btn btn-sm">Upload</button>
            </form>
            <form action="/reset_audio" method="POST" onsubmit="return confirm('Ständchen wirklich auf Standard zurücksetzen?')">
              <input type="hidden" name="type" value="easter7"><button type="submit" class="text-button">Standard wiederherstellen</button>
            </form>
          </div>
        </div>
      </details>

      <details class="accordion" id="networkSettings">
        <summary><span>WLAN &amp; Server<small>Netzwerk-Konfiguration</small></span></summary>
        <div class="accordion-body">
          <form action="/save_settings" method="POST">
            <div class="form-group"><label for="ssid">Heim-WLAN (SSID)</label><input id="ssid" type="text" name="ssid" value="%SSID%"></div>
            <div class="form-group"><label for="pass">WLAN Passwort</label><input id="pass" type="password" name="pass" value="%PASS%"></div>
            <div class="form-group"><label for="webhook">Foto4box API / Webhook URL (optional)</label><input id="webhook" type="text" name="webhook" value="%WEBHOOK%" placeholder="https://api.foto4box.de/upload/..."></div>
            <button type="submit" class="btn">Speichern &amp; Verbinden</button>
          </form>
        </div>
      </details>
    </section>
  </div>
</div>

<script>
const recordList = document.getElementById('recordingsList');
const recordPlayer = document.getElementById('recordPlayer');
const playerPanel = document.getElementById('playerPanel');
const playerStatus = document.getElementById('playerStatus');
let activeRow = null;

// Sort in the browser, without another directory scan or request on the ESP.
Array.from(recordList.querySelectorAll('.record-row'))
  .sort((a,b) => b.dataset.file.localeCompare(a.dataset.file, undefined, {numeric:true}))
  .forEach(row => recordList.appendChild(row));

function updatePlayButton() {
  if (!activeRow) return;
  const button = activeRow.querySelector('.play-button');
  const playing = !recordPlayer.paused && !recordPlayer.ended;
  button.textContent = playing ? 'Ⅱ' : '▶';
  button.setAttribute('aria-label', playing ? 'Pausieren' : 'Anhören');
}
function stopPreview() {
  recordPlayer.pause();
  recordPlayer.removeAttribute('src');
  recordPlayer.load();
  if (activeRow) {
    activeRow.classList.remove('active');
    activeRow.querySelector('.play-button').textContent = '▶';
    activeRow.querySelector('.play-button').setAttribute('aria-label','Anhören');
  }
  activeRow = null;
  playerStatus.textContent = '';
  playerPanel.hidden = true;
}
function playRecording(row) {
  if (activeRow === row && !recordPlayer.paused) {
    recordPlayer.pause();
    return;
  }
  if (activeRow !== row) {
    stopPreview();
    activeRow = row;
    row.classList.add('active');
    document.getElementById('playerName').textContent = row.dataset.file;
    playerPanel.hidden = false;
    recordPlayer.src = '/download?file=' + encodeURIComponent(row.dataset.file);
  }
  playerStatus.textContent = '';
  recordPlayer.play().catch(() => {
    if (activeRow === row) {
      playerStatus.textContent = 'Wiedergabe nicht möglich. Hörer bitte aufgelegt lassen.';
      updatePlayButton();
    }
  });
}
recordList.addEventListener('click', event => {
  const action = event.target.closest('[data-action]');
  const row = action && action.closest('.record-row');
  if (!row) return;
  if (action.dataset.action === 'play') playRecording(row);
  if (action.dataset.action === 'delete') deleteFile(row.dataset.file);
  if (action.dataset.action === 'download') stopPreview();
});
['play','pause','ended'].forEach(event => recordPlayer.addEventListener(event, updatePlayButton));
recordPlayer.addEventListener('error', () => {
  if (activeRow) playerStatus.textContent = 'Datei konnte nicht geladen werden.';
  updatePlayButton();
});
document.getElementById('closePlayer').addEventListener('click', stopPreview);
document.getElementById('zipDownload').addEventListener('click', stopPreview);

async function greetingWav(file) {
  // Decode, downmix and resample locally, even on the phone's offline Wi-Fi.
  const rate = 16000;
  const decoder = new OfflineAudioContext(1, 1, rate);
  const decoded = await decoder.decodeAudioData(await file.arrayBuffer());
  const mixer = new OfflineAudioContext(1, decoded.length, rate);
  const source = mixer.createBufferSource();
  source.buffer = decoded;
  source.connect(mixer.destination);
  source.start();
  const samples = (await mixer.startRendering()).getChannelData(0);
  // The firmware starts playback at byte 44. Do not include metadata chunks.
  const data = new DataView(new ArrayBuffer(44 + samples.length * 2));
  function tag(offset, text) {
    for (let i = 0; i < text.length; i++) data.setUint8(offset + i, text.charCodeAt(i));
  }
  tag(0, 'RIFF');
  data.setUint32(4, data.byteLength - 8, true);
  tag(8, 'WAVEfmt ');
  data.setUint32(16, 16, true);
  data.setUint16(20, 1, true);
  data.setUint16(22, 1, true);
  data.setUint32(24, rate, true);
  data.setUint32(28, rate * 2, true);
  data.setUint16(32, 2, true);
  data.setUint16(34, 16, true);
  tag(36, 'data');
  data.setUint32(40, samples.length * 2, true);
  samples.forEach((v, i) => {
    const x = Math.max(-1, Math.min(1, v));
    data.setInt16(44 + 2 * i, Math.round(x * (x < 0 ? 32768 : 32767)), true);
  });
  return new Blob([data], {type:'audio/wav'});
}

document.getElementById('greetingUpload').onsubmit = async function(event) {
  event.preventDefault();
  stopPreview();
  const input = document.getElementById('greetingFile');
  const info = document.getElementById('greetingInfo');
  const file = input.files[0];
  if (!file || input.disabled) return;
  const controls = document.querySelectorAll('#greetingUpload button, #greetingReset button, #greetingFile');
  controls.forEach(el => el.disabled = true);
  let sending = false;
  try {
    info.textContent = 'Ansage wird umgewandelt …';
    const wav = await greetingWav(file);
    const body = new FormData();
    body.append('greeting', wav, 'greeting.wav');
    sending = true;
    info.textContent = 'Ansage wird hochgeladen. Hörer bitte aufgelegt lassen.';
    const response = await fetch(this.action, {method:'POST', body});
    if (!response.ok) throw new Error();
    location.reload();
  } catch (error) {
    info.textContent = sending ? 'Upload fehlgeschlagen. Verbindung und Speicher prüfen.'
      : 'Datei konnte nicht gelesen werden. Bitte Chrome oder eine WAV-Datei verwenden.';
  } finally {
    controls.forEach(el => el.disabled = false);
  }
};
const volRange = document.getElementById('volRange');
let confirmedVolume = volRange.value;
function updateVolLabel(val) {
  document.getElementById('volVal').innerText = val + ' %';
  document.getElementById('volStatus').textContent = 'Noch nicht gespeichert';
}
async function saveVolume(val) {
  const status = document.getElementById('volStatus');
  volRange.disabled = true;
  status.textContent = 'Wird gespeichert …';
  try {
    const response = await fetch('/set_volume?vol=' + encodeURIComponent(val), {
      method: 'POST', cache: 'no-store', signal: AbortSignal.timeout(10000)
    });
    if (!response.ok) throw new Error('Speichern fehlgeschlagen');
    const saved = (await response.text()).trim();
    if (!/^\d+$/.test(saved) || Number(saved) < 10 || Number(saved) > 100) throw new Error('Ungültige Antwort');
    confirmedVolume = saved;
    volRange.value = saved;
    document.getElementById('volVal').textContent = saved + ' %';
    status.textContent = 'Am Telefon gespeichert';
  } catch (error) {
    volRange.value = confirmedVolume;
    document.getElementById('volVal').textContent = confirmedVolume + ' %';
    status.textContent = 'Speichern nicht bestätigt. Hörer auflegen und erneut versuchen.';
  } finally {
    volRange.disabled = false;
  }
}
function updateMicLabel(val) {
  document.getElementById('micVal').innerText = val + ' x';
}
function saveMicGain(val) {
  fetch('/set_mic_gain?gain=' + val);
}
function playTest() {
  stopPreview();
  fetch('/play_test');
}
function playTestAudio(target) {
  stopPreview();
  fetch('/play_test?target=' + target);
}
function clearAll() {
  if (confirm("Wirklich ALLE Aufnahmen unwiderruflich loeschen fuer die naechste Feier?")) {
    stopPreview();
    fetch('/clear_all', {method: 'POST'}).then(() => location.reload());
  }
}
function deleteFile(name) {
  if (confirm("Datei " + name + " loeschen?")) {
    stopPreview();
    fetch('/delete_file?file=' + encodeURIComponent(name), {method: 'POST'}).then(() => location.reload());
  }
}
</script>
</body>
</html>
)rawliteral";
