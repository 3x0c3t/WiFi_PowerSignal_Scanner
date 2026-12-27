#pragma once

const char JS_SCRIPT[] PROGMEM = R"JS(

let running = false;

async function api(url, options = {}) {

    const response = await fetch(url, options);

    if (!response.ok) {
        throw new Error("HTTP " + response.status);
    }

    return response.json();
}

async function scanNetworks() {

    try {

        const data = await api("/api/networks");

        const select = document.getElementById("networks");

        select.innerHTML = "";

        data.forEach(network => {

            const option = document.createElement("option");

            option.value = network.bssid;

            option.textContent =
                network.ssid + " | " +
                network.rssi + " dBm | CH " +
                network.channel;

            select.appendChild(option);
        });

    } catch(e) {
        console.error(e);
    }
}

async function singleScan() {

    await api("/api/scan", {method:"POST"});

    refresh();
}

async function startScan() {

    const interval = document.getElementById("interval").value;

    await api("/api/start", {
        method:"POST",
        headers:{"Content-Type":"application/json"},
        body:JSON.stringify({interval:Number(interval)})
    });

    running = true;

    refresh();
}

async function stopScan() {

    await api("/api/stop", {method:"POST"});

    running = false;
}

async function addRoom() {

    const name = document.getElementById("newroom").value;

    if (!name.trim()) return;

    await api("/api/rooms", {
        method:"POST",
        headers:{"Content-Type":"application/json"},
        body:JSON.stringify({name:name})
    });

    document.getElementById("newroom").value = "";

    refreshRooms();
}

async function refreshRooms() {

    const data = await api("/api/rooms");

    const select = document.getElementById("rooms");

    select.innerHTML = "";

    data.forEach(room => {

        const option = document.createElement("option");

        option.value = room;
        option.textContent = room;

        select.appendChild(option);
    });
}

async function refresh() {

    try {

        const data = await api("/api/status");

        document.getElementById("rssi").textContent =
            data.rssi;

        document.getElementById("quality").textContent =
            data.status;

        document.getElementById("signalbar").style.width =
            data.quality + "%";

        document.getElementById("network").textContent =
            data.ssid || "No network selected";

        document.getElementById("count").textContent =
            data.count;

        document.getElementById("average").textContent =
            data.average + " dBm";

        document.getElementById("connection").textContent =
            data.running ? "SCANNING" : "READY";

        const history = await api("/api/history");

        const tbody = document.getElementById("history");

        tbody.innerHTML = "";

        history.slice().reverse().slice(0,30).forEach(m => {

            const tr = document.createElement("tr");

            [m.room,m.ssid,m.rssi + " dBm",m.quality + "%"]
                .forEach(value => {

                    const td = document.createElement("td");

                    td.textContent = value;

                    tr.appendChild(td);
                });

            tbody.appendChild(tr);
        });

    } catch(e) {

        document.getElementById("connection").textContent =
            "CONNECTION ERROR";
    }
}

function downloadCSV() {

    window.location.href = "/api/export";
}

async function clearMeasurements() {

    if (!confirm("Delete all measurements?")) return;

    await api("/api/clear",{method:"POST"});

    refresh();
}

setInterval(refresh,2000);

refreshRooms();
scanNetworks();
refresh();

)JS";
