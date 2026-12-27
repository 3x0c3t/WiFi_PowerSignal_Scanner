#pragma once

const char HTML_PAGE[] PROGMEM = R"HTML(
<!DOCTYPE html>
<html lang="en">
<head>
<meta charset="UTF-8">
<meta name="viewport" content="width=device-width, initial-scale=1">
<meta name="theme-color" content="#111827">
<title>3X0C3T WiFi Signal Mapper</title>
<link rel="stylesheet" href="/style.css">
</head>

<body>

<header>
    <h1>3X0C3T</h1>
    <p>WiFi Power Signal Scanner</p>
    <span id="connection">Connecting...</span>
</header>

<main>

<section class="card">

    <h2>Signal Monitor</h2>

    <div class="signal">
        <span id="rssi">--</span>
        <small>dBm</small>
    </div>

    <div id="quality">Waiting for measurement</div>

    <div class="progress">
        <div id="signalbar"></div>
    </div>

    <p id="network">No network selected</p>

</section>

<section class="card">

    <h2>Scanner</h2>

    <button onclick="scanNetworks()">SCAN NETWORKS</button>

    <select id="networks">
        <option value="">Select WiFi network</option>
    </select>

    <button onclick="singleScan()">SCAN ONCE</button>

    <button id="start" onclick="startScan()">START CONTINUOUS</button>

    <button class="danger" onclick="stopScan()">STOP</button>

    <label>Interval (seconds)</label>

    <input type="number" id="interval" min="1" max="60" value="3">

</section>

<section class="card">

    <h2>Location</h2>

    <select id="rooms"></select>

    <input id="newroom" type="text" placeholder="New room name">

    <button onclick="addRoom()">ADD ROOM</button>

</section>

<section class="card">

    <h2>Statistics</h2>

    <div class="stats">
        <div>
            <strong id="count">0</strong>
            <small>Measurements</small>
        </div>

        <div>
            <strong id="average">--</strong>
            <small>Average RSSI</small>
        </div>
    </div>

    <button onclick="downloadCSV()">DOWNLOAD CSV</button>

    <button class="danger" onclick="clearMeasurements()">CLEAR RESULTS</button>

</section>

<section class="card">

    <h2>Measurement History</h2>

    <div class="table-wrapper">
        <table>
            <thead>
                <tr>
                    <th>Room</th>
                    <th>Network</th>
                    <th>RSSI</th>
                    <th>Quality</th>
                </tr>
            </thead>

            <tbody id="history"></tbody>
        </table>
    </div>

</section>

</main>

<script src="/app.js"></script>

</body>
</html>
)HTML";
