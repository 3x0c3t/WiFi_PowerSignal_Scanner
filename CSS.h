#pragma once

const char CSS_STYLE[] PROGMEM = R"CSS(

* {
    box-sizing: border-box;
}

body {
    margin: 0;
    background: #111827;
    color: #f9fafb;
    font-family: Arial, sans-serif;
}

header {
    background: #1f2937;
    padding: 20px;
    text-align: center;
    border-bottom: 2px solid #374151;
}

header h1 {
    margin: 0;
    font-size: 25px;
    letter-spacing: 3px;
}

header p {
    color: #9ca3af;
}

#connection {
    color: #34d399;
    font-size: 13px;
}

main {
    width: 100%;
    max-width: 900px;
    margin: auto;
    padding: 12px;
}

.card {
    background: #1f2937;
    padding: 20px;
    border-radius: 12px;
    margin-bottom: 15px;
}

.card h2 {
    font-size: 18px;
    margin-top: 0;
}

.signal {
    text-align: center;
    font-size: 55px;
    font-weight: bold;
    margin: 20px;
}

.signal small {
    font-size: 17px;
}

#quality {
    text-align: center;
    margin-bottom: 12px;
    color: #34d399;
}

.progress {
    height: 12px;
    background: #374151;
    border-radius: 10px;
    overflow: hidden;
}

#signalbar {
    height: 100%;
    width: 0%;
    background: #34d399;
    transition: width .3s;
}

button, input, select {
    width: 100%;
    padding: 15px;
    margin: 7px 0;
    border: 0;
    border-radius: 8px;
    font-size: 15px;
}

button {
    background: #2563eb;
    color: white;
    font-weight: bold;
    cursor: pointer;
}

button:active {
    opacity: .7;
}

.danger {
    background: #dc2626;
}

input, select {
    background: #374151;
    color: white;
}

.stats {
    display: flex;
    justify-content: space-around;
    text-align: center;
    padding: 15px;
}

.stats strong {
    display: block;
    font-size: 25px;
}

.stats small {
    color: #9ca3af;
}

.table-wrapper {
    overflow-x: auto;
}

table {
    width: 100%;
    border-collapse: collapse;
    font-size: 13px;
}

td, th {
    padding: 12px 7px;
    border-bottom: 1px solid #374151;
    text-align: left;
}

@media(min-width:700px) {

    main {
        display: grid;
        grid-template-columns: 1fr 1fr;
        gap: 12px;
    }

    .card {
        margin: 0;
    }

    .card:last-child {
        grid-column: span 2;
    }

}

)CSS";
