
const $ = id => document.getElementById(id);

let connected = false;
let busy = false;
let polling = false;
let dragging = false;
let state = null;

const powerHistory = [];
const MAX_POINTS = 60;

// Mettre 1 si house.current est deja en mA.
const CURRENT_FACTOR = 1000;


// ========================================
// COMMUNICATION HTTP
// ========================================

async function request(path, options = {}) {

    const response = await fetch(path, {
        ...options,
        cache: "no-store",
        signal: AbortSignal.timeout(3000)
    });

    if (!response.ok) {
        throw new Error(await response.text());
    }

    return response;
}

async function refreshState() {

    if (busy || polling) return;

    polling = true;

    try {
        const response = await request("/api/state");
        state = await response.json();

        connected = true;

        renderState(state);
        updateConnection(true);

        if (Number.isFinite(state.power)) {

            powerHistory.push(state.power);

            if (powerHistory.length > MAX_POINTS) {
                powerHistory.shift();
            }

            drawChart();
        }

        $("last-update").textContent =
            "Dernière mise à jour : " +
            new Date().toLocaleTimeString("fr-FR");

    } catch (error) {

        connected = false;
        updateConnection(false);

    } finally {
        polling = false;
        updateControls();
    }
}

async function sendCommand(path, data) {

    if (busy || !connected) return;

    busy = true;
    updateControls();

    $("message").textContent = "";

    try {

        await request(path, {
            method: "POST",
            headers: {
                "Content-Type":
                    "application/x-www-form-urlencoded"
            },
            body: new URLSearchParams(data)
        });

    } catch (error) {

        $("message").textContent =
            "Commande refusée : " + error.message;

    } finally {

        busy = false;

        // Attendre la fin d'une lecture deja en cours.
        while (polling) {
            await new Promise(r => setTimeout(r, 50));
        }

        await refreshState();
    }
}


// ========================================
// COMMANDES
// ========================================

function setMode(mode) {
    return sendCommand("/api/mode", { mode });
}

function setLight(enabled) {
    return sendCommand("/api/light", {
        value: enabled ? "1" : "0"
    });
}

function setShutter(position) {
    dragging = false;
    return sendCommand("/api/shutter", {
        value: position
    });
}

function previewShutter(position) {
    dragging = true;

    $("shutter-value").textContent = position + "%";
    $("blind").style.height = (100 - position) + "%";
}


// ========================================
// INTERFACE GRAPHIQUE
// ========================================

function format(value, decimals) {
    return Number.isFinite(value)
        ? value.toFixed(decimals)
        : "--";
}

function renderState(s) {

    $("lux").textContent = format(s.lux, 0);
    $("voltage").textContent = format(s.voltage, 2);
    $("current").textContent =
        format(s.current * CURRENT_FACTOR, 0);

    $("power").textContent = format(s.power, 2);

    const automatic = s.mode === "auto";

    $("auto").classList.toggle("active", automatic);
    $("manual").classList.toggle("active", !automatic);

    $("mode-description").textContent = automatic
        ? "La maison fonctionne automatiquement."
        : "Contrôle manuel des équipements.";

    $("light").checked = Boolean(s.light);

    $("light-status").textContent =
        s.light ? "Allumé" : "Éteint";

    $("light-card").classList.toggle(
        "active", Boolean(s.light)
    );

    if (!dragging) {

        $("shutter").value = s.shutter;

        $("shutter-value").textContent =
            s.shutter + "%";

        $("blind").style.height =
            (100 - s.shutter) + "%";
    }
}

function updateControls() {

    const disabled = !connected || busy;
    const manual = state?.mode === "manual";

    $("auto").disabled = disabled;
    $("manual").disabled = disabled;

    $("light").disabled = disabled || !manual;
    $("shutter").disabled = disabled || !manual;
}

function updateConnection(online) {

    $("status-dot").className =
        "dot " + (online ? "online" : "offline");

    $("status").textContent = online
        ? "ESP32 connecté"
        : "ESP32 hors ligne";
}


// ========================================
// GRAPHIQUE SANS BIBLIOTHEQUE EXTERNE
// ========================================

function drawChart() {

    const canvas = $("power-chart");
    const ctx = canvas.getContext("2d");

    const width = canvas.clientWidth;
    const height = canvas.clientHeight;
    const ratio = window.devicePixelRatio || 1;

    if (!width || !height) return;

    canvas.width = width * ratio;
    canvas.height = height * ratio;

    ctx.scale(ratio, ratio);

    const left = 42;
    const top = 12;
    const bottom = height - 20;

    const max = Math.max(0.1, ...powerHistory);
    const min = Math.min(0, ...powerHistory);
    const range = max - min;

    ctx.font = "10px sans-serif";
    ctx.lineWidth = 1;

    for (let i = 0; i <= 4; i++) {

        const y = top + (bottom - top) * i / 4;

        ctx.strokeStyle = "#344153";
        ctx.beginPath();
        ctx.moveTo(left, y);
        ctx.lineTo(width, y);
        ctx.stroke();

        ctx.fillStyle = "#94a3b8";

        ctx.fillText(
            (max - range * i / 4).toFixed(2) + "W",
            0, y + 3
        );
    }

    if (powerHistory.length < 2) return;

    const points = powerHistory.map((value, i) => ({
        x: left + i * (width - left - 4)
            / (MAX_POINTS - 1),

        y: bottom - (value - min) / range
            * (bottom - top)
    }));

    ctx.beginPath();

    points.forEach((p, i) => {
        if (i === 0) ctx.moveTo(p.x, p.y);
        else ctx.lineTo(p.x, p.y);
    });

    ctx.strokeStyle = "#7ab5ff";
    ctx.lineWidth = 2.5;
    ctx.lineJoin = "round";
    ctx.stroke();

    ctx.lineTo(points.at(-1).x, bottom);
    ctx.lineTo(points[0].x, bottom);
    ctx.closePath();

    const gradient = ctx.createLinearGradient(
        0, top, 0, bottom
    );

    gradient.addColorStop(0, "rgba(122,181,255,0.3)");
    gradient.addColorStop(1, "rgba(122,181,255,0)");

    ctx.fillStyle = gradient;
    ctx.fill();
}


// ========================================
// DEMARRAGE
// ========================================

updateControls();
refreshState();

setInterval(refreshState, 1000);

window.addEventListener("resize", drawChart);

$("shutter").addEventListener("pointercancel", () => {
    dragging = false;
    if (state) renderState(state);
});
